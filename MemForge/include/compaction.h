#ifndef MEMFORGE_COMPACTION_H
#define MEMFORGE_COMPACTION_H

#include "memory.h"

typedef struct {
    size_t moved_block_count;
    size_t moved_memory;
    size_t free_blocks_before;
    size_t free_blocks_after;
    size_t largest_free_before;
    size_t largest_free_after;
} CompactionResult;

/*
 * Slides every allocated block to the lowest addresses, keeping their order,
 * and gathers all free memory in one block at the end of the pool.
 * Existing nodes are relinked, so compaction needs no host memory.
 * out_result may be NULL.
 */
MemStatus mem_compact(MemoryManager *mgr, CompactionResult *out_result);

/*
 * True when request_size fits in the total free memory but not in any single
 * free block, which means compaction would let the request succeed.
 */
bool mem_compaction_would_fit(const MemoryManager *mgr, size_t request_size);

#endif /* MEMFORGE_COMPACTION_H */
