cmake_minimum_required(VERSION 3.10)

project(Kitrl)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)

add_executable(rl_run
							src/Data.cpp
							src/Kruskal.cpp
							src/test.cpp
							src/rl.cpp
							src/BnBRL.cpp
							)

target_include_directories(rl_run PRIVATE include)
target_compile_options(rl_run PRIVATE
-g
-O0
)
