cmake_minimum_required(VERSION 3.16)
project(aim_cpp_template LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AIM_USE_HARDWARE_SDK "Link proprietary AIM libaim_mil SDK" OFF)

add_library(aim_template_core src/channel.cpp)
target_include_directories(aim_template_core PUBLIC include)
target_compile_options(aim_template_core PRIVATE -Wall -Wextra -Wpedantic)

if(AIM_USE_HARDWARE_SDK)
    target_compile_definitions(aim_template_core PUBLIC _AIM_LINUX AIM_USE_HARDWARE_SDK)
    target_include_directories(aim_template_core PUBLIC ${CMAKE_SOURCE_DIR}/deps/aim-driver/include)
    target_link_libraries(aim_template_core PUBLIC aim_mil)
endif()

add_executable(aim_template_app src/main.cpp)
target_link_libraries(aim_template_app PRIVATE aim_template_core)
target_compile_options(aim_template_app PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_executable(test_channel tests/test_channel.cpp)
target_link_libraries(test_channel PRIVATE aim_template_core)
target_compile_options(test_channel PRIVATE -Wall -Wextra -Wpedantic)
add_test(NAME channel_unit_tests COMMAND test_channel)
