#include "statistics.h"

#include <string.h>

MemStatus mem_compute_stats(const MemoryManager *mgr, MemoryStats *stats) {
    if (mgr == NULL || stats == NULL) {
        return MEM_ERR_INVALID_ARG;
    }

    if (!mgr->initialized || mgr->head == NULL) {
        return MEM_ERR_NOT_INITIALIZED;
    }

    memset(stats, 0, sizeof(*stats));
    stats->total_memory = mgr->total_memory;

    const MemoryBlock *current = mgr->head;

    while (current != NULL) {
        stats->total_block_count++;

        if (current->is_allocated) {
            stats->allocated_memory += current->size;
            stats->allocated_block_count++;
        } else {
            stats->free_memory += current->size;
            stats->free_block_count++;

            if (current->size > stats->largest_free_block) {
                stats->largest_free_block = current->size;
            }

            if (stats->smallest_free_block == 0 ||
                current->size < stats->smallest_free_block) {
                stats->smallest_free_block = current->size;
            }
        }

        current = current->next;
    }

    if (stats->free_block_count > 0) {
        stats->average_free_block_size =
            (double)stats->free_memory / (double)stats->free_block_count;
    }

    if (stats->total_memory > 0) {
        stats->utilization_percent =
            ((double)stats->allocated_memory / (double)stats->total_memory) * 100.0;
    }

    if (stats->free_memory > 0) {
        double ratio =
            (double)stats->largest_free_block / (double)stats->free_memory;

        stats->external_fragmentation_percent = (1.0 - ratio) * 100.0;

        if (stats->external_fragmentation_percent < 0.0) {
            stats->external_fragmentation_percent = 0.0;
        }
    } else {
        stats->external_fragmentation_percent = 0.0;
    }

    return MEM_OK;
}