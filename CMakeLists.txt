cmake_minimum_required(VERSION 3.16)
project(gpu_fabric_sim CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(fabric src/Fabric.cpp src/Traffic.cpp src/Engine.cpp src/Routing.cpp)
target_include_directories(fabric PUBLIC include)

add_executable(sim src/main.cpp)
target_link_libraries(sim fabric)

enable_testing()
add_executable(fabric_test tests/fabric_test.cpp)
target_link_libraries(fabric_test fabric)
add_test(NAME fabric COMMAND fabric_test)

add_executable(traffic_test tests/traffic_test.cpp)
target_link_libraries(traffic_test fabric)
add_test(NAME traffic COMMAND traffic_test)

add_executable(engine_test tests/engine_test.cpp)
target_link_libraries(engine_test fabric)
add_test(NAME engine COMMAND engine_test)

add_executable(routing_test tests/routing_test.cpp)
target_link_libraries(routing_test fabric)
add_test(NAME routing COMMAND routing_test)

add_executable(bench src/Bench.cpp)
target_link_libraries(bench fabric)