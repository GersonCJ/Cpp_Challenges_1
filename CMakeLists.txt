cmake_minimum_required(VERSION 4.3)
project(RevisionUp10)

set(CMAKE_CXX_STANDARD 23)

add_executable(RevisionUp10 main.cpp
        p01_digit_surgeon.cpp
        p01_digit_surgeon.h
        p03_twoWay_guessing.cpp
        p03_twoWay_guessing.h
        p04_precedence_withoutStack.cpp
        p04_precedence_withoutStack.h
        p05_calendar_engine.cpp
        p05_calendar_engine.h
        p06_base_forge.cpp
        p06_base_forge.h
        p07_pi_bruteForce_and_byChance.cpp
        p07_pi_bruteForce_and_byChance.h
        p08_word_stream_analyzer.cpp
        p08_word_stream_analyzer.h
        p09_the_vault.cpp
        p09_the_vault.h
        p10_nim_played_perfectly.cpp
        p10_nim_played_perfectly.h
        p02_pixel_packer.cpp
        p02_pixel_packer.h
        input.cpp
        input.h
        shared_constants.h
        function_testing.cpp
        function_testing.h
        Random.h
)

target_compile_options(RevisionUp10 PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)
