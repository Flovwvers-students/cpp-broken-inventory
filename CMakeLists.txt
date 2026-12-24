cmake_minimum_required(VERSION 3.16)
project(broken_inventory)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(inventory_demo src/main.cpp src/item.cpp src/weapon.cpp src/armor.cpp src/potion.cpp src/inventory.cpp)
target_include_directories(inventory_demo PRIVATE include)

add_executable(inventory_tests src/tests.cpp src/item.cpp src/weapon.cpp src/armor.cpp src/potion.cpp src/inventory.cpp)
target_include_directories(inventory_tests PRIVATE include)

enable_testing()
add_test(NAME inventory_tests COMMAND inventory_tests)
