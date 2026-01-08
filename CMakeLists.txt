cmake_minimum_required(VERSION 3.10)
project(MemoryPool)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Biblioteca
add_library(memory_pool
    src/memory_pool.cpp
)

target_include_directories(memory_pool PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Exemplo
add_executable(example examples/basic_usage.cpp)
target_link_libraries(example memory_pool)

# Testes
enable_testing()
add_executable(test_memory_pool tests/test_memory_pool.cpp)
target_link_libraries(test_memory_pool memory_pool)
add_test(NAME MemoryPoolTest COMMAND test_memory_pool)

