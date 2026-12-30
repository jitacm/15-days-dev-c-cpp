# MemForge Manual & Automated Test Cases

| Test ID | Test Scenario | Input / Sequence | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| MF-01 | Memory initialization | `mem_init(&mgr, 1024)` and invalid `0` | `0` returns `MEM_ERR_INVALID_SIZE`; `1024` creates 1 free block `[0..1023]` | `test_memory_initialization` |
| MF-02 | First Fit allocation | Free blocks of 300 KB at `200` and 300 KB at `700`; request 150 KB | Placed in first free block at address `200..349` | `test_first_fit_allocation` |
| MF-03 | Best Fit allocation | Free blocks of 350 KB (`150`) and 400 KB (`600`); request 220 KB | Placed in smaller 350 KB block at `150` | `test_best_fit_allocation` |
| MF-04 | Worst Fit allocation | Free blocks of 200 KB (`100`) and 600 KB (`400`); request 150 KB | Placed in largest 600 KB block at `400` | `test_worst_fit_allocation` |
| MF-05 | Exact-size allocation | 512 KB free block; request 512 KB | Allocated without creating a 0 KB remainder node | `test_exact_size_allocation` |
| MF-06 | Insufficient contiguous memory | 400 KB total free split as 200 KB + 200 KB; request 300 KB | Returns `MEM_ERR_NO_SUITABLE_BLOCK` | `test_insufficient_contiguous_memory` |
| MF-07 | Duplicate process ID | Allocate PID 42 twice | Second call returns `MEM_ERR_DUPLICATE_PROCESS` | `test_duplicate_process_rejection` |
| MF-08 | Deallocation & double-free check | Free PID 7 twice | First returns `MEM_OK` (128 KB); second returns `MEM_ERR_PROCESS_NOT_FOUND` | `test_successful_deallocation_and_double_free_prevention` |
| MF-09 | Adjacent block coalescing | Three 300 KB blocks; free P1, P3, then P2 | Freeing P2 merges 2 neighbors into single 900 KB block | `test_adjacent_block_merging` |
| MF-10 | Statistics & zero-free edge case | 400 KB used, 600 KB free (max 400 KB); then 1000 KB used | Util=40%, Frag=33.33%; Full memory yields Frag=0.00% | `test_memory_statistics_validation` |
| MF-11 | Interactive menu validation | Enter `"abc"` or `99` at main menu | Error printed cleanly; prompt re-displayed without crash | Interactive CLI |
| MF-12 | Strategy comparison script | Load `data/comparison.txt` in mode 2 | Side-by-side table showing differing allocations across strategies | Interactive CLI |
| MF-13 | Compaction | Holes of 100, 150 and 300 KB; request 500 KB before and after compaction | Fails, then succeeds; 2 blocks (450 KB) moved, one free block left | `test_compaction_gathers_free_memory` |
| MF-14 | Compaction with nothing to move | Empty pool, already compact pool, full pool | `MEM_OK` with 0 blocks moved and the layout unchanged | `test_compaction_without_moves` |
| MF-15 | Compaction errors | `NULL` manager; uninitialised pool | `MEM_ERR_INVALID_ARG`; `MEM_ERR_NOT_INITIALIZED` | `test_compaction_error_states` |
| MF-16 | Compaction hint limits | 550 KB free, largest hole 300 KB; sizes 0, 300, 301, 550, 551 | Hint only for 301 and 550 | `test_compaction_hint_boundaries` |
| MF-17 | Random allocate, free and compact steps | 20,000 steps from a fixed seed | Integrity holds at every step; used memory is conserved | `test_compaction_random_sequences` |
| MF-18 | Compaction script | Load `data/compaction.txt` in mode 1 | First 350 KB request fails, `COMPACT` moves 340 KB, second request succeeds | Interactive CLI |
