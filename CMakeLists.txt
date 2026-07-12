cmake_minimum_required(VERSION 3.20)
project(kungfu-journal VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BUILD_TESTS "Build unit tests" OFF)

set(THIRDPARTY_DIR ${CMAKE_SOURCE_DIR}/3rdparty)

if(NOT EXISTS ${THIRDPARTY_DIR}/nlohmann)
    message(FATAL_ERROR "3rdparty directory not found. Please create symlink or copy 3rdparty from kungfu-cpp")
endif()

set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
set(JSON_Install OFF CACHE BOOL "" FORCE)
add_subdirectory(${THIRDPARTY_DIR}/nlohmann EXCLUDE_FROM_ALL)

set(FMT_TEST OFF CACHE BOOL "" FORCE)
set(FMT_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(${THIRDPARTY_DIR}/fmt EXCLUDE_FROM_ALL)
set_target_properties(fmt PROPERTIES POSITION_INDEPENDENT_CODE ON)

set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(${THIRDPARTY_DIR}/spdlog EXCLUDE_FROM_ALL)

set(HEADERS
    include/kjournal/common.h
    include/kjournal/time.h
    include/kjournal/types.h
    include/kjournal/enums.h
    include/kjournal/data.h
    include/kjournal/publisher.h
    include/kjournal/os.h
    include/kjournal/util.h
    include/kjournal/define.h
    include/kjournal/frame.h
    include/kjournal/page.h
    include/kjournal/journal.h
    include/kjournal/assemble.h
)

set(SOURCES
    src/murmurhash3.cpp
    src/hash.cpp
    src/time.cpp
    src/mmap.cpp
    src/page.cpp
    src/journal.cpp
    src/reader.cpp
    src/writer.cpp
    src/assemble.cpp
)

add_library(kungfu-journal STATIC ${HEADERS} ${SOURCES})

target_include_directories(kungfu-journal
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_link_libraries(kungfu-journal
    PUBLIC
        nlohmann_json::nlohmann_json
        fmt::fmt
        spdlog::spdlog
)

target_compile_options(kungfu-journal PRIVATE
    -Wall
    -Wextra
    -Werror
    -fPIC
)

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_link_libraries(kungfu-journal PRIVATE pthread)
endif()

if(${CMAKE_CXX_COMPILER_ID} MATCHES GNU)
    target_compile_options(kungfu-journal PRIVATE
        -ftemplate-backtrace-limit=0
        -Wno-address-of-packed-member
        -Wno-deprecated
        -Wno-implicit-fallthrough
    )
endif()

add_compile_definitions(SPDLOG_ACTIVE_LEVEL=SPDLOG_LEVEL_INFO)
add_compile_definitions(SPDLOG_NO_NAME)
add_compile_definitions(SPDLOG_NO_ATOMIC_LEVELS)
add_compile_definitions(SPDLOG_FMT_EXTERNAL=ON)

add_executable(producer examples/producer.cpp)
target_link_libraries(producer PRIVATE kungfu-journal)

add_executable(consumer examples/consumer.cpp)
target_link_libraries(consumer PRIVATE kungfu-journal)