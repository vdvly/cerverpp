cmake_minimum_required(VERSION 3.16)
project(cerver++ VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /WX-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# Source files
set(CORE_SOURCES
    core/server.cpp
)

set(NETWORK_SOURCES
    network/socket.cpp
    network/connection_handler.cpp
)

set(HTTP_SOURCES
    http/http_request.cpp
    http/http_parser.cpp
)

set(ROUTING_SOURCES
    routing/router.cpp
)

set(THREADING_SOURCES
    threading/thread_pool.cpp
)

set(UTILS_SOURCES
    utils/logger.cpp
)

# Create library
add_library(cerver_lib STATIC
    ${CORE_SOURCES}
    ${NETWORK_SOURCES}
    ${HTTP_SOURCES}
    ${ROUTING_SOURCES}
    ${THREADING_SOURCES}
    ${UTILS_SOURCES}
)

target_include_directories(cerver_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Platform-specific libraries
if(WIN32)
    target_link_libraries(cerver_lib PUBLIC ws2_32)
endif()

# Threading library
find_package(Threads REQUIRED)
target_link_libraries(cerver_lib PUBLIC Threads::Threads)

# Main executable
add_executable(cerver server/main.cpp)
target_link_libraries(cerver PRIVATE cerver_lib)

# Tests (optional)
option(BUILD_TESTS "Build tests" OFF)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Install targets
install(TARGETS cerver
    RUNTIME DESTINATION bin
)

install(DIRECTORY www/
    DESTINATION share/cerver/www
    FILES_MATCHING PATTERN "*"
)

# Print configuration summary
message(STATUS "")
message(STATUS "Cerver++ Configuration:")
message(STATUS "  Version: ${PROJECT_VERSION}")
message(STATUS "  C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  Build Tests: ${BUILD_TESTS}")
message(STATUS "")
