cmake_minimum_required(VERSION 3.16)
project(BrokenInventory LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(inventory_lib
    src/item.cpp
    src/weapon.cpp
    src/armor.cpp
    src/potion.cpp
    src/inventory.cpp
)
target_include_directories(inventory_lib PUBLIC include)

add_executable(inventory_demo src/main.cpp)
target_link_libraries(inventory_demo PRIVATE inventory_lib)

add_executable(inventory_tests src/tests.cpp)
target_link_libraries(inventory_tests PRIVATE inventory_lib)

if(MSVC)
    target_compile_options(inventory_lib PRIVATE /W4 /utf-8)
    target_compile_options(inventory_demo PRIVATE /W4 /utf-8)
    target_compile_options(inventory_tests PRIVATE /W4 /utf-8)
else()
    target_compile_options(inventory_lib PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(inventory_demo PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(inventory_tests PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME inventory_tests COMMAND inventory_tests)