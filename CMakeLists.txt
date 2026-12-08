cmake_minimum_required(VERSION 3.20)

project(GeometryEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)

# Geometry Engine
add_executable(GeometryEngine
    src/main.cpp
    src/Geometry/point.cpp
    src/Geometry/vector.cpp
    src/Geometry/plane.cpp
    src/Geometry/safe_object.cpp
    src/Geometry/line.cpp
    src/Geometry/action/plane_action.cpp


)

target_include_directories(GeometryEngine PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(GeometryEngine PRIVATE
    nlohmann_json::nlohmann_json
    Threads::Threads
)

# WebSocket Server
add_executable(GeometryServer
    server/main.cpp
    server/WebSocketServer.cpp
    src/Geometry/point.cpp
    src/Geometry/vector.cpp
    src/Geometry/plane.cpp
    src/Geometry/line.cpp
    src/Geometry/safe_object.cpp
    src/Geometry/action/plane_action.cpp
    src/Geometry/action/line_action.cpp
    src/parser/parser.cpp
)

target_include_directories(GeometryServer PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/server
    ${PROJECT_SOURCE_DIR}/external/websocketpp
)

target_compile_definitions(GeometryServer PRIVATE
    ASIO_STANDALONE
)

target_link_libraries(GeometryServer PRIVATE
    nlohmann_json::nlohmann_json
    Threads::Threads
)

enable_testing()

find_package(GTest REQUIRED)

add_executable(GeometryTests
    unity_test/point_test.cpp
    src/Geometry/point.cpp
    src/Geometry/vector.cpp
)

target_include_directories(GeometryTests PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(GeometryTests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(GeometryTests)