#include "memory.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static MemoryBlock *create_block(uint32_t block_id,
                                 size_t start_addr,
                                 size_t size,
                                 bool is_allocated,
                                 int process_id,
                                 const char *process_name) {
    MemoryBlock *block = (MemoryBlock *)malloc(sizeof(MemoryBlock));
    if (block == NULL) {
        return NULL;
    }

    block->block_id = block_id;
    block->start_addr = start_addr;
    block->size = size;
    block->is_allocated = is_allocated;
    block->process_id = process_id;
    block->next = NULL;

    if (process_name != NULL && process_name[0] != '\0') {
        snprintf(block->process_name, sizeof(block->process_name), "%s", process_name);
    } else {
        block->process_name[0] = '\0';
    }

    return block;
}

void mem_manager_construct(MemoryManager *mgr) {
    if (mgr == NULL) {
        return;
    }
    mgr->head = NULL;
    mgr->total_memory = 0;
    mgr->next_block_id = 1;
    mgr->next_fit_cursor = NULL;
    mgr->initialized = false;
}

MemStatus mem_init(MemoryManager *mgr, size_t total_size) {
    if (mgr == NULL) {
        return MEM_ERR_INVALID_ARG;
    }
    if (total_size < MEM_MIN_TOTAL_SIZE || total_size > MEM_MAX_TOTAL_SIZE) {
        return MEM_ERR_INVALID_SIZE;
    }

    mem_destroy(mgr);

    MemoryBlock *initial = create_block(1U, 0U, total_size, false, -1, NULL);
    if (initial == NULL) {
        return MEM_ERR_OUT_OF_MEMORY;
    }

    mgr->head = initial;
    mgr->total_memory = total_size;
    mgr->next_block_id = 2U;
    mgr->next_fit_cursor = NULL;
    mgr->initialized = true;
    return MEM_OK;
}

MemStatus mem_reset(MemoryManager *mgr) {
    if (mgr == NULL) {
        return MEM_ERR_INVALID_ARG;
    }
    if (!mgr->initialized || mgr->total_memory == 0U) {
        return MEM_ERR_NOT_INITIALIZED;
    }

    size_t saved_total = mgr->total_memory;
    return mem_init(mgr, saved_total);
}

void mem_destroy(MemoryManager *mgr) {
    if (mgr == NULL) {
        return;
    }

    MemoryBlock *current = mgr->head;
    while (current != NULL) {
        MemoryBlock *next = current->next;
        free(current);
        current = next;
    }

    mgr->head = NULL;
    mgr->total_memory = 0;
    mgr->next_block_id = 1U;
    mgr->next_fit_cursor = NULL;
    mgr->initialized = false;
}

bool mem_process_exists(const MemoryManager *mgr, int process_id) {
    if (mgr == NULL || !mgr->initialized || process_id <= 0) {
        return false;
    }

    const MemoryBlock *current = mgr->head;
    while (current != NULL) {
        if (current->is_allocated && current->process_id == process_id) {
            return true;
        }
        current = current->next;
    }
    return false;
}

size_t mem_coalesce_free_blocks(MemoryManager *mgr) {
    if (mgr == NULL || !mgr->initialized || mgr->head == NULL) {
        return 0;
    }

    size_t merged = 0;
    MemoryBlock *current = mgr->head;
    while (current != NULL && current->next != NULL) {
        if (!current->is_allocated && !current->next->is_allocated) {
            MemoryBlock *victim = current->next;
            if (current->size > SIZE_MAX - victim->size) {
                break;
            }
            current->size += victim->size;
            current->next = victim->next;
            if (mgr->next_fit_cursor == victim) {
                mgr->next_fit_cursor = current;
            }
            free(victim);
            merged++;
        } else {
            current = current->next;
        }
    }
    return merged;
}

bool mem_verify_integrity(const MemoryManager *mgr) {
    if (mgr == NULL || !mgr->initialized || mgr->head == NULL) {
        return false;
    }

    size_t expected_start = 0;
    size_t accumulated = 0;
    const MemoryBlock *current = mgr->head;

    while (current != NULL) {
        if (current->size == 0) {
            return false;
        }
        if (current->start_addr != expected_start) {
            return false;
        }
        if (expected_start > SIZE_MAX - current->size) {
            return false;
        }
        expected_start += current->size;
        if (accumulated > SIZE_MAX - current->size) {
            return false;
        }
        accumulated += current->size;

        if (!current->is_allocated && current->next != NULL && !current->next->is_allocated) {
            return false;
        }
        current = current->next;
    }

    return accumulated == mgr->total_memory;
}

const char *mem_status_message(MemStatus status) {
    switch (status) {
        case MEM_OK:
            return "Operation completed successfully.";
        case MEM_ERR_INVALID_ARG:
            return "Invalid argument supplied.";
        case MEM_ERR_NOT_INITIALIZED:
            return "Simulated memory is not initialized. Please initialize memory first.";
        case MEM_ERR_OUT_OF_MEMORY:
            return "Host system memory allocation failed.";
        case MEM_ERR_DUPLICATE_PROCESS:
            return "A process with this ID already holds an active memory block.";
        case MEM_ERR_NO_SUITABLE_BLOCK:
            return "No contiguous free memory block is large enough for this request.";
        case MEM_ERR_PROCESS_NOT_FOUND:
            return "No active allocation found for the specified process ID.";
        case MEM_ERR_INVALID_SIZE:
            return "Memory size must be a positive integer within supported limits.";
        case MEM_ERR_OVERFLOW:
            return "Address arithmetic overflow detected.";
        default:
            return "Unknown memory error.";
    }
}
