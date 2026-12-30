#include "visualization.h"

#include <stdio.h>

#define MAP_WIDTH 60

void vis_print_banner(void) {
    printf("\n");
    printf("+======================================================================+\n");
    printf("|                  MEMFORGE - MEMORY ALLOCATION SIMULATOR              |\n");
    printf("|         Dynamic Linked-List Partitioning & Fragmentation Lab         |\n");
    printf("+======================================================================+\n");
}

void vis_print_menu(const MemoryManager *mgr) {
    printf("\n");
    if (mgr != NULL && mgr->initialized) {
        MemoryStats stats;
        if (mem_compute_stats(mgr, &stats) == MEM_OK) {
            printf("  [Active Pool: %lu KB | Used: %lu KB (%.1f%%) | Free: %lu KB | Frag: %.1f%%]\n",
                   (unsigned long)stats.total_memory,
                   (unsigned long)stats.allocated_memory,
                   stats.utilization_percent,
                   (unsigned long)stats.free_memory,
                   stats.external_fragmentation_percent);
        }
    } else {
        printf("  [Active Pool: Not Initialized]\n");
    }

    printf("+----------------------------------------------------------------------+\n");
    printf("|  1. Initialize Memory                                                |\n");
    printf("|  2. Allocate Process Memory                                          |\n");
    printf("|  3. Deallocate Process Memory                                        |\n");
    printf("|  4. Display Memory Blocks                                            |\n");
    printf("|  5. Visualize Memory Layout                                          |\n");
    printf("|  6. View Memory Statistics                                           |\n");
    printf("|  7. Run Sample Simulation                                            |\n");
    printf("|  8. Reset Simulation                                                 |\n");
    printf("|  9. Exit                                                             |\n");
    printf("| 10. Compact Memory                                                   |\n");
    printf("+----------------------------------------------------------------------+\n");
}

void vis_print_blocks_table(const MemoryManager *mgr) {
    if (mgr == NULL || !mgr->initialized || mgr->head == NULL) {
        printf("\n  [!] Memory has not been initialized yet.\n");
        return;
    }

    printf("\n+-------+----------+----------+-----------+--------+--------------+--------+\n");
    printf("|                           MEMORY BLOCK TABLE                               |\n");
    printf("+-------+----------+----------+-----------+--------+--------------+--------+\n");
    printf("| %-5s | %-8s | %-8s | %-9s | %-6s | %-12s | %-6s |\n",
           "BlkID", "Start", "End", "Size", "PID", "Process", "Status");
    printf("+-------+----------+----------+-----------+--------+--------------+--------+\n");

    const MemoryBlock *current = mgr->head;
    while (current != NULL) {
        size_t end_addr = current->start_addr + current->size - 1U;
        char size_buf[24];
        char pid_buf[16];
        const char *proc_label = current->is_allocated ? current->process_name : "--";
        const char *status_label = current->is_allocated ? "USED" : "FREE";

        snprintf(size_buf, sizeof(size_buf), "%lu KB", (unsigned long)current->size);
        if (current->is_allocated) {
            snprintf(pid_buf, sizeof(pid_buf), "%d", current->process_id);
        } else {
            snprintf(pid_buf, sizeof(pid_buf), "--");
        }

        printf("| %-5u | %-8lu | %-8lu | %-9s | %-6s | %-12.12s | %-6s |\n",
               current->block_id,
               (unsigned long)current->start_addr,
               (unsigned long)end_addr,
               size_buf,
               pid_buf,
               proc_label,
               status_label);

        current = current->next;
    }

    printf("+-------+----------+----------+-----------+--------+--------------+--------+\n");
}

