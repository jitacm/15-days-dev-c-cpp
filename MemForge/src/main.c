#include "allocation.h"
#include "memory.h"
#include "statistics.h"
#include "utils.h"
#include "visualization.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef struct {
    size_t succeeded;
    size_t failed;
} SimRunCounts;

static bool prompt_strategy(AllocationStrategy *out_strategy) {
    int choice = 0;
    printf("\n  Select Allocation Strategy:\n");
    printf("    1. First Fit\n");
    printf("    2. Best Fit\n");
    printf("    3. Worst Fit\n");
    if (!util_prompt_int("  Enter strategy (1-3): ", &choice)) {
        return false;
    }
    if (choice < 1 || choice > 3) {
        return false;
    }
    *out_strategy = (AllocationStrategy)choice;
    return true;
}

static void handle_initialize(MemoryManager *mgr) {
    if (mgr->initialized) {
        printf("\n  [!] Memory is already initialized (%lu KB).\n",
               (unsigned long)mgr->total_memory);
        if (!util_prompt_confirm("  Reinitializing will clear current blocks. Continue?")) {
            printf("  Initialization cancelled.\n");
            return;
        }
    }

    size_t total_size = 0;
    if (!util_prompt_size("  Enter total simulated memory size (KB, e.g. 1024): ", &total_size)) {
        printf("  [Error] Invalid numeric input.\n");
        return;
    }

    MemStatus status = mem_init(mgr, total_size);
    if (status == MEM_OK) {
        printf("  [OK] Initialized %lu KB as a single free block (Block #1).\n",
               (unsigned long)total_size);
    } else {
        printf("  [Error] %s\n", mem_status_message(status));
    }
}

static void handle_allocate(MemoryManager *mgr) {
    if (!mgr->initialized) {
        printf("\n  [Error] %s\n", mem_status_message(MEM_ERR_NOT_INITIALIZED));
        return;
    }

    int pid = 0;
    char pname[MEM_MAX_NAME_LEN];
    size_t req_size = 0;
    AllocationStrategy strategy = ALLOC_FIRST_FIT;

    if (!util_prompt_int("  Enter Process ID (positive integer): ", &pid) || pid <= 0) {
        printf("  [Error] Process ID must be a positive integer.\n");
        return;
    }

    if (mem_process_exists(mgr, pid)) {
        printf("  [Error] %s\n", mem_status_message(MEM_ERR_DUPLICATE_PROCESS));
        return;
    }

    if (!util_prompt_string("  Enter Process Name: ", pname, sizeof(pname))) {
        printf("  [Error] Process name cannot be empty.\n");
        return;
    }

    if (!util_prompt_size("  Enter required memory size (KB): ", &req_size) || req_size == 0) {
        printf("  [Error] %s\n", mem_status_message(MEM_ERR_INVALID_SIZE));
        return;
    }

    if (!prompt_strategy(&strategy)) {
        printf("  [Error] Invalid strategy selection.\n");
        return;
    }

    uint32_t block_id = 0;
    MemStatus status = mem_allocate(mgr, pid, pname, req_size, strategy, &block_id);
    if (status == MEM_OK) {
        printf("  [OK] Allocated %lu KB to PID %d (%s) in Block #%u using %s.\n",
               (unsigned long)req_size,
               pid,
               pname,
               block_id,
               alloc_strategy_name(strategy));
    } else {
        printf("  [Error] %s\n", mem_status_message(status));
    }
}

static void handle_deallocate(MemoryManager *mgr) {
    if (!mgr->initialized) {
        printf("\n  [Error] %s\n", mem_status_message(MEM_ERR_NOT_INITIALIZED));
        return;
    }

    int pid = 0;
    if (!util_prompt_int("  Enter Process ID to deallocate: ", &pid) || pid <= 0) {
        printf("  [Error] Process ID must be a positive integer.\n");
        return;
    }

    size_t freed_size = 0;
    size_t merged = 0;
    MemStatus status = mem_deallocate(mgr, pid, &freed_size, &merged);
    if (status == MEM_OK) {
        printf("  [OK] Released %lu KB from PID %d. Coalesced %lu adjacent free block(s).\n",
               (unsigned long)freed_size,
               pid,
               (unsigned long)merged);
    } else {
        printf("  [Error] %s\n", mem_status_message(status));
    }
}

