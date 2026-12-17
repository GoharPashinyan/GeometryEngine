
cmake_minimum_required(VERSION 3.20)

project(GeometryEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)
find_package(GTest REQUIRED)

# Geometry Engine Library
add_library(GeometryEngine
    src/geometry/kernel/point.cpp
    src/geometry/kernel/vector.cpp
    src/geometry/kernel/plane.cpp
    src/geometry/kernel/line.cpp
    src/geometry/kernel/circle.cpp

    src/geometry/safe_object.cpp

    src/geometry/action/plane_action.cpp
    src/geometry/action/line_action.cpp
    src/geometry/action/point_action.cpp
    src/geometry/action/circle_action.cpp

    src/geometry/engine/plane_engine.cpp
    src/geometry/engine/line_engine.cpp
    src/geometry/engine/point_engine.cpp
src/geometry/engine/circle_engine.cpp

    src/exception/geometry_exception.cpp
)

target_include_directories(GeometryEngine PUBLIC
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(GeometryEngine PUBLIC
    Threads::Threads
)

# WebSocket Server
add_executable(GeometryServer
    server/main.cpp
    server/webSocketServer.cpp
    src/parser/parser.cpp
)

target_include_directories(GeometryServer PRIVATE
    ${PROJECT_SOURCE_DIR}/server
    ${PROJECT_SOURCE_DIR}/external/websocketpp
)

target_compile_definitions(GeometryServer PRIVATE
    ASIO_STANDALONE
)

target_link_libraries(GeometryServer PRIVATE
    GeometryEngine
    nlohmann_json::nlohmann_json
    Threads::Threads
)

# Unit Tests
enable_testing()

add_executable(GeometryTests
    unit_test/point_test.cpp
)

target_link_libraries(GeometryTests PRIVATE
    GeometryEngine
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(GeometryTests)
