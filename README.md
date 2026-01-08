# Memory Pool Albuquerque 1.5.00


Um dia vi que precisava fazer muitas alocações e desalocações de memória em C++, o desempenho caía muito. O `new` e `delete` padrão são lentos porque precisam lidar com o gerenciador de memória do sistema operacional a cada chamada. Queria uma forma de alocar memória de uma vez e reutilizar blocos já alocados.
*Para evitar esse tipo de situação...*
Criei um gerenciador de memória próprio que aloca um grande bloco de memória de uma vez e depois gerencia alocações menores dentro desse bloco. Isso elimina a sobrecarga de chamadas ao sistema operacional e melhora significativamente o desempenho em cenários com muitas alocações pequenas.

## Os conceitos que eu mais trabalhei com esse projeto foram:

- **Memory Pool**: Alocação de um grande bloco e divisão em chunks menores
- **Free List**: Lista encadeada de blocos livres para reutilização eficiente
- **Alignment**: Alinhamento de memória para performance otimizada
- **RAII**: Gerenciamento automático de recursos

## O uso baseia-se em:

```cpp
#include "memory_pool.h"

// Criar pool com 1MB de memória
MemoryPool pool(1024 * 1024);

// Alocar memória
void* ptr = pool.allocate(64);

// Usar memória...
// ...

// Liberar memória
pool.deallocate(ptr);
```

## Os Arquivos

A estrutura total do meu projeto foca em:
- `memory_pool.h`: Interface do pool de memória
- `memory_pool.cpp`: Implementação
- `examples/`: Exemplos práticos
- `tests/`: Testes unitários



