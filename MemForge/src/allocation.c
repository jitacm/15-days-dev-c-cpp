#include "allocation.h"

#include <stdio.h>
#include <stdlib.h>

static MemoryBlock *find_candidate_block(MemoryManager *mgr,
                                         size_t request_size,
                                         AllocationStrategy strategy) {
    if (strategy == ALLOC_NEXT_FIT) {
        MemoryBlock *start = mgr->head;
        if (mgr->next_fit_cursor != NULL) {
            start = mgr->next_fit_cursor->is_allocated
                        ? mgr->next_fit_cursor->next
                        : mgr->next_fit_cursor;
            if (start == NULL) {
                start = mgr->head;
            }
        }

        MemoryBlock *current = start;
        do {
            if (!current->is_allocated && current->size >= request_size) {
                return current;
            }
            current = current->next != NULL ? current->next : mgr->head;
        } while (current != start);

        return NULL;
    }

    MemoryBlock *selected = NULL;
    MemoryBlock *current = mgr->head;

    while (current != NULL) {
        if (!current->is_allocated && current->size >= request_size) {
            if (strategy == ALLOC_FIRST_FIT) {
                return current;
            } else if (strategy == ALLOC_BEST_FIT) {
                if (selected == NULL || current->size < selected->size) {
                    selected = current;
                }
            } else if (strategy == ALLOC_WORST_FIT) {
                if (selected == NULL || current->size > selected->size) {
                    selected = current;
                }
            }
        }
        current = current->next;
    }

    return selected;
}

MemStatus mem_allocate(MemoryManager *mgr,
                       int process_id,
                       const char *process_name,
                       size_t request_size,
                       AllocationStrategy strategy,
                       uint32_t *out_block_id) {
    if (mgr == NULL || process_name == NULL || process_name[0] == '\0') {
        return MEM_ERR_INVALID_ARG;
    }
    if (process_id <= 0) {
        return MEM_ERR_INVALID_ARG;
    }
    if (!mgr->initialized || mgr->head == NULL) {
        return MEM_ERR_NOT_INITIALIZED;
    }
    if (request_size == 0) {
        return MEM_ERR_INVALID_SIZE;
    }
    if (strategy != ALLOC_FIRST_FIT && strategy != ALLOC_BEST_FIT && strategy != ALLOC_WORST_FIT && strategy != ALLOC_NEXT_FIT)
    {
        return MEM_ERR_INVALID_ARG;
    }
    if (mem_process_exists(mgr, process_id)) {
        return MEM_ERR_DUPLICATE_PROCESS;
    }

    MemoryBlock *target = find_candidate_block(mgr, request_size, strategy);
    if (target == NULL) {
        return MEM_ERR_NO_SUITABLE_BLOCK;
    }

    if (target->size > request_size) {
        if (target->start_addr > SIZE_MAX - request_size) {
            return MEM_ERR_OVERFLOW;
        }

        MemoryBlock *remainder = (MemoryBlock *)malloc(sizeof(MemoryBlock));
        if (remainder == NULL) {
            return MEM_ERR_OUT_OF_MEMORY;
        }

        remainder->block_id = mgr->next_block_id++;
        remainder->start_addr = target->start_addr + request_size;
        remainder->size = target->size - request_size;
        remainder->is_allocated = false;
        remainder->process_id = -1;
        remainder->process_name[0] = '\0';
        remainder->next = target->next;

        target->size = request_size;
        target->next = remainder;
    }

    target->is_allocated = true;
        mgr->next_fit_cursor = target;
    target->process_id = process_id;
    snprintf(target->process_name, sizeof(target->process_name), "%s", process_name);

    if (out_block_id != NULL) {
        *out_block_id = target->block_id;
    }

    return MEM_OK;
}

MemStatus mem_deallocate(MemoryManager *mgr,
                         int process_id,
                         size_t *out_freed_size,
                         size_t *out_merged_count) {
    if (mgr == NULL || process_id <= 0) {
        return MEM_ERR_INVALID_ARG;
    }
    if (!mgr->initialized || mgr->head == NULL) {
        return MEM_ERR_NOT_INITIALIZED;
    }

    MemoryBlock *current = mgr->head;
    while (current != NULL) {
        if (current->is_allocated && current->process_id == process_id) {
            size_t freed = current->size;
            current->is_allocated = false;
            current->process_id = -1;
            current->process_name[0] = '\0';

            size_t merged = mem_coalesce_free_blocks(mgr);
            if (out_freed_size != NULL) {
                *out_freed_size = freed;
            }
            if (out_merged_count != NULL) {
                *out_merged_count = merged;
            }
            return MEM_OK;
        }
        current = current->next;
    }

    return MEM_ERR_PROCESS_NOT_FOUND;
}

const char *alloc_strategy_name(AllocationStrategy strategy) {
    switch (strategy) {
        case ALLOC_FIRST_FIT:
            return "First Fit";
        case ALLOC_BEST_FIT:
            return "Best Fit";
        case ALLOC_WORST_FIT:
         return "Worst Fit";
                case ALLOC_NEXT_FIT:
            return "Next Fit";
            
        default:
            return "Unknown";
    }
}
