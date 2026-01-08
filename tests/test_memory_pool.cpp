#include "../include/memory_pool.h"
#include <cassert>
#include <iostream>

void test_basic_allocation() {
    MemoryPool pool(1024, 64);
    
    void* ptr1 = pool.allocate(32);
    assert(ptr1 != nullptr);
    assert(pool.getAllocatedChunks() == 1);
    
    void* ptr2 = pool.allocate(32);
    assert(ptr2 != nullptr);
    assert(pool.getAllocatedChunks() == 2);
    
    std::cout << "✓ Teste de alocação básica passou\n";
}

void test_deallocation() {
    MemoryPool pool(1024, 64);
    
    void* ptr = pool.allocate(32);
    assert(ptr != nullptr);
    assert(pool.getAllocatedChunks() == 1);
    
    pool.deallocate(ptr);
    assert(pool.getAllocatedChunks() == 0);
    assert(pool.getFreeChunks() > 0);
    
    std::cout << "✓ Teste de desalocação passou\n";
}

void test_reuse() {
    MemoryPool pool(1024, 64);
    
    void* ptr1 = pool.allocate(32);
    pool.deallocate(ptr1);
    
    void* ptr2 = pool.allocate(32);
    // Deve reutilizar o mesmo chunk
    assert(ptr1 == ptr2);
    
    std::cout << "✓ Teste de reutilização passou\n";
}

void test_owns() {
    MemoryPool pool(1024, 64);
    
    void* ptr = pool.allocate(32);
    assert(pool.owns(ptr));
    assert(!pool.owns(nullptr));
    
    int x;
    assert(!pool.owns(&x));
    
    std::cout << "✓ Teste de owns passou\n";
}

int main() {
    std::cout << "=== Testes: Memory Pool ===\n\n";
    
    test_basic_allocation();
    test_deallocation();
    test_reuse();
    test_owns();
    
    std::cout << "\nTodos os testes passaram!\n";
    return 0;
}