static void handle_statistics(const MemoryManager *mgr) {
    MemoryStats stats;
    MemStatus status = mem_compute_stats(mgr, &stats);
    if (status != MEM_OK) {
        printf("\n  [Error] %s\n", mem_status_message(status));
        return;
    }
    vis_print_statistics(&stats);
}
static void handle_export_report(const MemoryManager *mgr) {
    MemoryStats stats;
    MemStatus status = mem_compute_stats(mgr, &stats);
    if (status != MEM_OK) {
        printf("\n  [Error] %s\n", mem_status_message(status));
        return;
    }

    FILE *fp = fopen("output/memory_report.txt", "w");
    if (fp == NULL) {
        system("mkdir output 2>nul");
        fp = fopen("output/memory_report.txt", "w");
    }
    if (fp == NULL) {
        printf("\n  [Error] Could not create output/memory_report.txt\n");
        return;
    }

    fprintf(fp, "MemForge Memory Report\n");
    fprintf(fp, "======================\n");
    fprintf(fp, "Total Memory: %lu KB\n", (unsigned long)stats.total_memory);
    fprintf(fp, "Allocated Memory: %lu KB\n", (unsigned long)stats.allocated_memory);
    fprintf(fp, "Free Memory: %lu KB\n", (unsigned long)stats.free_memory);
    fprintf(fp, "Utilization: %.2f%%\n", stats.utilization_percent);
    fprintf(fp, "External Fragmentation: %.2f%%\n\n", stats.external_fragmentation_percent);
    fprintf(fp, "Block Table:\n");
    fprintf(fp, "%-6s %-8s %-8s %-10s %-6s %-14s %s\n",
            "BlkID", "Start", "End", "Size(KB)", "PID", "Process", "Status");

    const MemoryBlock *current = mgr->head;
    while (current != NULL) {
        fprintf(fp, "%-6u %-8lu %-8lu %-10lu %-6d %-14s %s\n",
                current->block_id,
                (unsigned long)current->start_addr,
                (unsigned long)(current->start_addr + current->size - 1U),
                (unsigned long)current->size,
                current->is_allocated ? current->process_id : -1,
                current->is_allocated ? current->process_name : "--",
                current->is_allocated ? "USED" : "FREE");
        current = current->next;
    }

    fclose(fp);
    printf("\n  [OK] Report exported to output/memory_report.txt\n");
}

