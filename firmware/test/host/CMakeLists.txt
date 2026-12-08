cmake_minimum_required(VERSION 3.22)
project(traffic_light_host_tests LANGUAGES C)
enable_testing()
foreach(tick_hz IN ITEMS 100 1000)
    set(target host_tests_${tick_hz}hz)
    add_executable(${target}
        test_main.c
        test_support.c
        ../../main/traffic_light.c
        ../../main/button.c)
    target_include_directories(${target} PRIVATE stubs ../../main)
    target_compile_definitions(${target} PRIVATE HOST_TICK_HZ=${tick_hz})
    set_target_properties(${target} PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES C_EXTENSIONS NO)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /WX)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Werror -pedantic)
    endif()
    add_test(NAME ${target} COMMAND ${target})
endforeach()
