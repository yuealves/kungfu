/*****************************************************************************
 * Copyright [2017] [taurus.ai]
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *  http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 *****************************************************************************/

//
// Created by cjiang on 17/4/17.
//

#include "KfLog.h"

#include <log4cplus/initializer.h>
#include <log4cplus/configurator.h>
#include <log4cplus/fileappender.h>
#include <log4cplus/consoleappender.h>
#include <log4cplus/loglevel.h>

#include <sstream>
#include <fstream>
#include <unistd.h>

#define LOG_CONFIGURATION_BASIC_FILENAME "default.properties"
#define LOG_CONFIGURATION_STRATEGY_PATTERN_FILENAME "strategy.pattern"
#define STRATEGY_LOG_MAX_FILE_SIZE 10 * 1024 * 1024
#define STRATEGY_LOG_MAX_BACKUP_INDEX 10

USING_YJJ_NAMESPACE
using namespace log4cplus;

static bool configured = false;

namespace {

string get_kungfu_home_path()
{
    const char* value = std::getenv("YJJ_HOME");
    if (value != nullptr && value[0] != '\0')
        return ensure_kungfu_dir_suffix(value);
    value = std::getenv("KUNGFU_HOME");
    if (value != nullptr && value[0] != '\0')
        return ensure_kungfu_dir_suffix(value);
    return string("/opt/kungfu/master/");
}

string get_log_configuration_folder()
{
    return get_kungfu_home_path() + "etc/log4cplus/";
}

string get_log_configuration_basic_file()
{
    return get_log_configuration_folder() + LOG_CONFIGURATION_BASIC_FILENAME;
}

string get_log_configuration_strategy_pattern_file()
{
    return get_log_configuration_folder() + LOG_CONFIGURATION_STRATEGY_PATTERN_FILENAME;
}

string get_strategy_log_folder()
{
    return get_kungfu_log_folder() + "strategy/";
}

} // namespace

bool KfLog::doConfigure(string configureName)
{
    if (!configured)
    {
        log4cplus::PropertyConfigurator::doConfigure(LOG4CPLUS_TEXT(configureName));
        configured = true;
        return true;
    }
    else
    {
        return false;
    }
}

KfLogPtr KfLog::getLogger(string name)
{
    return KfLogPtr(new KfLog(name));
}

KfLogPtr KfLog::getStrategyLogger(string name, string log_file_name)
{
    return KfLogPtr(new KfLogStrategy(name, log_file_name));
}

KfLog::KfLog(string name)
{
    doConfigure(get_log_configuration_basic_file());
    logger = log4cplus::Logger::getInstance(name);
}

string KfLog::getConfigFolder()
{
    return get_log_configuration_folder();
}

KfLogStrategy::KfLogStrategy(string name, string log_file_name)
{
    if (configured)
        throw std::runtime_error("KfLogStrategy error: duplicate configuration!");
    std::stringstream ss;
    ss << get_strategy_log_folder() << log_file_name;
    if (log_file_name.find('.') == string::npos)
        ss << ".log";
    string pattern;
    std::ifstream fin(get_log_configuration_strategy_pattern_file());
    std::getline(fin, pattern);
    // file appender
    SharedAppenderPtr fileAppender(new RollingFileAppender(ss.str(), STRATEGY_LOG_MAX_FILE_SIZE, STRATEGY_LOG_MAX_BACKUP_INDEX));
    fileAppender->setLayout(std::auto_ptr<Layout>(new PatternLayout(pattern)));
    Logger::getRoot().addAppender(fileAppender);
    // console appender
    SharedAppenderPtr consoleAppender(new ConsoleAppender());
    consoleAppender->setLayout(std::auto_ptr<Layout>(new PatternLayout(pattern)));
    Logger::getRoot().addAppender(consoleAppender);
    // final
    logger = Logger::getInstance(name);
    logger.setLogLevel(DEBUG_LOG_LEVEL);
    configured = true;
}