static bool execute_simulation_script(MemoryManager *sim_mgr,
                                      const char *filepath,
                                      AllocationStrategy strategy,
                                      bool verbose,
                                      SimRunCounts *counts) {
    FILE *fp = fopen(filepath, "r");
    if (fp == NULL) {
        return false;
    }

    counts->succeeded = 0;
    counts->failed = 0;

    char line[256];
    int line_no = 0;
    while (fgets(line, (int)sizeof(line), fp) != NULL) {
        line_no++;
        util_trim_whitespace(line);
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        char cmd[32] = {0};
        if (sscanf(line, "%31s", cmd) != 1) {
            continue;
        }

        if (strcmp(cmd, "MEMORY") == 0) {
            char size_tok[64] = {0};
            size_t total = 0;
            if (sscanf(line, "%*31s %63s", size_tok) != 1 || !util_parse_size(size_tok, &total)) {
                if (verbose) {
                    printf("  [Line %d] Invalid MEMORY directive.\n", line_no);
                }
                counts->failed++;
                continue;
            }
            MemStatus st = mem_init(sim_mgr, total);
            if (verbose) {
                printf("  [Line %d] INIT %lu KB -> %s\n",
                       line_no,
                       (unsigned long)total,
                       st == MEM_OK ? "OK" : mem_status_message(st));
            }
            if (st == MEM_OK) {
                counts->succeeded++;
            } else {
                counts->failed++;
            }
        } else if (strcmp(cmd, "ALLOC") == 0) {
            char pid_tok[64] = {0};
            char name_tok[MEM_MAX_NAME_LEN] = {0};
            char size_tok[64] = {0};
            int pid = 0;
            size_t sz = 0;

            if (sscanf(line, "%*31s %63s %63s %63s", pid_tok, name_tok, size_tok) != 3 ||
                !util_parse_int(pid_tok, &pid) ||
                !util_parse_size(size_tok, &sz)) {
                if (verbose) {
                    printf("  [Line %d] Malformed ALLOC directive.\n", line_no);
                }
                counts->failed++;
                continue;
            }

            uint32_t blk_id = 0;
            MemStatus st = mem_allocate(sim_mgr, pid, name_tok, sz, strategy, &blk_id);
            if (verbose) {
                if (st == MEM_OK) {
                    printf("  [Line %d] ALLOC PID=%d (%s) %lu KB -> Block #%u\n",
                           line_no,
                           pid,
                           name_tok,
                           (unsigned long)sz,
                           blk_id);
                } else {
                    printf("  [Line %d] ALLOC PID=%d (%s) %lu KB -> FAILED (%s)\n",
                           line_no,
                           pid,
                           name_tok,
                           (unsigned long)sz,
                           mem_status_message(st));
                }
            }
            if (st == MEM_OK) {
                counts->succeeded++;
            } else {
                counts->failed++;
            }
        } else if (strcmp(cmd, "FREE") == 0) {
            char pid_tok[64] = {0};
            int pid = 0;
            if (sscanf(line, "%*31s %63s", pid_tok) != 1 || !util_parse_int(pid_tok, &pid)) {
                if (verbose) {
                    printf("  [Line %d] Malformed FREE directive.\n", line_no);
                }
                counts->failed++;
                continue;
            }
            size_t freed = 0;
            size_t merged = 0;
            MemStatus st = mem_deallocate(sim_mgr, pid, &freed, &merged);
            if (verbose) {
                if (st == MEM_OK) {
                    printf("  [Line %d] FREE  PID=%d -> Released %lu KB (merged %lu)\n",
                           line_no,
                           pid,
                           (unsigned long)freed,
                           (unsigned long)merged);
                } else {
                    printf("  [Line %d] FREE  PID=%d -> FAILED (%s)\n",
                           line_no,
                           pid,
                           mem_status_message(st));
                }
            }
            if (st == MEM_OK) {
                counts->succeeded++;
            } else {
                counts->failed++;
            }
        } else {
            if (verbose) {
                printf("  [Line %d] Unknown command '%s' skipped.\n", line_no, cmd);
            }
        }
    }

    fclose(fp);
    return true;
}

