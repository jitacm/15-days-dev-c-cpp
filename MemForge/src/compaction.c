#include "compaction.h"
#include "statistics.h"

#include <stdlib.h>
#include <string.h>

MemStatus mem_compact(MemoryManager *mgr, CompactionResult *out_result) {
    if (mgr == NULL) {
        return MEM_ERR_INVALID_ARG;
    }

    MemoryStats before;
    MemStatus status = mem_compute_stats(mgr, &before);
    if (status != MEM_OK) {
        return status;
    }

    CompactionResult result;
    memset(&result, 0, sizeof(result));
    result.free_blocks_before = before.free_block_count;
    result.largest_free_before = before.largest_free_block;

    MemoryBlock *compacted = NULL;
    MemoryBlock **link = &compacted;
    MemoryBlock *free_tail = NULL;
    size_t next_addr = 0;

    MemoryBlock *current = mgr->head;
    while (current != NULL) {
        MemoryBlock *next = current->next;
        if (current->is_allocated) {
            if (current->start_addr != next_addr) {
                current->start_addr = next_addr;
                result.moved_block_count++;
                result.moved_memory += current->size;
            }
            next_addr += current->size;
            *link = current;
            link = &current->next;
        } else if (free_tail == NULL) {
            /* The first hole is kept and becomes the single free block. */
            free_tail = current;
        } else {
            free(current);
        }
        current = next;
    }

    if (free_tail != NULL) {
        free_tail->start_addr = next_addr;
        free_tail->size = before.free_memory;
        free_tail->next = NULL;
        result.free_blocks_after = 1;
        result.largest_free_after = before.free_memory;
    }
    *link = free_tail;
    mgr->head = compacted;

    if (out_result != NULL) {
        *out_result = result;
    }
    return MEM_OK;
}

bool mem_compaction_would_fit(const MemoryManager *mgr, size_t request_size) {
    MemoryStats stats;
    if (request_size == 0 || mem_compute_stats(mgr, &stats) != MEM_OK) {
        return false;
    }
    return request_size <= stats.free_memory && request_size > stats.largest_free_block;
}
