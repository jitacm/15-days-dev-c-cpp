
#include "Compressor.hpp"
#include "Decompressor.hpp"
#include "FileUtils.hpp"
#include "HuffmanTree.hpp"

#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace zipcore;

namespace {

int gTestsRun = 0;
int gTestsPassed = 0;

#define ASSERT_TRUE(cond, msg)                                                 \
    do {                                                                       \
        if (!(cond)) {                                                         \
            std::cerr << "  [FAIL] " << (msg) << " (line " << __LINE__ << ")\n"; \
            return false;                                                      \
        }                                                                      \
    } while (0)

#define RUN_TEST(fn)                                                           \
    do {                                                                       \
        ++gTestsRun;                                                           \
        std::cout << "Running " << #fn << " ... ";                             \
        if (fn()) {                                                            \
            ++gTestsPassed;                                                    \
            std::cout << "PASS\n";                                             \
        } else {                                                               \
            std::cout << "FAIL\n";                                             \
        }                                                                      \
    } while (0)

void writeBytes(const std::string& path, const std::vector<uint8_t>& data) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);

    if (!out.is_open()) {
        throw std::runtime_error("Cannot open test fixture: " + path);
    }

    if (!data.empty()) {
        out.write(reinterpret_cast<const char*>(data.data()),
                  static_cast<std::streamsize>(data.size()));
    }

    if (!out) {
        throw std::runtime_error("Cannot write test fixture: " + path);
    }
}

std::vector<uint8_t> readBytes(const std::string& path) {
    std::ifstream in(path, std::ios::binary);

    if (!in.is_open()) {
        throw std::runtime_error("Cannot read test fixture: " + path);
    }

    return std::vector<uint8_t>(
        std::istreambuf_iterator<char>(in),
        std::istreambuf_iterator<char>());
}

