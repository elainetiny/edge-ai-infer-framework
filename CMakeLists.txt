cmake_minimum_required(VERSION 3.10)
project(edge_ai_infer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 源文件
set(SOURCES
    src/core/thread_pool.cpp
)

# 头文件目录
include_directories(include)

# 核心库
add_library(core STATIC ${SOURCES})

# 测试可执行文件
add_executable(test_thread_pool tests/test_thread_pool.cpp)
target_link_libraries(test_thread_pool core pthread)

# 编译选项
target_compile_options(test_thread_pool PRIVATE -O2 -Wall -Wextra)