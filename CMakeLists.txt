cmake_minimum_required(VERSION 3.20)

project(kiwi LANGUAGES C)

add_library(kiwi STATIC
  src/kiwi.c
)

target_include_directories(kiwi PUBLIC include)

if(MSVC)
  target_compile_options(kiwi PRIVATE /W4)
else()
  target_compile_options(kiwi PRIVATE -Wall -Wextra -Wpedantic)
endif()

