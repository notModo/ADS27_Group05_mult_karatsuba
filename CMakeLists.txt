cmake_minimum_required(VERSION 3.10)

project(karatsuba)
set(CMAKE_CXX_STANDARD 20)

add_executable(karatsuba src/karatsuba.cpp src/bench.cpp)

target_include_directories(karatsuba PRIVATE src)
set(xgerm "-fsanitize=address,undefined") #sanitizer 
target_compile_options(karatsuba PRIVATE -Wall -Wextra -Werror ${xgerm})
target_link_options(karatsuba PRIVATE ${xgerm})
