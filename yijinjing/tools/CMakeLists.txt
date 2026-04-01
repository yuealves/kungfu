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
PROJECT(tools)

ADD_EXECUTABLE(journal_tool JournalTool.cpp)
TARGET_LINK_LIBRARIES(journal_tool journal ${BOOST_LIBRARYDIR}/libboost_program_options.so)
SET_TARGET_PROPERTIES(journal_tool PROPERTIES
        BUILD_RPATH "${CMAKE_BINARY_DIR}/yijinjing/journal;${CMAKE_BINARY_DIR}/yijinjing/log;${BOOST_LIBRARYDIR}"
        INSTALL_RPATH "$ORIGIN/../lib/yijinjing:${BOOST_LIBRARYDIR}")

ADD_EXECUTABLE(paged_launcher PagedLauncher.cpp)
TARGET_LINK_LIBRARIES(paged_launcher paged)
SET_TARGET_PROPERTIES(paged_launcher PROPERTIES
        BUILD_RPATH "${CMAKE_BINARY_DIR}/yijinjing/paged;${CMAKE_BINARY_DIR}/yijinjing/journal;${CMAKE_BINARY_DIR}/yijinjing/log;${BOOST_LIBRARYDIR}"
        INSTALL_RPATH "$ORIGIN/../lib/yijinjing:${BOOST_LIBRARYDIR}")

file(COPY journal_dumper DESTINATION .)

INSTALL(TARGETS journal_tool paged_launcher DESTINATION "bin")
INSTALL(FILES journal_dumper DESTINATION "bin")
