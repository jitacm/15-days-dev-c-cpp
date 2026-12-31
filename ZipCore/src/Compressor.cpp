#include "Compressor.hpp"

#include "BitWriter.hpp"
#include "FileUtils.hpp"
#include "HuffmanTree.hpp"

#include <chrono>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace zipcore {

namespace {

void writeUint16LE(std::ostream& out, uint16_t val) {
    uint8_t bytes[2] = {
        static_cast<uint8_t>(val & 0xFFU),
        static_cast<uint8_t>((val >> 8) & 0xFFU)
    };
    out.write(reinterpret_cast<const char*>(bytes), 2);
}

void writeUint64LE(std::ostream& out, uint64_t val) {
    uint8_t bytes[8];
    for (int i = 0; i < 8; ++i) {
        bytes[i] = static_cast<uint8_t>((val >> (8 * i)) & 0xFFULL);
    }
    out.write(reinterpret_cast<const char*>(bytes), 8);
}

}  // namespace

CompressionStats Compressor::compressFile(const std::string& inputPath,
                                          const std::string& outputPath) {
    if (inputPath.empty() || outputPath.empty()) {
        throw std::invalid_argument("Input and output paths must not be empty.");
    }
    if (FileUtils::pathsReferToSameTarget(inputPath, outputPath)) {
        throw std::invalid_argument("Output path must differ from input file path.");
    }
    if (!FileUtils::isReadableFile(inputPath)) {
        throw std::runtime_error("Input file does not exist or is not readable: " + inputPath);
    }

    auto startTime = std::chrono::steady_clock::now();

    FrequencyReport freqReport = FileUtils::analyzeFrequencies(inputPath);
    HuffmanTree tree;
    tree.build(freqReport.frequencies);

    std::ofstream out(outputPath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to create compressed archive: " + outputPath);
    }

    CompressionStats stats;
    stats.inputPath = inputPath;
    stats.outputPath = outputPath;
    stats.originalSize = freqReport.totalBytes;
    stats.uniqueSymbols = freqReport.uniqueSymbols;

    try {
        // Reserve 16-byte fixed header; padding byte at offset 5 is patched after encoding.
        const uint8_t magic[4] = {'Z', 'C', 'O', 'R'};
        out.write(reinterpret_cast<const char*>(magic), 4);
        uint8_t version = FORMAT_VERSION;
        uint8_t initialPadding = 0;
        out.write(reinterpret_cast<const char*>(&version), 1);
        out.write(reinterpret_cast<const char*>(&initialPadding), 1);
        writeUint64LE(out, freqReport.totalBytes);
        writeUint16LE(out, static_cast<uint16_t>(freqReport.uniqueSymbols));

        for (std::size_t sym = 0; sym < 256; ++sym) {
            if (freqReport.frequencies[sym] > 0) {
                uint8_t byteSym = static_cast<uint8_t>(sym);
                out.write(reinterpret_cast<const char*>(&byteSym), 1);
                writeUint64LE(out, freqReport.frequencies[sym]);
            }
        }

        if (!out) {
            throw std::runtime_error("Failed while writing archive header.");
        }

        stats.headerSize = 16ULL + static_cast<uint64_t>(freqReport.uniqueSymbols) * 9ULL;

        if (freqReport.totalBytes > 0) {
            std::ifstream in(inputPath, std::ios::binary);
            if (!in.is_open()) {
                throw std::runtime_error("Unable to re-open input file for encoding: " + inputPath);
            }

            BitWriter writer(out);
            const auto& codes = tree.codeTable();
            std::vector<char> chunk(65536);

            while (in.read(chunk.data(), static_cast<std::streamsize>(chunk.size())) ||
                   in.gcount() > 0) {
                std::streamsize count = in.gcount();
                for (std::streamsize i = 0; i < count; ++i) {
                    uint8_t byte = static_cast<uint8_t>(chunk[static_cast<std::size_t>(i)]);
                    writer.writeBits(codes[byte]);
                }
            }

            if (in.bad()) {
                throw std::runtime_error("I/O error while reading input file during compression.");
            }

            stats.paddingBits = writer.flush();
            stats.payloadSize = writer.bytesWritten();

            out.seekp(5, std::ios::beg);
            out.write(reinterpret_cast<const char*>(&stats.paddingBits), 1);
            if (!out) {
                throw std::runtime_error("Failed to update padding metadata in archive header.");
            }
        }

        out.flush();
        if (!out) {
            throw std::runtime_error("Failed to finalize compressed archive on disk.");
        }
        out.close();

        stats.compressedSize = stats.headerSize + stats.payloadSize;
        if (stats.originalSize > 0) {
            stats.compressionRatio =
                static_cast<double>(stats.compressedSize) / static_cast<double>(stats.originalSize);
            stats.spaceSavedPercent =
                (1.0 - stats.compressionRatio) * 100.0;
        } else {
            stats.compressionRatio = 0.0;
            stats.spaceSavedPercent = 0.0;
        }

        auto endTime = std::chrono::steady_clock::now();
        stats.durationMs =
            std::chrono::duration<double, std::milli>(endTime - startTime).count();
    } catch (...) {
        out.close();
        FileUtils::removeFileQuietly(outputPath);
        throw;
    }

    return stats;
}

}  // namespace zipcore
