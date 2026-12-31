# ZipCore Manual & Automated Test Cases

| Test ID | Test Scenario | Input | Expected Output | Verification Method |
| :--- | :--- | :--- | :--- | :--- |
| ZC-01 | Empty file compression | 0-byte file (`data/empty.txt`) | 16-byte header `.zcore`; restores to 0 bytes | `test_empty_file_compression` |
| ZC-02 | Single-symbol file | 150 `'Z'` bytes | `uniqueSymbols == 1`, compressed smaller, exact 150-byte restore | `test_single_symbol_file` |
| ZC-03 | Normal text compression | `data/article.txt` | Compressed archive smaller than original; byte-identical restore | `test_normal_text_compression` |
| ZC-04 | Binary file restoration | All 256 byte values (`0x00..0xFF`) | Exact binary match after compress/decompress | `test_binary_file_restoration` |
| ZC-05 | Frequency table accuracy | `{'A','A','A','B','B',0x00,0xFF}` | Total=7, Unique=4, counts `3, 2, 1, 1` | `test_frequency_table_accuracy` |
| ZC-06 | Huffman tree correctness | Skewed frequencies `50, 25, 10, 5` | Higher-frequency symbols receive shorter or equal code lengths | `test_huffman_tree_correctness` |
| ZC-07 | Prefix-free code validation | `data/sample.txt` | No generated code is a prefix of any other code | `test_prefix_free_code_validation` |
| ZC-08 | Corrupted archive rejection | Archive with `"BAD!"` magic bytes | Throws exception and removes incomplete output | `test_corrupted_archive_rejection` |
| ZC-09 | Truncated archive rejection | Valid archive truncated by 5 bytes | Throws exception and cleans up partial output file | `test_truncated_archive_rejection` |
| ZC-10 | Multi-dataset round-trip | `sample.txt`, `repeated.txt`, `records.csv`, `single_symbol.txt`, `binary_sample.bin` | All 5 files restore byte-for-byte identical | `test_byte_for_byte_round_trip_datasets` |
| ZC-11 | Same-path overwrite protection | Compress `data/sample.txt` to `data/sample.txt` | Rejected immediately without touching source file | Interactive CLI |
| ZC-12 | Non-zero padding-bit rejection | Two-symbol input ABB with one corrupted padding bit | Decompression throws and removes incomplete output | test_nonzero_padding_bits_rejected |
