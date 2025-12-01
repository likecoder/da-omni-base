cmake_minimum_required(VERSION 3.10)
project(OmniBaseConverter VERSION 1.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 添加可执行文件
add_executable(omni-base main.cpp)

# 设置编译选项
if(MSVC)
    # MSVC编译器选项
    target_compile_options(omni-base PRIVATE /W4 /WX)
else()
    # GCC或Clang编译器选项
    target_compile_options(omni-base PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
