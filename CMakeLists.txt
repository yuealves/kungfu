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
PROJECT(kungfu)

############################################################

SET(CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules ${CMAKE_MODULE_PATH})

INCLUDE(GetGitRevisionDescription)
GET_GIT_HEAD_REVISION(GIT_REFSPEC GIT_HASH)

STRING(TIMESTAMP BUILDTIME "%Y%m%d%H%M%S")

SET(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Kungfu Master Trading System")
SET(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
SET(CPACK_PACKAGE_VENDOR "taurus.ai")
SET(CPACK_PACKAGE_VERSION_MAJOR "0")
SET(CPACK_PACKAGE_VERSION_MINOR "0")
SET(CPACK_PACKAGE_VERSION_PATCH "5")

SET(CPACK_GENERATOR "RPM")
SET(CPACK_RPM_PACKAGE_RELEASE "${BUILDTIME}")
SET(CPACK_RPM_PACKAGE_ARCHITECTURE "x86_64")
SET(CPACK_RPM_PACKAGE_GROUP "${PROJECT_NAME}")
SET(CPACK_PACKAGE_DEFAULT_LOCATION "/opt/kungfu/master")
SET(CPACK_PACKAGING_INSTALL_PREFIX "/opt/kungfu/master")

############################################################
SET(TOOLCHAIN_DIR "/opt/kungfu/toolchain" CACHE PATH "KungFu toolchain root")
SET(BOOST_ROOT "${TOOLCHAIN_DIR}/boost-1.62.0" CACHE PATH "Boost 1.62 root")
SET(BOOST_INCLUDEDIR "${BOOST_ROOT}/include")
SET(BOOST_LIBRARYDIR "${BOOST_ROOT}/lib")

SET(Boost_USE_MULTITHREADED ON)
SET(Boost_USE_STATIC_LIBS OFF)
SET(Boost_USE_STATIC_RUNTIME OFF)
SET(Boost_NO_SYSTEM_PATHS ON CACHE BOOL "Prefer Boost from TOOLCHAIN_DIR")
OPTION(BUILD_PYTHON_BINDINGS "Build Python bindings" OFF)
OPTION(INSTALL_PYTHON_RUNTIME "Install Python runtime files" OFF)

SET(KUNGFU_BOOST_COMPONENTS locale date_time filesystem system thread serialization math_tr1 chrono regex program_options)
IF(BUILD_PYTHON_BINDINGS)
    LIST(APPEND KUNGFU_BOOST_COMPONENTS python)
ENDIF()
FIND_PACKAGE(Boost 1.62.0 COMPONENTS ${KUNGFU_BOOST_COMPONENTS} REQUIRED)
INCLUDE_DIRECTORIES(${BOOST_INCLUDEDIR})

IF(BUILD_PYTHON_BINDINGS)
    FIND_PACKAGE(PythonInterp 2 REQUIRED)
    FIND_PACKAGE(PythonLibs 2 REQUIRED)
    INCLUDE_DIRECTORIES(${PYTHON_INCLUDE_PATH})
    GET_FILENAME_COMPONENT(PYTHON_LIBRARY_DIR "${PYTHON_LIBRARIES}" DIRECTORY)
    SET(KUNGFU_RUNTIME_RPATH "${BOOST_LIBRARYDIR};${PYTHON_LIBRARY_DIR}")
ELSE()
    SET(PYTHON_LIBRARIES "")
    SET(KUNGFU_RUNTIME_RPATH "${BOOST_LIBRARYDIR}")
ENDIF()
SET(CMAKE_BUILD_RPATH "${KUNGFU_RUNTIME_RPATH}")
SET(CMAKE_INSTALL_RPATH "${KUNGFU_RUNTIME_RPATH}")
SET(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

############################################################

file(STRINGS config.in ConfigContents)
foreach(NameAndValue ${ConfigContents})
    string(REGEX REPLACE "^[ ]+" "" NameAndValue ${NameAndValue})
    string(REGEX MATCH "^[^=]+" Name ${NameAndValue})
    string(REPLACE "${Name}=" "" Value ${NameAndValue})
    set(${Name} "${Value}")
    MESSAGE( STATUS ${Name} " = " ${Value} )
endforeach()

############################################################

SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11 -O3 -Wall")
OPTION(BUILD_SHARED_LIBS "turn OFF for .a libs" ON)
OPTION(USE_SERVICE "use memory service" ON)
OPTION(USE_HASH_CODE "use hash code when writing" ON)
OPTION(BUILD_WINGCHUN "Build wingchun components" ON)
IF(BUILD_WINGCHUN AND NOT BUILD_PYTHON_BINDINGS)
    MESSAGE(FATAL_ERROR "BUILD_WINGCHUN requires BUILD_PYTHON_BINDINGS=ON")
ENDIF()
############################################################

ADD_SUBDIRECTORY(longfist)
ADD_SUBDIRECTORY(yijinjing)
IF(BUILD_WINGCHUN)
    ADD_SUBDIRECTORY(wingchun)
ENDIF()

############################################################
SET(INFO_TXT_IN "${CMAKE_CURRENT_SOURCE_DIR}/rpm/INFO.txt")
SET(INFO_TXT    "${CMAKE_CURRENT_BINARY_DIR}/rpm/INFO.txt")
CONFIGURE_FILE(${INFO_TXT_IN} ${INFO_TXT})
SET(CPACK_PACKAGE_DESCRIPTION_FILE "${CMAKE_CURRENT_BINARY_DIR}/rpm/INFO.txt")

SET(CPACK_RPM_PRE_INSTALL_SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/rpm/scripts/pre_install.sh")
SET(CPACK_RPM_POST_INSTALL_SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/rpm/scripts/post_install.sh")
SET(CPACK_RPM_PRE_UNINSTALL_SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/rpm/scripts/pre_uninstall.sh")
SET(CPACK_RPM_POST_UNINSTALL_SCRIPT_FILE "${CMAKE_CURRENT_SOURCE_DIR}/rpm/scripts/post_uninstall.sh")

OPTION(SKIP_DEPENDENCY_CHECKING "SKIP_CHECK_KUNGFU_DEPENDENCY, default OFF." OFF)
IF(SKIP_DEPENDENCY_CHECKING)
    MESSAGE(WARNING "DEPENDENCY CHECKING SKIPPED...")
ELSE()
    SET(CPACK_RPM_PACKAGE_REQUIRES "log4cplus2 == 2.0.0_RC1, supervisor >= 3.1.0")
    IF(INSTALL_PYTHON_RUNTIME)
        SET(CPACK_RPM_PACKAGE_REQUIRES "rfoo >= 1.3.1, pid >= 2.1.1, ${CPACK_RPM_PACKAGE_REQUIRES}")
    ENDIF()
ENDIF()

INSTALL(DIRECTORY "${BOOST_LIBRARYDIR}/" DESTINATION "lib/boost")
INSTALL(FILES "rpm/bin/kungfuctl" DESTINATION "bin")
INSTALL(DIRECTORY "rpm/etc/" DESTINATION "etc")

IF(INSTALL_PYTHON_RUNTIME)
    INSTALL(DIRECTORY "python/" DESTINATION "lib/python2.7/site-packages")
ENDIF()

SET(CPACK_RPM_PACKAGE_AUTOREQ " no")
INCLUDE(CPack)
