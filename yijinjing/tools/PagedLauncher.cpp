#include "PageEngine.h"
#include "PageServiceTask.h"

#include <csignal>
#include <cstdlib>
#include <iostream>
#include <thread>
#include <stdexcept>

USING_YJJ_NAMESPACE

namespace {

volatile std::sig_atomic_t g_stop_requested = 0;
PageEngine* g_engine = nullptr;

void handle_signal(int signum) {
    g_stop_requested = signum;
    if (g_engine != nullptr) {
        g_engine->stop();
    }
}

void register_signal_handlers() {
    std::signal(SIGINT, handle_signal);
    std::signal(SIGTERM, handle_signal);
}

void print_env_hint(const char* name, const char* fallback) {
    const char* value = std::getenv(name);
    std::cerr << "[paged_launcher] " << name << "=" << (value != nullptr ? value : fallback) << std::endl;
}

} // namespace

int main() {
    try {
        print_env_hint("KUNGFU_HOME", "/opt/kungfu");
        print_env_hint("YJJ_HOME", "/opt/kungfu/master");
        print_env_hint("KUNGFU_DATA_DIR", "/shared/kungfu");

        register_signal_handlers();

        PageEngine engine;
        g_engine = &engine;

        PstBasePtr temp_page(new PstTempPage(&engine));
        engine.add_task(temp_page);

        boost::shared_ptr<PstKfController> controller(new PstKfController(&engine));
        controller->setDaySwitch("17:00:00");
        controller->addEngineStart("09:15:00");
        controller->addEngineEnd("16:30:00");
        engine.add_task(controller);

        engine.set_freq(0.01);
        engine.start();

        while (g_stop_requested == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        engine.stop();

        g_engine = nullptr;
        if (g_stop_requested != 0) {
            std::cerr << "[paged_launcher] stopped by signal " << g_stop_requested << std::endl;
        }
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "[paged_launcher] ERROR: " << ex.what() << std::endl;
        return 1;
    }
}
