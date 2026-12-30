#ifndef MEMFORGE_VISUALIZATION_H
#define MEMFORGE_VISUALIZATION_H

#include "allocation.h"
#include "compaction.h"
#include "memory.h"
#include "statistics.h"

void vis_print_banner(void);
void vis_print_menu(const MemoryManager *mgr);
void vis_print_blocks_table(const MemoryManager *mgr);
void vis_print_memory_map(const MemoryManager *mgr);
void vis_print_statistics(const MemoryStats *stats);
void vis_print_compaction_result(const CompactionResult *result);
void vis_print_comparison_header(void);
void vis_print_comparison_row(AllocationStrategy strategy,
                              size_t succeeded,
                              size_t failed,
                              const MemoryStats *stats);

#endif /* MEMFORGE_VISUALIZATION_H */
