#ifndef MEMFORGE_ALLOCATION_H
#define MEMFORGE_ALLOCATION_H

#include "memory.h"

typedef enum {
    ALLOC_FIRST_FIT = 1,
    ALLOC_BEST_FIT = 2,
    ALLOC_WORST_FIT = 3,
    ALLOC_NEXT_FIT = 4
} AllocationStrategy;

MemStatus mem_allocate(MemoryManager *mgr,
                       int process_id,
                       const char *process_name,
                       size_t request_size,
                       AllocationStrategy strategy,
                       uint32_t *out_block_id);

MemStatus mem_deallocate(MemoryManager *mgr,
                         int process_id,
                         size_t *out_freed_size,
                         size_t *out_merged_count);

const char *alloc_strategy_name(AllocationStrategy strategy);

#endif /* MEMFORGE_ALLOCATION_H */
