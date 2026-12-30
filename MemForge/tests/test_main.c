#include "allocation.h"
#include "compaction.h"
#include "memory.h"
#include "statistics.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int tests_run = 0;
static int tests_passed = 0;

#define ASSERT_TRUE(cond, msg)                                                      \
    do {                                                                            \
        if (!(cond)) {                                                              \
            fprintf(stderr, "  [FAIL] %s (line %d)\n", (msg), __LINE__);           \
            return false;                                                           \
        }                                                                           \
    } while (0)

#define RUN_TEST(fn)                                                                \
    do {                                                                            \
        tests_run++;                                                                \
        printf("Running %-40s ... ", #fn);                                          \
        if (fn()) {                                                                 \
            tests_passed++;                                                         \
            printf("PASS\n");                                                       \
        } else {                                                                    \
            printf("FAIL\n");                                                       \
        }                                                                           \
    } while (0)

static bool test_memory_initialization(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);

    ASSERT_TRUE(mem_init(&mgr, 0) == MEM_ERR_INVALID_SIZE, "zero size rejected");
    ASSERT_TRUE(mem_init(&mgr, 1024) == MEM_OK, "init 1024 KB succeeds");
    ASSERT_TRUE(mgr.initialized, "manager marked initialized");
    ASSERT_TRUE(mgr.head != NULL, "head block created");
    ASSERT_TRUE(mgr.head->start_addr == 0, "starts at address 0");
    ASSERT_TRUE(mgr.head->size == 1024, "size equals 1024");
    ASSERT_TRUE(!mgr.head->is_allocated, "initial block is free");
    ASSERT_TRUE(mgr.head->next == NULL, "single initial block");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_first_fit_allocation(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 1000) == MEM_OK, "init");

    /* Create blocks: [200 used] [300 free] [200 used] [300 free] */
    ASSERT_TRUE(mem_allocate(&mgr, 1, "P1", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P1");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "P2", 300, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P2");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "P3", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P3");
    ASSERT_TRUE(mem_deallocate(&mgr, 2, NULL, NULL) == MEM_OK, "free P2");

    /* Allocate 150 KB: First Fit must pick the first free block at addr 200 */
    ASSERT_TRUE(mem_allocate(&mgr, 4, "P4", 150, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P4");
    ASSERT_TRUE(mgr.head->next != NULL, "second block exists");
    ASSERT_TRUE(mgr.head->next->is_allocated && mgr.head->next->process_id == 4, "P4 at addr 200");
    ASSERT_TRUE(mgr.head->next->start_addr == 200 && mgr.head->next->size == 150, "exact range");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_best_fit_allocation(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 1000) == MEM_OK, "init");

    /* Build layout: P1(100) P2(400) P3(100) P4(200) -> free P2(400) and P4(200), tail free(200) */
    ASSERT_TRUE(mem_allocate(&mgr, 1, "P1", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P1");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "P2", 400, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P2");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "P3", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P3");
    ASSERT_TRUE(mem_allocate(&mgr, 4, "P4", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P4");
    ASSERT_TRUE(mem_deallocate(&mgr, 2, NULL, NULL) == MEM_OK, "free P2 (400)");
    ASSERT_TRUE(mem_deallocate(&mgr, 4, NULL, NULL) == MEM_OK, "free P4 (200) -> merges with tail (400 total)");
    /* Free blocks are now 400 at addr 100 and 400 at addr 600; re-split to create 350 and 180 */
    ASSERT_TRUE(mem_allocate(&mgr, 5, "P5", 50, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P5 takes 50 from 100..500");
    /* Free blocks: 350 at addr 150, 400 at addr 600 */
    ASSERT_TRUE(mem_allocate(&mgr, 6, "P6", 220, ALLOC_BEST_FIT, NULL) == MEM_OK, "P6 Best Fit picks 350 over 400");

    const MemoryBlock *curr = mgr.head;
    bool found_p6_at_150 = false;
    while (curr != NULL) {
        if (curr->is_allocated && curr->process_id == 6 && curr->start_addr == 150) {
            found_p6_at_150 = true;
        }
        curr = curr->next;
    }
    ASSERT_TRUE(found_p6_at_150, "Best Fit placed P6 in smallest fitting block (addr 150)");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_worst_fit_allocation(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 1000) == MEM_OK, "init");

    ASSERT_TRUE(mem_allocate(&mgr, 1, "P1", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P1");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "P2", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P2");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "P3", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P3");
    ASSERT_TRUE(mem_deallocate(&mgr, 2, NULL, NULL) == MEM_OK, "free P2 (200 at addr 100)");
    /* Free blocks: 200 at addr 100, 600 at addr 400. Request 150 -> Worst Fit chooses 600 at addr 400. */
    ASSERT_TRUE(mem_allocate(&mgr, 4, "P4", 150, ALLOC_WORST_FIT, NULL) == MEM_OK, "P4 Worst Fit");

    const MemoryBlock *curr = mgr.head;
    bool found_p4_at_400 = false;
    while (curr != NULL) {
        if (curr->is_allocated && curr->process_id == 4 && curr->start_addr == 400) {
            found_p4_at_400 = true;
        }
        curr = curr->next;
    }
    ASSERT_TRUE(found_p4_at_400, "Worst Fit placed P4 in largest free block (addr 400)");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_exact_size_allocation(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 512) == MEM_OK, "init 512");
    ASSERT_TRUE(mem_allocate(&mgr, 10, "ExactProc", 512, ALLOC_BEST_FIT, NULL) == MEM_OK, "exact alloc");
    ASSERT_TRUE(mgr.head->size == 512 && mgr.head->is_allocated, "full block allocated");
    ASSERT_TRUE(mgr.head->next == NULL, "no zero-size remainder node created");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_insufficient_contiguous_memory(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 600) == MEM_OK, "init 600");

    /* Allocate 200, 200, 200 -> free first and third -> 400 total free, max contiguous = 200 */
    ASSERT_TRUE(mem_allocate(&mgr, 1, "A", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "A");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "B", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "B");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "C", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "C");
    ASSERT_TRUE(mem_deallocate(&mgr, 1, NULL, NULL) == MEM_OK, "free A");
    ASSERT_TRUE(mem_deallocate(&mgr, 3, NULL, NULL) == MEM_OK, "free C");

    ASSERT_TRUE(mem_allocate(&mgr, 4, "Big", 300, ALLOC_FIRST_FIT, NULL) == MEM_ERR_NO_SUITABLE_BLOCK,
                "300 fails despite 400 total free");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_duplicate_process_rejection(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 512) == MEM_OK, "init");

    ASSERT_TRUE(mem_allocate(&mgr, 42, "Alpha", 128, ALLOC_FIRST_FIT, NULL) == MEM_OK, "first alloc");
    ASSERT_TRUE(mem_allocate(&mgr, 42, "AlphaDup", 64, ALLOC_BEST_FIT, NULL) == MEM_ERR_DUPLICATE_PROCESS,
                "duplicate PID rejected");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_successful_deallocation_and_double_free_prevention(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 512) == MEM_OK, "init");
    ASSERT_TRUE(mem_allocate(&mgr, 7, "Worker", 128, ALLOC_FIRST_FIT, NULL) == MEM_OK, "alloc");

    size_t freed = 0;
    ASSERT_TRUE(mem_deallocate(&mgr, 7, &freed, NULL) == MEM_OK, "first dealloc succeeds");
    ASSERT_TRUE(freed == 128, "freed size matches 128");
    ASSERT_TRUE(mem_deallocate(&mgr, 7, NULL, NULL) == MEM_ERR_PROCESS_NOT_FOUND,
                "second dealloc rejected");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_adjacent_block_merging(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 900) == MEM_OK, "init 900");

    ASSERT_TRUE(mem_allocate(&mgr, 1, "P1", 300, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P1");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "P2", 300, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P2");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "P3", 300, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P3");

    size_t merged = 0;
    ASSERT_TRUE(mem_deallocate(&mgr, 1, NULL, &merged) == MEM_OK, "free P1");
    ASSERT_TRUE(merged == 0, "no merge on single free block");
    ASSERT_TRUE(mem_deallocate(&mgr, 3, NULL, &merged) == MEM_OK, "free P3");
    ASSERT_TRUE(merged == 0, "P1 and P3 separated by P2");

    /* Freeing P2 in the middle must coalesce all 3 blocks into 1 block of 900 */
    ASSERT_TRUE(mem_deallocate(&mgr, 2, NULL, &merged) == MEM_OK, "free P2");
    ASSERT_TRUE(merged == 2, "merged left and right neighbors");
    ASSERT_TRUE(mgr.head->size == 900 && !mgr.head->is_allocated && mgr.head->next == NULL,
                "single 900 KB free block restored");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_memory_statistics_validation(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 1000) == MEM_OK, "init 1000");

    /* P1=200, P2=100, P3=300, tail=400 free -> free P1(200) -> total free=600, max free=400 */
    ASSERT_TRUE(mem_allocate(&mgr, 1, "P1", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P1");
    ASSERT_TRUE(mem_allocate(&mgr, 2, "P2", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P2");
    ASSERT_TRUE(mem_allocate(&mgr, 3, "P3", 300, ALLOC_FIRST_FIT, NULL) == MEM_OK, "P3");
    ASSERT_TRUE(mem_deallocate(&mgr, 1, NULL, NULL) == MEM_OK, "free P1");

    MemoryStats stats;
    ASSERT_TRUE(mem_compute_stats(&mgr, &stats) == MEM_OK, "compute stats");
    ASSERT_TRUE(stats.total_memory == 1000, "total 1000");
    ASSERT_TRUE(stats.allocated_memory == 400, "allocated 400");
    ASSERT_TRUE(stats.free_memory == 600, "free 600");
    ASSERT_TRUE(stats.largest_free_block == 400, "largest free 400");
    ASSERT_TRUE(stats.free_block_count == 2, "2 free blocks");
    ASSERT_TRUE(stats.allocated_block_count == 2, "2 allocated blocks");
    ASSERT_TRUE(fabs(stats.utilization_percent - 40.0) < 1e-6, "utilization 40%");
    /* (1 - 400/600) * 100 = 33.3333... */
    ASSERT_TRUE(fabs(stats.external_fragmentation_percent - (100.0 / 3.0)) < 1e-4,
                "fragmentation 33.33%");

    /* Allocate remaining 400 to test zero-free-memory safety */
    ASSERT_TRUE(mem_allocate(&mgr, 4, "P4", 400, ALLOC_BEST_FIT, NULL) == MEM_OK, "P4");
    ASSERT_TRUE(mem_allocate(&mgr, 5, "P5", 200, ALLOC_BEST_FIT, NULL) == MEM_OK, "P5");
    ASSERT_TRUE(mem_compute_stats(&mgr, &stats) == MEM_OK, "stats when full");
    ASSERT_TRUE(stats.free_memory == 0 && stats.external_fragmentation_percent == 0.0,
                "zero free memory returns 0% fragmentation safely");

    mem_destroy(&mgr);
    return true;
}

/* Builds a 1000 KB pool: free 100, P2 200, free 150, P4 250, free 300. */
static bool build_fragmented_pool(MemoryManager *mgr) {
    mem_manager_construct(mgr);
    return mem_init(mgr, 1000) == MEM_OK &&
           mem_allocate(mgr, 1, "P1", 100, ALLOC_FIRST_FIT, NULL) == MEM_OK &&
           mem_allocate(mgr, 2, "P2", 200, ALLOC_FIRST_FIT, NULL) == MEM_OK &&
           mem_allocate(mgr, 3, "P3", 150, ALLOC_FIRST_FIT, NULL) == MEM_OK &&
           mem_allocate(mgr, 4, "P4", 250, ALLOC_FIRST_FIT, NULL) == MEM_OK &&
           mem_deallocate(mgr, 1, NULL, NULL) == MEM_OK &&
           mem_deallocate(mgr, 3, NULL, NULL) == MEM_OK;
}

static bool test_compaction_gathers_free_memory(void) {
    MemoryManager mgr;
    ASSERT_TRUE(build_fragmented_pool(&mgr), "fragmented pool");
    uint32_t p2_id = mgr.head->next->block_id;

    ASSERT_TRUE(mem_allocate(&mgr, 5, "Big", 500, ALLOC_BEST_FIT, NULL) == MEM_ERR_NO_SUITABLE_BLOCK,
                "500 fails before compaction");

    CompactionResult result;
    ASSERT_TRUE(mem_compact(&mgr, &result) == MEM_OK, "compact");
    ASSERT_TRUE(result.moved_block_count == 2 && result.moved_memory == 450, "cost: 2 blocks, 450 KB");
    ASSERT_TRUE(result.free_blocks_before == 3 && result.free_blocks_after == 1, "3 holes -> 1");
    ASSERT_TRUE(result.largest_free_before == 300 && result.largest_free_after == 550,
                "largest free 300 -> 550");

    const MemoryBlock *p2 = mgr.head;
    const MemoryBlock *p4 = p2->next;
    const MemoryBlock *tail = p4->next;
    ASSERT_TRUE(p2->process_id == 2 && p2->start_addr == 0 && p2->size == 200, "P2 slid to 0");
    ASSERT_TRUE(p2->block_id == p2_id && strcmp(p2->process_name, "P2") == 0, "P2 identity kept");
    ASSERT_TRUE(p4->process_id == 4 && p4->start_addr == 200 && p4->size == 250, "P4 follows P2");
    ASSERT_TRUE(!tail->is_allocated && tail->start_addr == 450 && tail->next == NULL, "free tail");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    ASSERT_TRUE(mem_allocate(&mgr, 5, "Big", 500, ALLOC_BEST_FIT, NULL) == MEM_OK,
                "500 fits after compaction");
    ASSERT_TRUE(mem_deallocate(&mgr, 2, NULL, NULL) == MEM_OK, "moved block can be freed");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid after reuse");

    mem_destroy(&mgr);
    return true;
}

static bool test_compaction_without_moves(void) {
    MemoryManager mgr;
    CompactionResult result;
    mem_manager_construct(&mgr);

    ASSERT_TRUE(mem_init(&mgr, 100) == MEM_OK, "init");
    ASSERT_TRUE(mem_compact(&mgr, &result) == MEM_OK && result.moved_memory == 0, "empty pool");
    ASSERT_TRUE(mgr.head->size == 100 && mgr.head->next == NULL, "empty pool unchanged");

    ASSERT_TRUE(mem_allocate(&mgr, 1, "A", 60, ALLOC_FIRST_FIT, NULL) == MEM_OK, "A");
    ASSERT_TRUE(mem_compact(&mgr, &result) == MEM_OK && result.moved_block_count == 0,
                "already compact");
    ASSERT_TRUE(mgr.head->next->start_addr == 60 && mgr.head->next->size == 40, "tail unchanged");

    ASSERT_TRUE(mem_allocate(&mgr, 2, "B", 40, ALLOC_FIRST_FIT, NULL) == MEM_OK, "B fills the pool");
    ASSERT_TRUE(mem_compact(&mgr, NULL) == MEM_OK, "full pool, result not requested");
    ASSERT_TRUE(mem_compact(&mgr, &result) == MEM_OK && result.free_blocks_after == 0,
                "full pool has no free block");
    ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid");

    mem_destroy(&mgr);
    return true;
}

static bool test_compaction_error_states(void) {
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_compact(NULL, NULL) == MEM_ERR_INVALID_ARG, "NULL manager");
    ASSERT_TRUE(mem_compact(&mgr, NULL) == MEM_ERR_NOT_INITIALIZED, "uninitialised pool");
    ASSERT_TRUE(!mem_compaction_would_fit(&mgr, 10), "no hint without a pool");
    return true;
}

static bool test_compaction_hint_boundaries(void) {
    MemoryManager mgr;
    ASSERT_TRUE(build_fragmented_pool(&mgr), "fragmented pool");
    /* Free: 550 KB in total, largest hole 300 KB. */
    ASSERT_TRUE(!mem_compaction_would_fit(&mgr, 0), "zero size");
    ASSERT_TRUE(!mem_compaction_would_fit(&mgr, 300), "300 already fits");
    ASSERT_TRUE(mem_compaction_would_fit(&mgr, 301), "301 needs compaction");
    ASSERT_TRUE(mem_compaction_would_fit(&mgr, 550), "550 uses all free memory");
    ASSERT_TRUE(!mem_compaction_would_fit(&mgr, 551), "551 can never fit");
    mem_destroy(&mgr);
    return true;
}

/* Repeats allocate, free and compact in a fixed pseudo-random order. */
static bool test_compaction_random_sequences(void) {
    static const AllocationStrategy strategies[] = {ALLOC_FIRST_FIT, ALLOC_BEST_FIT, ALLOC_WORST_FIT};
    MemoryManager mgr;
    mem_manager_construct(&mgr);
    ASSERT_TRUE(mem_init(&mgr, 4096) == MEM_OK, "init");

    uint32_t seed = 12345U;
    for (int step = 0; step < 20000; step++) {
        seed = seed * 1103515245U + 12345U;
        uint32_t value = (seed >> 16) & 0x7FFFU;
        int pid = (int)(value % 40U) + 1;

        if (value % 97U == 0U) {
            MemoryStats before;
            MemoryStats after;
            ASSERT_TRUE(mem_compute_stats(&mgr, &before) == MEM_OK, "stats before");
            ASSERT_TRUE(mem_compact(&mgr, NULL) == MEM_OK, "compact");
            ASSERT_TRUE(mem_compute_stats(&mgr, &after) == MEM_OK, "stats after");
            ASSERT_TRUE(after.allocated_memory == before.allocated_memory &&
                            after.allocated_block_count == before.allocated_block_count &&
                            after.free_block_count <= 1 &&
                            after.largest_free_block == before.free_memory,
                        "memory conserved in one free block");
        } else if (mem_process_exists(&mgr, pid)) {
            ASSERT_TRUE(mem_deallocate(&mgr, pid, NULL, NULL) == MEM_OK, "free");
        } else {
            MemStatus status = mem_allocate(&mgr, pid, "R", value % 300U + 1U, strategies[step % 3], NULL);
            ASSERT_TRUE(status == MEM_OK || status == MEM_ERR_NO_SUITABLE_BLOCK, "allocate");
        }
        ASSERT_TRUE(mem_verify_integrity(&mgr), "integrity valid at every step");
    }

    mem_destroy(&mgr);
    return true;
}

int main(void) {
    printf("==================================================\n");
    printf("        MemForge Automated Verification Suite     \n");
    printf("==================================================\n");

    RUN_TEST(test_memory_initialization);
    RUN_TEST(test_first_fit_allocation);
    RUN_TEST(test_best_fit_allocation);
    RUN_TEST(test_worst_fit_allocation);
    RUN_TEST(test_exact_size_allocation);
    RUN_TEST(test_insufficient_contiguous_memory);
    RUN_TEST(test_duplicate_process_rejection);
    RUN_TEST(test_successful_deallocation_and_double_free_prevention);
    RUN_TEST(test_adjacent_block_merging);
    RUN_TEST(test_memory_statistics_validation);
    RUN_TEST(test_compaction_gathers_free_memory);
    RUN_TEST(test_compaction_without_moves);
    RUN_TEST(test_compaction_error_states);
    RUN_TEST(test_compaction_hint_boundaries);
    RUN_TEST(test_compaction_random_sequences);

    printf("==================================================\n");
    printf("Results: %d / %d tests passed.\n", tests_passed, tests_run);
    printf("==================================================\n");

    return (tests_passed == tests_run) ? EXIT_SUCCESS : EXIT_FAILURE;
}
