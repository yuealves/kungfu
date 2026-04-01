# Copyright [2017] [taurus.ai]
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
# http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

CMAKE_MINIMUM_REQUIRED(VERSION 3.7)
PROJECT(journal)

IF(USE_SERVICE)
    ADD_DEFINITIONS(-DUSE_PAGED_SERVICE)
ENDIF(USE_SERVICE)

IF(USE_HASH_CODE)
    ADD_DEFINITIONS(-DFRAME_AUTO_SET_HASHCODE)
ENDIF(USE_HASH_CODE)

SET(LIB_UTIL_INCLUDE_FILES ../utils/Timer.h ../utils/Hash.hpp ../utils/TypeConvert.hpp ../utils/json.hpp ../utils/PosHandler.hpp ../utils/FeeHandler.hpp)
SET(LIB_UTIL_SOURCE_FILES ../utils/Timer.cpp)
SET(LIB_INCLUDE_FILES ../utils/constants.h ../utils/YJJ_DECLARE.h Frame.hpp FrameHeader.h Journal.h JournalHandler.h
        JournalReader.h JournalWriter.h Page.h PageUtil.h PageHeader.h PageProvider.h IPageProvider.h
        StrategySocketHandler.h StrategyUtil.h IJournalVisitor.h IStrategyUtil.h JournalFinder.h)
SET(LIB_SOURCE_FILES Journal.cpp JournalHandler.cpp JournalReader.cpp JournalWriter.cpp Page.cpp PageUtil.cpp
        PageProvider.cpp StrategyUtil.cpp JournalFinder.cpp)

IF(BUILD_PYTHON_BINDINGS AND NOT PYTHON_INCLUDE_PATH)
    FIND_PACKAGE(PythonLibs QUIET)
ENDIF()

IF(PYTHON_INCLUDE_PATH)
    INCLUDE_DIRECTORIES(${PYTHON_INCLUDE_PATH})
ENDIF()

SET(JOURNAL_CORE_LIBRARIES
        ${Boost_FILESYSTEM_LIBRARY}
        ${Boost_SYSTEM_LIBRARY}
        ${Boost_REGEX_LIBRARY}
        ${Boost_THREAD_LIBRARY}
        ${Boost_CHRONO_LIBRARY}
        ${Boost_DATE_TIME_LIBRARY}
        ${Boost_LOCALE_LIBRARY})

ADD_LIBRARY(${PROJECT_NAME} SHARED ${LIB_SOURCE_FILES} ${LIB_INCLUDE_FILES} ${LIB_UTIL_SOURCE_FILES} ${LIB_UTIL_INCLUDE_FILES} )

SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES SOVERSION 1.1 VERSION 1.1)
SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)
SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES
        BUILD_RPATH "${BOOST_LIBRARYDIR}"
        INSTALL_RPATH "$ORIGIN:${BOOST_LIBRARYDIR}")

TARGET_LINK_LIBRARIES(${PROJECT_NAME} ${JOURNAL_CORE_LIBRARIES})

IF(BUILD_PYTHON_BINDINGS)
    ADD_LIBRARY(journal_python MODULE PythonExtend.cpp JournalPython.cpp)
    TARGET_COMPILE_DEFINITIONS(journal_python PRIVATE KUNGFU_BUILD_WITH_PYTHON)
    SET_TARGET_PROPERTIES(journal_python PROPERTIES
            PREFIX ""
            OUTPUT_NAME "libjournal"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python"
            BUILD_RPATH "${CMAKE_BINARY_DIR}/yijinjing/journal;${CMAKE_BINARY_DIR}/yijinjing/log;${BOOST_LIBRARYDIR}"
            INSTALL_RPATH "$ORIGIN/..:${BOOST_LIBRARYDIR}")
    TARGET_LINK_LIBRARIES(journal_python journal ${PYTHON_LIBRARIES} ${Boost_LIBRARIES})
    INSTALL(TARGETS journal_python DESTINATION "lib/yijinjing/python")
ENDIF()

INSTALL(FILES ${LIB_UTIL_INCLUDE_FILES} ${LIB_INCLUDE_FILES} DESTINATION "include")

INSTALL(TARGETS ${PROJECT_NAME} DESTINATION "lib/yijinjing")
