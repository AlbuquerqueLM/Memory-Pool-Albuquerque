#include "memory_pool.h"
#include <cstring>
#include <cstdlib>
#include <stdexcept>

MemoryPool::MemoryPool(size_t poolSize, size_t chunkSize)
    : poolSize_(poolSize)
    , chunkSize_(chunkSize)
    , freeList_(nullptr)
    , totalChunks_(0)
    , allocatedChunks_(0)
{
    if (poolSize == 0 || chunkSize == 0) {
        throw std::invalid_argument("Pool size and chunk size must be greater than 0");
    }
    
    // Alocar o pool
    pool_ = std::malloc(poolSize);
    if (!pool_) {
        throw std::bad_alloc();
    }
    
    // Inicializar lista livre
    initializeFreeList();
}

MemoryPool::~MemoryPool() {
    if (pool_) {
        std::free(pool_);
    }
}

void MemoryPool::initializeFreeList() {
    // Calcular quantos chunks cabem no pool
    totalChunks_ = poolSize_ / chunkSize_;
    
    if (totalChunks_ == 0) {
        throw std::invalid_argument("Pool too small for even one chunk");
    }
    
    // Criar lista encadeada de chunks livres
    freeList_ = nullptr;
    uint8_t* poolBytes = static_cast<uint8_t*>(pool_);
    
    for (size_t i = 0; i < totalChunks_; ++i) {
        Chunk* chunk = reinterpret_cast<Chunk*>(poolBytes + i * chunkSize_);
        chunk->next = freeList_;
        freeList_ = chunk;
    }
}

void* MemoryPool::allocate(size_t size) {
    if (size == 0) {
        return nullptr;
    }
    
    // Calcular quantos chunks são necessários
    size_t requiredChunks = calculateChunkSize(size);
    
    if (requiredChunks > totalChunks_ - allocatedChunks_) {
        return nullptr; // Sem espaço suficiente
    }
    
    // Pegar chunks da lista livre
    Chunk* chunk = freeList_;
    if (!chunk) {
        return nullptr; // Sem chunks livres
    }
    
    freeList_ = chunk->next;
    allocatedChunks_ += requiredChunks;
    
    // Limpar memória (opcional, mas boa prática)
    std::memset(chunk, 0, requiredChunks * chunkSize_);
    
    return chunk;
}

void MemoryPool::deallocate(void* ptr) {
    if (!ptr || !isValidPointer(ptr)) {
        return;
    }
    
    Chunk* chunk = static_cast<Chunk*>(ptr);
    
    // Adicionar de volta à lista livre
    chunk->next = freeList_;
    freeList_ = chunk;
    
    // Para simplificar, assumimos que sempre liberamos 1 chunk
    // Em uma implementação mais sofisticada, precisaríamos rastrear
    // quantos chunks foram alocados para cada ponteiro
    if (allocatedChunks_ > 0) {
        allocatedChunks_--;
    }
}

size_t MemoryPool::getFreeChunks() const {
    return totalChunks_ - allocatedChunks_;
}

size_t MemoryPool::getAllocatedChunks() const {
    return allocatedChunks_;
}

size_t MemoryPool::getPoolSize() const {
    return poolSize_;
}

bool MemoryPool::owns(void* ptr) const {
    return isValidPointer(ptr);
}

size_t MemoryPool::calculateChunkSize(size_t size) const {
    // Calcular quantos chunks são necessários
    return (size + chunkSize_ - 1) / chunkSize_;
}

bool MemoryPool::isValidPointer(void* ptr) const {
    if (!ptr || !pool_) {
        return false;
    }
    
    uint8_t* poolBytes = static_cast<uint8_t*>(pool_);
    uint8_t* ptrBytes = static_cast<uint8_t*>(ptr);
    
    return ptrBytes >= poolBytes && 
           ptrBytes < poolBytes + poolSize_;
}