static void handle_sample_simulation(MemoryManager *mgr) {
    printf("\n  Available Sample Scenarios:\n");
    printf("    1. data/basic.txt         (Basic allocations and coalescing)\n");
    printf("    2. data/fragmentation.txt (External fragmentation demonstration)\n");
    printf("    3. data/comparison.txt    (First Fit vs Best Fit vs Worst Fit)\n");
    printf("    4. Custom simulation file path\n");

    int file_choice = 0;
    if (!util_prompt_int("  Select scenario (1-4): ", &file_choice) ||
        file_choice < 1 || file_choice > 4) {
        printf("  [Error] Invalid scenario selection.\n");
        return;
    }

    char path[256] = {0};
    if (file_choice == 1) {
        snprintf(path, sizeof(path), "data/basic.txt");
    } else if (file_choice == 2) {
        snprintf(path, sizeof(path), "data/fragmentation.txt");
    } else if (file_choice == 3) {
        snprintf(path, sizeof(path), "data/comparison.txt");
    } else {
        if (!util_prompt_string("  Enter simulation file path: ", path, sizeof(path))) {
            printf("  [Error] File path cannot be empty.\n");
            return;
        }
    }

    printf("\n  Execution Mode:\n");
    printf("    1. Run with a single strategy (updates active workspace)\n");
    printf("    2. Compare all three strategies side by side\n");

    int mode = 0;
    if (!util_prompt_int("  Select mode (1-2): ", &mode) || (mode != 1 && mode != 2)) {
        printf("  [Error] Invalid mode selection.\n");
        return;
    }

    if (mode == 1) {
        AllocationStrategy strategy = ALLOC_FIRST_FIT;
        if (!prompt_strategy(&strategy)) {
            printf("  [Error] Invalid strategy selection.\n");
            return;
        }

        SimRunCounts counts;
        printf("\n  Running '%s' using %s...\n", path, alloc_strategy_name(strategy));
        if (!execute_simulation_script(mgr, path, strategy, true, &counts)) {
            printf("  [Error] Unable to open simulation file '%s'.\n", path);
            return;
        }

        printf("\n  Simulation complete: %lu operation(s) succeeded, %lu failed.\n",
               (unsigned long)counts.succeeded,
               (unsigned long)counts.failed);
        vis_print_blocks_table(mgr);
        vis_print_memory_map(mgr);
    } else {
        AllocationStrategy strategies[3] = {
            ALLOC_FIRST_FIT,
            ALLOC_BEST_FIT,
            ALLOC_WORST_FIT
        };

        printf("\n  Comparing strategies on '%s' (isolated runs)...\n", path);
        vis_print_comparison_header();

        for (int i = 0; i < 3; i++) {
            MemoryManager temp_mgr;
            mem_manager_construct(&temp_mgr);
            SimRunCounts counts;

            if (!execute_simulation_script(&temp_mgr, path, strategies[i], false, &counts)) {
                printf("  [Error] Unable to open simulation file '%s'.\n", path);
                mem_destroy(&temp_mgr);
                return;
            }

            MemoryStats stats;
            if (mem_compute_stats(&temp_mgr, &stats) == MEM_OK) {
                vis_print_comparison_row(strategies[i], counts.succeeded, counts.failed, &stats);
            }
            mem_destroy(&temp_mgr);
        }
        printf("+-------------+------+------+----------+----------+----------+----------+---------+\n");
    }
}

static void handle_reset(MemoryManager *mgr) {
    if (!mgr->initialized) {
        printf("\n  [Error] %s\n", mem_status_message(MEM_ERR_NOT_INITIALIZED));
        return;
    }

    if (!util_prompt_confirm("  Reset simulation to a single empty block?")) {
        printf("  Reset cancelled.\n");
        return;
    }

    MemStatus status = mem_reset(mgr);
    if (status == MEM_OK) {
        printf("  [OK] Simulation reset. Total free memory: %lu KB.\n",
               (unsigned long)mgr->total_memory);
    } else {
        printf("  [Error] %s\n", mem_status_message(status));
    }
}

int main(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);

    vis_print_banner();

    bool running = true;
    while (running) {
        vis_print_menu(&mgr);
        int choice = 0;
        if (!util_prompt_int("Select an option ((1-10)): ", &choice)) {
            if (feof(stdin)) {
                printf("\nEnd of input detected. Exiting MemForge safely.\n");
                break;
            }
            printf("\n  [Error] Please enter a valid integer menu option ((1-10)).\n");
            continue;
        }

        switch (choice) {
            case 1:
                handle_initialize(&mgr);
                break;
            case 2:
                handle_allocate(&mgr);
                break;
            case 3:
                handle_deallocate(&mgr);
                break;
            case 4:
                vis_print_blocks_table(&mgr);
                break;
            case 5:
                vis_print_memory_map(&mgr);
                break;
            case 6:
                handle_statistics(&mgr);
                break;
            case 7:
                handle_sample_simulation(&mgr);
                break;
            case 8:
                handle_reset(&mgr);
                break;
                        case 9:
                handle_export_report(&mgr);
                break;
            case 10:
                if (util_prompt_confirm("Are you sure you want to exit MemForge?")) {
                    running = false;
                }
                break;
            default:
                printf("\n  [Error] Option %d is out of range. Choose 1 through 10.\n", choice);
                break;
        }

        if (running && !feof(stdin)) {
            util_wait_enter();
        }
    }

    mem_destroy(&mgr);
    printf("Goodbye! All simulated memory structures have been released.\n");
    return 0;
}
