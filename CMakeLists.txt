cmake_minimum_required(VERSION 3.16)
project(gpu_fabric_sim CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Fabric src/Fabric.cpp src/Traffic.cpp)
target_include_directories(Fabric PUBLIC include)

add_executable(sim src/main.cpp)
target_link_libraries(sim Fabric)

enable_testing()
add_executable(Fabric_test tests/Fabric_test.cpp)
target_link_libraries(Fabric_test Fabric)
add_test(NAME Fabric COMMAND Fabric_test)

add_executable(Traffic_test tests/Traffic_test.cpp)
target_link_libraries(Traffic_test Fabric)
add_test(NAME Traffic COMMAND Traffic_test)
