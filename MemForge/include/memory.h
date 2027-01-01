#ifndef MEMFORGE_MEMORY_H
#define MEMFORGE_MEMORY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define MEM_MAX_NAME_LEN 64
#define MEM_MIN_TOTAL_SIZE 1
#define MEM_MAX_TOTAL_SIZE (1024ULL * 1024ULL * 1024ULL)

typedef enum {
    MEM_OK = 0,
    MEM_ERR_INVALID_ARG,
    MEM_ERR_NOT_INITIALIZED,
    MEM_ERR_OUT_OF_MEMORY,
    MEM_ERR_DUPLICATE_PROCESS,
    MEM_ERR_NO_SUITABLE_BLOCK,
    MEM_ERR_PROCESS_NOT_FOUND,
    MEM_ERR_INVALID_SIZE,
    MEM_ERR_OVERFLOW
} MemStatus;

typedef struct MemoryBlock {
    uint32_t block_id;
    size_t start_addr;
    size_t size;
    bool is_allocated;
    int process_id;
    char process_name[MEM_MAX_NAME_LEN];
    struct MemoryBlock *next;
} MemoryBlock;

typedef struct {
    MemoryBlock *head;
    size_t total_memory;
    uint32_t next_block_id;
    MemoryBlock *next_fit_cursor;
    bool initialized;
} MemoryManager;

void mem_manager_construct(MemoryManager *mgr);
MemStatus mem_init(MemoryManager *mgr, size_t total_size);
MemStatus mem_reset(MemoryManager *mgr);
void mem_destroy(MemoryManager *mgr);

bool mem_process_exists(const MemoryManager *mgr, int process_id);
size_t mem_coalesce_free_blocks(MemoryManager *mgr);
bool mem_verify_integrity(const MemoryManager *mgr);
const char *mem_status_message(MemStatus status);

#endif /* MEMFORGE_MEMORY_H */
