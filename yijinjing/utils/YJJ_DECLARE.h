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

/**
 * Define basic macros.
 * @Author cjiang (changhao.jiang@taurus.ai)
 * @since   March, 2017
 * This file is supposed to be included by all files in this project
 */

#ifndef YIJINJING_DECLARE_H
#define YIJINJING_DECLARE_H

/** we use boost shared_ptr as our smart pointer */
#ifdef KUNGFU_BUILD_WITH_PYTHON
/** Python bindings opt in per-target so core libraries stay Python-free. */
#include <boost/python.hpp>
#endif

#include <boost/shared_ptr.hpp>
#include <cstdlib>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>

using std::string; /**< default using string */
using std::vector; /**< default using vector */
using std::map;    /**< default using map */

template<class Key, class T>
using umap = std::unordered_map<Key, T>; /** unordered_map usage, will merge more */

typedef unsigned char byte;
typedef unsigned int uint;
typedef std::pair<int, int> IntPair;

#define KUNGFU_FOLDER "/shared/kungfu/"                 /**< base folder of kungfu system */
#define KUNGFU_JOURNAL_FOLDER KUNGFU_FOLDER "journal/"  /**< where we put journal files */
#define KUNGFU_SOCKET_FOLDER KUNGFU_FOLDER "socket/"    /**< where we put socket files */
#define KUNGFU_LOG_FOLDER KUNGFU_FOLDER "log/"          /**< where we put log files */
#define PAGED_JOURNAL_FOLDER KUNGFU_JOURNAL_FOLDER "system/" /**< paged system journal folder */
#define PAGED_JOURNAL_NAME "SYSTEM"                     /**< paged system journal name */

#define DECLARE_PTR(X) typedef boost::shared_ptr<X> X##Ptr; /**< define smart ptr */
#define FORWARD_DECLARE_PTR(X) class X; DECLARE_PTR(X)      /**< forward defile smart ptr */
#define YJJ_NAMESPACE_START namespace kungfu { namespace yijinjing { /**< start of yjj namespace */
#define YJJ_NAMESPACE_END }};                               /**< end of yjj namespace */
#define USING_YJJ_NAMESPACE using namespace kungfu::yijinjing;

#define JOURNAL_PREFIX string("yjj")        /**< journal file prefix */
#define JOURNAL_SUFFIX string("journal")    /**< journal file suffix */

/** fast type convert for moving address forward */
#define ADDRESS_ADD(x, delta) (void*)((uintptr_t)x + delta)

inline string ensure_kungfu_dir_suffix(string path)
{
    if (path.empty() || path[path.length() - 1] != '/')
        path += "/";
    return path;
}

inline string get_kungfu_data_folder()
{
    const char* value = std::getenv("KUNGFU_DATA_DIR");
    if (value != nullptr && value[0] != '\0')
        return ensure_kungfu_dir_suffix(value);
    return string(KUNGFU_FOLDER);
}

inline string get_kungfu_journal_folder()
{
    return get_kungfu_data_folder() + "journal/";
}

inline string get_kungfu_socket_folder()
{
    return get_kungfu_data_folder() + "socket/";
}

inline string get_kungfu_log_folder()
{
    return get_kungfu_data_folder() + "log/";
}

inline string get_paged_journal_folder()
{
    return get_kungfu_journal_folder() + "system/";
}

inline string get_paged_socket_file()
{
    return get_kungfu_socket_folder() + "paged.sock";
}

#endif //YIJINJING_DECLARE_H
