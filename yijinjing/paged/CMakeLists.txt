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
PROJECT(paged)

SET(LIB_SOURCE_FILES PageEngine.h PageEngine.cpp PageSocketHandler.cpp PageSocketHandler.h PageServiceTask.cpp PageServiceTask.h PageCommStruct.h)

SET(LIB_FILES ${LIB_SOURCE_FILES})
ADD_LIBRARY(${PROJECT_NAME} ${LIB_FILES})
TARGET_LINK_LIBRARIES(${PROJECT_NAME} journal kflog)
SET_TARGET_PROPERTIES(${PROJECT_NAME} PROPERTIES
        BUILD_RPATH "${CMAKE_BINARY_DIR}/yijinjing/journal;${CMAKE_BINARY_DIR}/yijinjing/log;${BOOST_LIBRARYDIR}"
        INSTALL_RPATH "$ORIGIN:${BOOST_LIBRARYDIR}")

IF(BUILD_PYTHON_BINDINGS)
    ADD_LIBRARY(paged_python MODULE PageEnginePython.cpp)
    TARGET_COMPILE_DEFINITIONS(paged_python PRIVATE KUNGFU_BUILD_WITH_PYTHON)
    SET_TARGET_PROPERTIES(paged_python PROPERTIES
            PREFIX ""
            OUTPUT_NAME "libpaged"
            LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/python"
            BUILD_RPATH "${CMAKE_BINARY_DIR}/yijinjing/paged;${CMAKE_BINARY_DIR}/yijinjing/journal;${CMAKE_BINARY_DIR}/yijinjing/log;${BOOST_LIBRARYDIR}"
            INSTALL_RPATH "$ORIGIN/..:${BOOST_LIBRARYDIR}")
    TARGET_LINK_LIBRARIES(paged_python paged ${PYTHON_LIBRARIES} ${Boost_LIBRARIES})
    INSTALL(TARGETS paged_python DESTINATION "lib/yijinjing/python")
ENDIF()

INSTALL(FILES PageCommStruct.h PageSocketStruct.h DESTINATION "include")
INSTALL(TARGETS ${PROJECT_NAME} DESTINATION "lib/yijinjing")