void vis_print_memory_map(const MemoryManager *mgr) {
    if (mgr == NULL || !mgr->initialized || mgr->head == NULL || mgr->total_memory == 0) {
        printf("\n  [!] Memory has not been initialized yet.\n");
        return;
    }

    printf("\n+----------------------------------------------------------------------+\n");
    printf("|                    PROPORTIONAL MEMORY LAYOUT MAP                    |\n");
    printf("+----------------------------------------------------------------------+\n");
    printf("  Legend: [#] Allocated Block   [.] Free Block   [|] Partition Boundary\n\n  [");

    char bar[MAP_WIDTH + 1];
    for (int i = 0; i < MAP_WIDTH; i++) {
        bar[i] = '.';
    }
    bar[MAP_WIDTH] = '\0';

    const MemoryBlock *current = mgr->head;
    while (current != NULL) {
        double start_frac = (double)current->start_addr / (double)mgr->total_memory;
        double end_frac =
            (double)(current->start_addr + current->size) / (double)mgr->total_memory;
        int col_start = (int)(start_frac * MAP_WIDTH + 0.5);
        int col_end = (int)(end_frac * MAP_WIDTH + 0.5);

        if (col_start < 0) {
            col_start = 0;
        }
        if (col_end > MAP_WIDTH) {
            col_end = MAP_WIDTH;
        }
        if (col_end == col_start && col_start < MAP_WIDTH) {
            col_end = col_start + 1;
        }

        char fill = current->is_allocated ? '#' : '.';
        for (int c = col_start; c < col_end; c++) {
            bar[c] = fill;
        }
        current = current->next;
    }

    printf("%s]\n", bar);
    printf("  0%-*s%lu KB\n\n", MAP_WIDTH - 4, "", (unsigned long)mgr->total_memory);

    printf("  Segments:\n");
    current = mgr->head;
    while (current != NULL) {
        double pct = ((double)current->size / (double)mgr->total_memory) * 100.0;
        size_t end_addr = current->start_addr + current->size - 1U;
        if (current->is_allocated) {
            printf("   - [%6lu..%6lu] %6lu KB (%5.1f%%) -> PID %-4d (%s)\n",
                   (unsigned long)current->start_addr,
                   (unsigned long)end_addr,
                   (unsigned long)current->size,
                   pct,
                   current->process_id,
                   current->process_name);
        } else {
            printf("   - [%6lu..%6lu] %6lu KB (%5.1f%%) -> FREE SPACE\n",
                   (unsigned long)current->start_addr,
                   (unsigned long)end_addr,
                   (unsigned long)current->size,
                   pct);
        }
        current = current->next;
    }
}

void vis_print_statistics(const MemoryStats *stats) {
    if (stats == NULL) {
        return;
    }

    printf("\n+----------------------------------------------------------------------+\n");
    printf("|                          MEMORY STATISTICS                           |\n");
    printf("+--------------------------------------+-------------------------------+\n");
    printf("| %-36s | %25lu KB  |\n", "Total Simulated Memory", (unsigned long)stats->total_memory);
    printf("| %-36s | %25lu KB  |\n", "Allocated Memory", (unsigned long)stats->allocated_memory);
    printf("| %-36s | %25lu KB  |\n", "Available (Free) Memory", (unsigned long)stats->free_memory);
    printf("| %-36s | %25lu KB  |\n", "Largest Free Block", (unsigned long)stats->largest_free_block);
    printf("| %-36s | %25lu KB  |\n", "Smallest Free Block", (unsigned long)stats->smallest_free_block);
    printf("| %-36s | %28lu  |\n", "Allocated Block Count", (unsigned long)stats->allocated_block_count);
    printf("| %-36s | %28lu  |\n", "Free Block Count", (unsigned long)stats->free_block_count);
    printf("| %-36s | %28lu  |\n", "Total Partition Count", (unsigned long)stats->total_block_count);
    printf("| %-36s | %26.2f %%  |\n", "Memory Utilization", stats->utilization_percent);
    printf("| %-36s | %26.2f %%  |\n", "External Fragmentation", stats->external_fragmentation_percent);
    printf("+--------------------------------------+-------------------------------+\n");
    printf("  Note: External Fragmentation = (1 - LargestFree / TotalFree) * 100.\n");
    printf("        0%% means all free memory is in one contiguous block (or full).\n");
}

void vis_print_compaction_result(const CompactionResult *result) {
    if (result == NULL) {
        return;
    }

    if (result->moved_block_count == 0) {
        printf("  [OK] Nothing to move. The pool is already compact.\n");
        return;
    }

    printf("  [OK] Moved %lu block(s), %lu KB copied.\n",
           (unsigned long)result->moved_block_count,
           (unsigned long)result->moved_memory);
    printf("       Free blocks:        %lu -> %lu\n",
           (unsigned long)result->free_blocks_before,
           (unsigned long)result->free_blocks_after);
    printf("       Largest free block: %lu KB -> %lu KB\n",
           (unsigned long)result->largest_free_before,
           (unsigned long)result->largest_free_after);
}

void vis_print_comparison_header(void) {
    printf("\n+-------------+------+------+----------+----------+----------+----------+---------+\n");
    printf("| Strategy    | Pass | Fail | Used(KB) | Free(KB) | MaxFree  | Util(%)  | Frag(%) |\n");
    printf("+-------------+------+------+----------+----------+----------+----------+---------+\n");
}

void vis_print_comparison_row(AllocationStrategy strategy,
                              size_t succeeded,
                              size_t failed,
                              const MemoryStats *stats) {
    if (stats == NULL) {
        return;
    }
    printf("| %-11s | %4lu | %4lu | %8lu | %8lu | %8lu | %7.2f%% | %6.2f%% |\n",
           alloc_strategy_name(strategy),
           (unsigned long)succeeded,
           (unsigned long)failed,
           (unsigned long)stats->allocated_memory,
           (unsigned long)stats->free_memory,
           (unsigned long)stats->largest_free_block,
           stats->utilization_percent,
           stats->external_fragmentation_percent);
}
