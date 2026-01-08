#include "../include/memory_pool.h"
#include <iostream>
#include <vector>

int main() {
    std::cout << "=== Exemplo: Memory Pool ===\n\n";
    
    // Criar pool com 1MB
    MemoryPool pool(1024 * 1024, 64);
    
    std::cout << "Pool criado:" << std::endl;
    std::cout << "  Tamanho total: " << pool.getPoolSize() << " bytes" << std::endl;
    std::cout << "  Chunks livres: " << pool.getFreeChunks() << std::endl;
    std::cout << "  Chunks alocados: " << pool.getAllocatedChunks() << std::endl;
    
    // Alocar alguns blocos
    std::vector<void*> pointers;
    
    std::cout << "\n--- Alocando Memória ---\n";
    for (int i = 0; i < 10; ++i) {
        void* ptr = pool.allocate(32);
        if (ptr) {
            pointers.push_back(ptr);
            std::cout << "Alocado bloco " << i << " em " << ptr << std::endl;
        }
    }
    
    std::cout << "\nChunks livres: " << pool.getFreeChunks() << std::endl;
    std::cout << "Chunks alocados: " << pool.getAllocatedChunks() << std::endl;
    
    // Liberar alguns blocos
    std::cout << "\n--- Liberando Memória ---\n";
    for (size_t i = 0; i < pointers.size() / 2; ++i) {
        pool.deallocate(pointers[i]);
        std::cout << "Liberado bloco " << i << std::endl;
    }
    
    std::cout << "\nChunks livres: " << pool.getFreeChunks() << std::endl;
    std::cout << "Chunks alocados: " << pool.getAllocatedChunks() << std::endl;
    
    // Reutilizar memória liberada
    std::cout << "\n--- Reutilizando Memória ---\n";
    void* reused = pool.allocate(32);
    if (reused) {
        std::cout << "Reutilizado bloco em " << reused << std::endl;
    }
    
    return 0;
}

