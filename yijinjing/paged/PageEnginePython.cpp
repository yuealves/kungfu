#include <boost/python.hpp>

#include "PageEngine.h"

#include "json.hpp"

USING_YJJ_NAMESPACE

namespace bp = boost::python;
using json = nlohmann::json;

namespace {

bp::dict build_client_info(const json& clients)
{
    bp::dict result;
    for (json::const_iterator it = clients.begin(); it != clients.end(); ++it)
    {
        const json& client = it.value();
        bp::dict client_info;

        bp::list users;
        for (const auto& user: client["users"])
            users.append(user.get<int>());

        bp::list trade_engines;
        for (const auto& source: client["trade_engine_vec"])
            trade_engines.append(source.get<int>());

        client_info["users"] = users;
        client_info["trade_engine_vec"] = trade_engines;
        client_info["registerTime"] = client["registerTime"].get<long long>();
        client_info["is_writing"] = client["is_writing"].get<bool>();
        client_info["is_strategy"] = client["is_strategy"].get<bool>();
        client_info["rid_start"] = client["rid_start"].get<int>();
        client_info["pid"] = client["pid"].get<int>();
        client_info["hash_code"] = client["hash_code"].get<int>();
        result[it.key()] = client_info;
    }
    return result;
}

bp::dict build_pid_info(const json& pids)
{
    bp::dict result;
    for (json::const_iterator it = pids.begin(); it != pids.end(); ++it)
    {
        bp::list names;
        for (const auto& name: it.value())
        {
            names.append(name.get<string>());
        }
        result[std::stoi(it.key())] = names;
    }
    return result;
}

bp::dict build_task_info_dict(const json& tasks)
{
    bp::dict result;
    for (json::const_iterator it = tasks.begin(); it != tasks.end(); ++it)
    {
        bp::dict task_info;
        const json& value = it.value();
        for (json::const_iterator task_it = value.begin(); task_it != value.end(); ++task_it)
        {
            if (task_it.value().is_array())
            {
                bp::list list_value;
                for (const auto& item: task_it.value())
                    list_value.append(item.get<string>());
                task_info[task_it.key()] = list_value;
            }
            else if (task_it.value().is_string())
            {
                task_info[task_it.key()] = task_it.value().get<string>();
            }
            else
            {
                task_info[task_it.key()] = task_it.value().get<long long>();
            }
        }
        result[it.key()] = task_info;
    }
    return result;
}

bp::object build_task_info(const json& task)
{
    return bp::make_tuple(
            task["state"].get<string>(),
            task["microsecond_freq"].get<int>(),
            build_task_info_dict(task["info"])
    );
}

bp::dict build_user_info(const json& users)
{
    bp::dict result;
    for (json::const_iterator it = users.begin(); it != users.end(); ++it)
    {
        const json& user = it.value();
        result[std::stoi(it.key())] = bp::make_tuple(
                user[0].get<string>(),
                user[1].get<string>(),
                user[2].get<int>()
        );
    }
    return result;
}

bp::dict build_file_counts(const json& entries)
{
    bp::dict result;
    for (const auto& entry: entries)
    {
        result[bp::make_tuple(
                entry["folder"].get<string>(),
                entry["name"].get<string>(),
                entry["page_num"].get<int>(),
                entry["last_page_num"].get<int>(),
                entry["is_writer"].get<bool>())] = entry["count"].get<int>();
    }
    return result;
}

bp::list build_locking_files(const json& files)
{
    bp::list result;
    for (const auto& file: files)
    {
        result.append(file.get<string>());
    }
    return result;
}

bp::dict get_status(PageEngine& engine)
{
    const json status = json::parse(engine.get_status_json());

    bp::dict result;
    result["Client"] = build_client_info(status["Client"]);
    result["Pid"] = build_pid_info(status["Pid"]);
    result["Task"] = build_task_info(status["Task"]);
    result["User"] = build_user_info(status["User"]);

    bp::dict file_info;
    file_info["Read"] = build_file_counts(status["File"]["Read"]);
    file_info["Write"] = build_file_counts(status["File"]["Write"]);
    file_info["Locking"] = build_locking_files(status["File"]["Locking"]);
    result["File"] = file_info;
    result["Time"] = status["Time"].get<string>();
    return result;
}

void bindPagedTaskPython()
{
    bp::class_<PstBase, boost::shared_ptr<PstBase>, boost::noncopyable>("PstBase", bp::no_init);
    bp::class_<PstTimeTick, bp::bases<PstBase>, boost::shared_ptr<PstTimeTick> >("TimeTick", bp::init<PageEngine* >());
    bp::class_<PstTempPage, bp::bases<PstBase>, boost::shared_ptr<PstTempPage> >("TempPage", bp::init<PageEngine* >());
    bp::class_<PstKfController, bp::bases<PstBase>, boost::shared_ptr<PstKfController> >("Controller", bp::init<PageEngine* >())
            .def("set_switch_day_time", &PstKfController::setDaySwitch)
            .def("add_engine_start_time", &PstKfController::addEngineStart)
            .def("add_engine_end_time", &PstKfController::addEngineEnd);
}

} // namespace

BOOST_PYTHON_MODULE(libpaged)
{
    bp::class_<PageEngine, boost::shared_ptr<PageEngine> >("PageEngine", bp::init<>())
            .def("start", &PageEngine::start)
            .def("stop", &PageEngine::stop)
            .def("setFreq", &PageEngine::set_freq, (bp::arg("seconds") = 0.1))
            .def("addTask", &PageEngine::add_task)
            .def("removeTask", &PageEngine::remove_task)
            .def("status", &get_status)
            .def("write", &PageEngine::write, (bp::arg("content"), bp::arg("msg_type"), bp::arg("is_last") = true, bp::arg("source") = 0))
            .def("switch_trading_day", &PageEngine::switch_trading_day);

    bindPagedTaskPython();

    bp::def("socketf", &getSocketFileName);
    bp::def("jfolder", &getJournalFolder);
    bp::def("jname", &getJournalName);
}
