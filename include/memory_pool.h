#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <cstddef>
#include <cstdint>
#include <memory>

/**
 * Gerenciador de memória customizado que aloca um grande bloco
 * e gerencia alocações menores dentro dele.
 */
class MemoryPool {
public:
    /**
     * Constrói um pool de memória.
     * @param poolSize Tamanho total do pool em bytes
     * @param chunkSize Tamanho de cada chunk (padrão: 64 bytes)
     */
    explicit MemoryPool(size_t poolSize, size_t chunkSize = 64);
    
    /**
     * Destrutor - libera toda a memória do pool.
     */
    ~MemoryPool();
    
    // Não permitir cópia
    MemoryPool(const MemoryPool&) = delete;
    MemoryPool& operator=(const MemoryPool&) = delete;
    
    /**
     * Aloca um bloco de memória do tamanho especificado.
     * @param size Tamanho em bytes
     * @return Ponteiro para a memória alocada ou nullptr se não houver espaço
     */
    void* allocate(size_t size);
    
    /**
     * Libera um bloco de memória.
     * @param ptr Ponteiro para a memória a ser liberada
     */
    void deallocate(void* ptr);
    
    /**
     * Retorna o número de chunks livres.
     */
    size_t getFreeChunks() const;
    
    /**
     * Retorna o número de chunks alocados.
     */
    size_t getAllocatedChunks() const;
    
    /**
     * Retorna o tamanho total do pool.
     */
    size_t getPoolSize() const;
    
    /**
     * Verifica se um ponteiro pertence a este pool.
     */
    bool owns(void* ptr) const;

private:
    struct Chunk {
        Chunk* next;
    };
    
    void* pool_;
    size_t poolSize_;
    size_t chunkSize_;
    Chunk* freeList_;
    size_t totalChunks_;
    size_t allocatedChunks_;
    
    void initializeFreeList();
    size_t calculateChunkSize(size_t size) const;
    bool isValidPointer(void* ptr) const;
};

#endif // MEMORY_POOL_H

