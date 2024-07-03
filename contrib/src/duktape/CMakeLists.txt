cmake_minimum_required(VERSION 3.12)

set(VERSION 2.7.0)

# find_package (Python COMPONENTS Interpreter Development)

project(duktape VERSION ${VERSION} LANGUAGES C CXX)

include(GNUInstallDirs)

add_library(duktape
    ${CMAKE_CURRENT_LIST_DIR}/src-noline/duktape.cpp
    ${CMAKE_CURRENT_LIST_DIR}/src-noline/duktape.h
    ${CMAKE_CURRENT_LIST_DIR}/src-noline/duk_config.h)
# set_target_properties(duktape PROPERTIES LINKER_LANGUAGE CXX)

install(TARGETS duktape
    EXPORT duktapeTargets
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR})

install(FILES
    "${CMAKE_CURRENT_LIST_DIR}/src-noline/duktape.h"
    "${CMAKE_CURRENT_LIST_DIR}/src-noline/duk_config.h"
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

set(PREFIX "${CMAKE_INSTALL_PREFIX}")
set(LIBDIR "/lib")
configure_file(duktape.pc.in duktape.pc @ONLY)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/duktape.pc DESTINATION ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
