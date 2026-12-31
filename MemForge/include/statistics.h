#ifndef MEMFORGE_STATISTICS_H
#define MEMFORGE_STATISTICS_H

#include "memory.h"

typedef struct {
    size_t total_memory;
    size_t allocated_memory;
    size_t free_memory;
    size_t largest_free_block;
    size_t smallest_free_block;
    size_t free_block_count;
    size_t allocated_block_count;
    size_t total_block_count;
    double average_free_block_size;
    double utilization_percent;
    double external_fragmentation_percent;
} MemoryStats;

MemStatus mem_compute_stats(const MemoryManager *mgr, MemoryStats *stats);

#endif /* MEMFORGE_STATISTICS_H */