bool test_empty_file_compression() {
    const std::string inPath = "output/test_empty_in.txt";
    const std::string zPath = "output/test_empty.zcore";
    const std::string outPath = "output/test_empty_out.txt";

    writeBytes(inPath, {});

    Compressor comp;
    CompressionStats cs = comp.compressFile(inPath, zPath);

    ASSERT_TRUE(cs.originalSize == 0, "original size is 0");
    ASSERT_TRUE(cs.compressedSize == 16, "header-only 16-byte archive");

    Decompressor decomp;
    DecompressionStats ds = decomp.decompressFile(zPath, outPath);

    ASSERT_TRUE(ds.restoredSize == 0, "restored size is 0");
    ASSERT_TRUE(FileUtils::compareFilesByteByByte(inPath, outPath).identical,
                "empty round-trip matches");

    FileUtils::removeFileQuietly(inPath);
    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_single_symbol_file() {
    const std::string inPath = "output/test_single_in.txt";
    const std::string zPath = "output/test_single.zcore";
    const std::string outPath = "output/test_single_out.txt";

    std::vector<uint8_t> payload(150, static_cast<uint8_t>('Z'));
    writeBytes(inPath, payload);

    Compressor comp;
    CompressionStats cs = comp.compressFile(inPath, zPath);

    ASSERT_TRUE(cs.uniqueSymbols == 1, "1 unique symbol");
    ASSERT_TRUE(cs.compressedSize < cs.originalSize,
                "single-symbol file compresses");

    Decompressor decomp;
    DecompressionStats ds = decomp.decompressFile(zPath, outPath);

    ASSERT_TRUE(ds.restoredSize == 150, "restored 150 bytes");
    ASSERT_TRUE(FileUtils::compareFilesByteByByte(inPath, outPath).identical,
                "single-symbol round-trip matches");

    FileUtils::removeFileQuietly(inPath);
    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_normal_text_compression() {
    const std::string zPath = "output/test_article.zcore";
    const std::string outPath = "output/test_article_out.txt";

    Compressor comp;
    CompressionStats cs = comp.compressFile("data/article.txt", zPath);

    ASSERT_TRUE(cs.originalSize > 0, "non-empty article");
    ASSERT_TRUE(cs.compressedSize < cs.originalSize,
                "article compresses smaller");

    Decompressor decomp;
    decomp.decompressFile(zPath, outPath);

    ASSERT_TRUE(
        FileUtils::compareFilesByteByByte("data/article.txt", outPath).identical,
        "article restored identically");

    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_binary_file_restoration() {
    const std::string inPath = "output/test_bin_in.bin";
    const std::string zPath = "output/test_bin.zcore";
    const std::string outPath = "output/test_bin_out.bin";

    std::vector<uint8_t> raw;

    for (int i = 0; i < 256; ++i) {
        raw.push_back(static_cast<uint8_t>(i));
    }

    for (int i = 0; i < 200; ++i) {
        raw.push_back(0x00);
        raw.push_back(0xFF);
    }

    writeBytes(inPath, raw);

    Compressor comp;
    comp.compressFile(inPath, zPath);

    Decompressor decomp;
    decomp.decompressFile(zPath, outPath);

    ASSERT_TRUE(FileUtils::compareFilesByteByByte(inPath, outPath).identical,
                "all 256 byte values including 0x00 and 0xFF preserved");

    FileUtils::removeFileQuietly(inPath);
    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_frequency_table_accuracy() {
    const std::string inPath = "output/test_freq.bin";

    writeBytes(inPath, {'A', 'A', 'A', 'B', 'B', 0x00, 0xFF});

    FrequencyReport rep = FileUtils::analyzeFrequencies(inPath);

    ASSERT_TRUE(rep.totalBytes == 7, "total 7 bytes");
    ASSERT_TRUE(rep.uniqueSymbols == 4, "4 unique symbols");
    ASSERT_TRUE(rep.frequencies['A'] == 3, "A freq 3");
    ASSERT_TRUE(rep.frequencies['B'] == 2, "B freq 2");
    ASSERT_TRUE(rep.frequencies[0x00] == 1, "0x00 freq 1");
    ASSERT_TRUE(rep.frequencies[0xFF] == 1, "0xFF freq 1");

    FileUtils::removeFileQuietly(inPath);

    return true;
}

bool test_huffman_tree_correctness() {
    std::array<uint64_t, 256> freqs{};

    freqs['A'] = 50;
    freqs['B'] = 25;
    freqs['C'] = 10;
    freqs['D'] = 5;

    HuffmanTree tree;
    tree.build(freqs);

    const auto& codes = tree.codeTable();

    ASSERT_TRUE(!tree.empty(), "tree built");
    ASSERT_TRUE(codes['A'].size() <= codes['B'].size(),
                "frequent A not longer than B");
    ASSERT_TRUE(codes['B'].size() <= codes['C'].size(),
                "B not longer than C");
    ASSERT_TRUE(codes['C'].size() <= codes['D'].size(),
                "C not longer than D");
    ASSERT_TRUE(codes['A'].size() == 1,
                "A gets 1-bit code in skewed 4-symbol tree");

    return true;
}

bool test_prefix_free_code_validation() {
    FrequencyReport rep = FileUtils::analyzeFrequencies("data/sample.txt");

    HuffmanTree tree;
    tree.build(rep.frequencies);

    ASSERT_TRUE(tree.validatePrefixFree(),
                "generated Huffman codes are prefix-free");

    return true;
}

bool test_corrupted_archive_rejection() {
    const std::string badPath = "output/test_bad_magic.zcore";
    const std::string outPath = "output/test_bad_out.txt";

    writeBytes(badPath,
               {'B', 'A', 'D', '!', 1, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0});

    Decompressor decomp;
    bool threw = false;

    try {
        decomp.decompressFile(badPath, outPath);
    } catch (const std::exception&) {
        threw = true;
    }

    ASSERT_TRUE(threw, "invalid magic header throws exception");
    ASSERT_TRUE(!FileUtils::fileExists(outPath),
                "failed output cleaned up");

    FileUtils::removeFileQuietly(badPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_truncated_archive_rejection() {
    const std::string zPath = "output/test_trunc_src.zcore";
    const std::string truncPath = "output/test_trunc.zcore";
    const std::string outPath = "output/test_trunc_out.txt";

    Compressor comp;
    comp.compressFile("data/sample.txt", zPath);

    std::vector<uint8_t> archiveBytes = readBytes(zPath);

    ASSERT_TRUE(archiveBytes.size() > 20,
                "archive large enough to truncate");

    archiveBytes.resize(archiveBytes.size() - 5);
    writeBytes(truncPath, archiveBytes);

    Decompressor decomp;
    bool threw = false;

    try {
        decomp.decompressFile(truncPath, outPath);
    } catch (const std::exception&) {
        threw = true;
    }

    ASSERT_TRUE(threw, "truncated payload rejected");
    ASSERT_TRUE(!FileUtils::fileExists(outPath),
                "partial output file removed on failure");

    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(truncPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_nonzero_padding_bits_rejected() {
    const std::string inPath = "output/test_padding_in.bin";
    const std::string zPath = "output/test_padding_bad.zcore";
    const std::string outPath = "output/test_padding_out.bin";

    // Two symbols produce one-bit Huffman codes.
    // Three input bytes therefore produce three valid bits.
    writeBytes(inPath, {'A', 'B', 'B'});

    Compressor comp;
    CompressionStats cs = comp.compressFile(inPath, zPath);

    ASSERT_TRUE(cs.uniqueSymbols == 2,
                "input contains exactly two unique symbols");
    ASSERT_TRUE(cs.paddingBits == 5,
                "three encoded bits require five padding bits");

    std::vector<uint8_t> archiveBytes = readBytes(zPath);

    ASSERT_TRUE(!archiveBytes.empty(), "archive contains payload");

    // Set an unused padding bit in the final payload byte.
    archiveBytes.back() |= 0x01;
    writeBytes(zPath, archiveBytes);

    Decompressor decomp;
    bool threw = false;

    try {
        decomp.decompressFile(zPath, outPath);
    } catch (const std::exception&) {
        threw = true;
    }

    ASSERT_TRUE(threw,
                "non-zero padding bits must cause decompression failure");
    ASSERT_TRUE(!FileUtils::fileExists(outPath),
                "incomplete output file is removed");

    FileUtils::removeFileQuietly(inPath);
    FileUtils::removeFileQuietly(zPath);
    FileUtils::removeFileQuietly(outPath);

    return true;
}

bool test_byte_for_byte_round_trip_datasets() {
    const std::vector<std::string> files = {
        "data/sample.txt",
        "data/repeated.txt",
        "data/records.csv",
        "data/single_symbol.txt",
        "data/binary_sample.bin"
    };

    Compressor comp;
    Decompressor decomp;

    for (std::size_t i = 0; i < files.size(); ++i) {
        std::string zPath =
            "output/test_rt_" + std::to_string(i) + ".zcore";
        std::string outPath =
            "output/test_rt_" + std::to_string(i) + ".out";

        comp.compressFile(files[i], zPath);
        decomp.decompressFile(zPath, outPath);

        VerificationResult ver =
            FileUtils::compareFilesByteByByte(files[i], outPath);

        FileUtils::removeFileQuietly(zPath);
        FileUtils::removeFileQuietly(outPath);

        ASSERT_TRUE(ver.identical,
                    ("round-trip mismatch for " + files[i]).c_str());
    }

    return true;
}

}  // namespace

int main() {
    std::cout << "==================================================\n";
    std::cout << "        ZipCore Automated Verification Suite      \n";
    std::cout << "==================================================\n";

    RUN_TEST(test_empty_file_compression);
    RUN_TEST(test_single_symbol_file);
    RUN_TEST(test_normal_text_compression);
    RUN_TEST(test_binary_file_restoration);
    RUN_TEST(test_frequency_table_accuracy);
    RUN_TEST(test_huffman_tree_correctness);
    RUN_TEST(test_prefix_free_code_validation);
    RUN_TEST(test_corrupted_archive_rejection);
    RUN_TEST(test_truncated_archive_rejection);
    RUN_TEST(test_nonzero_padding_bits_rejected);
    RUN_TEST(test_byte_for_byte_round_trip_datasets);

    std::cout << "==================================================\n";
    std::cout << "Results: " << gTestsPassed << " / " << gTestsRun
              << " tests passed.\n";
    std::cout << "==================================================\n";

    return (gTestsPassed == gTestsRun) ? EXIT_SUCCESS : EXIT_FAILURE;
}
