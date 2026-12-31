#include "Compressor.hpp"
#include "Decompressor.hpp"
#include "FileUtils.hpp"
#include "HuffmanTree.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace zipcore;

namespace {

struct SessionMetrics {
    bool hasCompression = false;
    CompressionStats lastCompression;
    bool hasDecompression = false;
    DecompressionStats lastDecompression;
};

std::string trim(const std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    std::size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

bool readLineTrimmed(std::string& out) {
    if (!std::getline(std::cin, out)) {
        return false;
    }
    out = trim(out);
    return true;
}

bool promptInt(const std::string& prompt, int& outVal) {
    std::cout << prompt;
    std::string line;
    if (!readLineTrimmed(line) || line.empty()) {
        return false;
    }
    try {
        std::size_t idx = 0;
        int val = std::stoi(line, &idx);
        if (idx != line.size()) {
            return false;
        }
        outVal = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool promptNonEmptyString(const std::string& prompt, std::string& outStr) {
    std::cout << prompt;
    if (!readLineTrimmed(outStr)) {
        return false;
    }
    return !outStr.empty();
}

bool promptConfirm(const std::string& prompt) {
    std::cout << prompt << " (y/n): ";
    std::string line;
    if (!readLineTrimmed(line)) {
        return false;
    }
    return line == "y" || line == "Y";
}

void waitEnter() {
    std::cout << "\nPress Enter to return to the main menu...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

void printBanner() {
    std::cout << "\n";
    std::cout << "+======================================================================+\n";
    std::cout << "|            ZIPCORE - LOSSLESS HUFFMAN COMPRESSION UTILITY            |\n";
    std::cout << "|       Byte Frequency Analysis, Prefix Codes & .zcore Archiving       |\n";
    std::cout << "+======================================================================+\n";
}

void printMenu() {
    std::cout << "\n";
    std::cout << "+----------------------------------------------------------------------+\n";
    std::cout << "|  1. Analyze File Frequencies                                         |\n";
    std::cout << "|  2. Generate Huffman Codes                                           |\n";
    std::cout << "|  3. Compress File (.zcore)                                           |\n";
    std::cout << "|  4. Decompress File                                                  |\n";
    std::cout << "|  5. Verify Restored File (Byte-by-Byte)                              |\n";
    std::cout << "|  6. View Compression Statistics                                      |\n";
    std::cout << "|  7. Exit                                                             |\n";
    std::cout << "+----------------------------------------------------------------------+\n";
}

std::string promptSampleOrCustomPath(const std::string& promptLabel) {
    std::cout << "\n  Sample Files (or choose 8 for custom path):\n";
    std::cout << "    1. data/sample.txt\n";
    std::cout << "    2. data/repeated.txt\n";
    std::cout << "    3. data/article.txt\n";
    std::cout << "    4. data/records.csv\n";
    std::cout << "    5. data/empty.txt\n";
    std::cout << "    6. data/single_symbol.txt\n";
    std::cout << "    7. data/binary_sample.bin\n";
    std::cout << "    8. Enter custom file path\n";

    int choice = 0;
    if (!promptInt("  Select source (1-8): ", choice) || choice < 1 || choice > 8) {
        return "";
    }

    switch (choice) {
        case 1: return "data/sample.txt";
        case 2: return "data/repeated.txt";
        case 3: return "data/article.txt";
        case 4: return "data/records.csv";
        case 5: return "data/empty.txt";
        case 6: return "data/single_symbol.txt";
        case 7: return "data/binary_sample.bin";
        case 8: {
            std::string custom;
            if (!promptNonEmptyString("  " + promptLabel, custom)) {
                return "";
            }
            return custom;
        }
        default: return "";
    }
}

void handleAnalyzeFrequencies() {
    std::string path = promptSampleOrCustomPath("Enter input file path: ");
    if (path.empty()) {
        std::cout << "  [Error] Invalid file selection.\n";
        return;
    }

    try {
        FrequencyReport report = FileUtils::analyzeFrequencies(path);
        std::cout << "\n  File: " << path << "\n";
        std::cout << "  Total Bytes: " << report.totalBytes
                  << " | Unique Symbols: " << report.uniqueSymbols << "\n";

        if (report.totalBytes == 0) {
            std::cout << "  [Info] The file is empty (0 bytes).\n";
            return;
        }

        std::vector<std::pair<uint8_t, uint64_t>> rows;
        for (std::size_t i = 0; i < 256; ++i) {
            if (report.frequencies[i] > 0) {
                rows.emplace_back(static_cast<uint8_t>(i), report.frequencies[i]);
            }
        }
        std::sort(rows.begin(), rows.end(), [](const auto& a, const auto& b) {
            if (a.second != b.second) {
                return a.second > b.second;
            }
            return a.first < b.first;
        });

        std::cout << "\n+--------------------+--------------+--------------+\n";
        std::cout << "| " << std::left << std::setw(18) << "Byte / Character"
                  << " | " << std::right << std::setw(12) << "Frequency"
                  << " | " << std::right << std::setw(12) << "Occurrence %" << " |\n";
        std::cout << "+--------------------+--------------+--------------+\n";

        for (const auto& row : rows) {
            double pct = (static_cast<double>(row.second) /
                          static_cast<double>(report.totalBytes)) *
                         100.0;
            std::cout << "| " << std::left << std::setw(18)
                      << FileUtils::formatByteLabel(row.first)
                      << " | " << std::right << std::setw(12) << row.second
                      << " | " << std::right << std::setw(11) << std::fixed
                      << std::setprecision(2) << pct << "% |\n";
        }
        std::cout << "+--------------------+--------------+--------------+\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleGenerateCodes() {
    std::string path = promptSampleOrCustomPath("Enter input file path: ");
    if (path.empty()) {
        std::cout << "  [Error] Invalid file selection.\n";
        return;
    }

    try {
        FrequencyReport report = FileUtils::analyzeFrequencies(path);
        if (report.totalBytes == 0) {
            std::cout << "\n  [Info] File is empty (0 bytes); no Huffman codes needed.\n";
            return;
        }

        HuffmanTree tree;
        tree.build(report.frequencies);
        const auto& codes = tree.codeTable();

        std::vector<uint8_t> symbols = tree.activeSymbols();
        std::sort(symbols.begin(), symbols.end(), [&](uint8_t a, uint8_t b) {
            if (codes[a].size() != codes[b].size()) {
                return codes[a].size() < codes[b].size();
            }
            return a < b;
        });

        std::cout << "\n  Prefix-Free Verification: "
                  << (tree.validatePrefixFree() ? "VALID" : "INVALID") << "\n";
        std::cout << "+--------------------+------------+--------+--------------------------+\n";
        std::cout << "| " << std::left << std::setw(18) << "Byte / Character"
                  << " | " << std::right << std::setw(10) << "Frequency"
                  << " | " << std::right << std::setw(6) << "Bits"
                  << " | " << std::left << std::setw(24) << "Huffman Code" << " |\n";
        std::cout << "+--------------------+------------+--------+--------------------------+\n";

        for (uint8_t sym : symbols) {
            std::cout << "| " << std::left << std::setw(18) << FileUtils::formatByteLabel(sym)
                      << " | " << std::right << std::setw(10) << report.frequencies[sym]
                      << " | " << std::right << std::setw(6) << codes[sym].size()
                      << " | " << std::left << std::setw(24) << codes[sym] << " |\n";
        }
        std::cout << "+--------------------+------------+--------+--------------------------+\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleCompress(SessionMetrics& metrics) {
    std::string inputPath = promptSampleOrCustomPath("Enter input file path to compress: ");
    if (inputPath.empty()) {
        std::cout << "  [Error] Invalid input selection.\n";
        return;
    }

    std::cout << "  Enter output .zcore path (e.g. output/archive.zcore): ";
    std::string outputPath;
    if (!readLineTrimmed(outputPath) || outputPath.empty()) {
        std::cout << "  [Error] Output path cannot be empty.\n";
        return;
    }

    if (FileUtils::pathsReferToSameTarget(inputPath, outputPath)) {
        std::cout << "  [Error] Output path cannot be the same as the input file.\n";
        return;
    }

    if (FileUtils::fileExists(outputPath)) {
        if (!promptConfirm("  Destination file already exists. Overwrite?")) {
            std::cout << "  Compression cancelled.\n";
            return;
        }
    }

    try {
        Compressor compressor;
        CompressionStats stats = compressor.compressFile(inputPath, outputPath);
        metrics.hasCompression = true;
        metrics.lastCompression = stats;

        std::cout << "\n  [OK] Compression completed successfully.\n";
        std::cout << "  Archive saved to  : " << stats.outputPath << "\n";
        std::cout << "  Original size     : " << stats.originalSize << " bytes\n";
        std::cout << "  Compressed size   : " << stats.compressedSize << " bytes "
                  << "(header: " << stats.headerSize << ", payload: " << stats.payloadSize << ")\n";
        std::cout << "  Space saved       : " << std::fixed << std::setprecision(2)
                  << stats.spaceSavedPercent << "%\n";
        if (stats.compressedSize > stats.originalSize) {
            std::cout << "  [Note] Archive is larger than input due to header/entropy overhead.\n";
        }
        std::cout << "  Duration          : " << std::fixed << std::setprecision(3)
                  << stats.durationMs << " ms\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleDecompress(SessionMetrics& metrics) {
    std::string archivePath;
    if (!promptNonEmptyString("  Enter .zcore archive path: ", archivePath)) {
        std::cout << "  [Error] Archive path cannot be empty.\n";
        return;
    }

    std::string outputPath;
    if (!promptNonEmptyString("  Enter restored output file path (e.g. output/restored.txt): ",
                              outputPath)) {
        std::cout << "  [Error] Output path cannot be empty.\n";
        return;
    }

    if (FileUtils::pathsReferToSameTarget(archivePath, outputPath)) {
        std::cout << "  [Error] Output path cannot overwrite the archive file.\n";
        return;
    }

    if (FileUtils::fileExists(outputPath)) {
        if (!promptConfirm("  Target output file already exists. Overwrite?")) {
            std::cout << "  Decompression cancelled.\n";
            return;
        }
    }

    try {
        Decompressor decompressor;
        DecompressionStats stats = decompressor.decompressFile(archivePath, outputPath);
        metrics.hasDecompression = true;
        metrics.lastDecompression = stats;

        std::cout << "\n  [OK] Decompression completed successfully.\n";
        std::cout << "  Restored file     : " << stats.outputPath << "\n";
        std::cout << "  Archive size      : " << stats.archiveSize << " bytes\n";
        std::cout << "  Restored size     : " << stats.restoredSize << " bytes\n";
        std::cout << "  Duration          : " << std::fixed << std::setprecision(3)
                  << stats.durationMs << " ms\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleVerifyRoundTrip() {
    std::string pathA;
    std::string pathB;
    if (!promptNonEmptyString("  Enter original file path: ", pathA) ||
        !promptNonEmptyString("  Enter restored file path: ", pathB)) {
        std::cout << "  [Error] Both file paths are required.\n";
        return;
    }

    try {
        VerificationResult res = FileUtils::compareFilesByteByByte(pathA, pathB);
        std::cout << "\n  First file size   : " << res.firstFileSize << " bytes\n";
        std::cout << "  Second file size  : " << res.secondFileSize << " bytes\n";
        std::cout << "  Verification      : " << (res.identical ? "[MATCH] " : "[MISMATCH] ")
                  << res.message << "\n";
    } catch (const std::exception& ex) {
        std::cout << "  [Error] " << ex.what() << "\n";
    }
}

void handleViewStats(const SessionMetrics& metrics) {
    if (!metrics.hasCompression && !metrics.hasDecompression) {
        std::cout << "\n  [Info] No compression or decompression runs recorded in this session yet.\n";
        return;
    }

    if (metrics.hasCompression) {
        const auto& c = metrics.lastCompression;
        std::cout << "\n+----------------------------------------------------------------------+\n";
        std::cout << "|                      LAST COMPRESSION SUMMARY                        |\n";
        std::cout << "+--------------------------------------+-------------------------------+\n";
        std::cout << "| " << std::left << std::setw(36) << "Input File" << " | "
                  << std::right << std::setw(29) << c.inputPath.substr(0, 29) << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Archive File" << " | "
                  << std::right << std::setw(29) << c.outputPath.substr(0, 29) << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Original File Size (bytes)" << " | "
                  << std::right << std::setw(29) << c.originalSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Archive Header Size (bytes)" << " | "
                  << std::right << std::setw(29) << c.headerSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Compressed Payload Size (bytes)" << " | "
                  << std::right << std::setw(29) << c.payloadSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Total Compressed Size (bytes)" << " | "
                  << std::right << std::setw(29) << c.compressedSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Compression Ratio" << " | "
                  << std::right << std::setw(29) << std::fixed << std::setprecision(4)
                  << c.compressionRatio << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Space Saved (%)" << " | "
                  << std::right << std::setw(28) << std::fixed << std::setprecision(2)
                  << c.spaceSavedPercent << "% |\n";
        std::cout << "| " << std::left << std::setw(36) << "Compression Duration (ms)" << " | "
                  << std::right << std::setw(29) << std::fixed << std::setprecision(3)
                  << c.durationMs << " |\n";
        std::cout << "+--------------------------------------+-------------------------------+\n";
    }

    if (metrics.hasDecompression) {
        const auto& d = metrics.lastDecompression;
        std::cout << "\n+----------------------------------------------------------------------+\n";
        std::cout << "|                     LAST DECOMPRESSION SUMMARY                       |\n";
        std::cout << "+--------------------------------------+-------------------------------+\n";
        std::cout << "| " << std::left << std::setw(36) << "Archive File" << " | "
                  << std::right << std::setw(29) << d.inputPath.substr(0, 29) << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Restored File" << " | "
                  << std::right << std::setw(29) << d.outputPath.substr(0, 29) << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Archive Size (bytes)" << " | "
                  << std::right << std::setw(29) << d.archiveSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Restored Size (bytes)" << " | "
                  << std::right << std::setw(29) << d.restoredSize << " |\n";
        std::cout << "| " << std::left << std::setw(36) << "Decompression Duration (ms)" << " | "
                  << std::right << std::setw(29) << std::fixed << std::setprecision(3)
                  << d.durationMs << " |\n";
        std::cout << "+--------------------------------------+-------------------------------+\n";
    }
}

}  // namespace

int main() {
    SessionMetrics metrics;
    printBanner();

    bool running = true;
    while (running) {
        printMenu();
        int choice = 0;
        if (!promptInt("Select an option (1-7): ", choice)) {
            if (std::cin.eof()) {
                std::cout << "\nEnd of input detected. Exiting ZipCore.\n";
                break;
            }
            std::cout << "\n  [Error] Please enter a valid integer option (1-7).\n";
            continue;
        }

        switch (choice) {
            case 1:
                handleAnalyzeFrequencies();
                break;
            case 2:
                handleGenerateCodes();
                break;
            case 3:
                handleCompress(metrics);
                break;
            case 4:
                handleDecompress(metrics);
                break;
            case 5:
                handleVerifyRoundTrip();
                break;
            case 6:
                handleViewStats(metrics);
                break;
            case 7:
                if (promptConfirm("Are you sure you want to exit ZipCore?")) {
                    running = false;
                }
                break;
            default:
                std::cout << "\n  [Error] Option " << choice << " is out of range (1-7).\n";
                break;
        }

        if (running && !std::cin.eof()) {
            waitEnter();
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
