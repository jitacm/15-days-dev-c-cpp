#include "Decompressor.hpp"

#include "BitReader.hpp"
#include "Compressor.hpp"
#include "FileUtils.hpp"
#include "HuffmanTree.hpp"

#include <array>
#include <chrono>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <vector>

namespace zipcore {

namespace {

uint16_t readUint16LE(std::istream& in) {
    uint8_t bytes[2] = {0, 0};
    if (!in.read(reinterpret_cast<char*>(bytes), 2)) {
        throw std::runtime_error("Truncated archive while reading 16-bit header field.");
    }
    return static_cast<uint16_t>(bytes[0]) |
           (static_cast<uint16_t>(bytes[1]) << 8);
}

uint64_t readUint64LE(std::istream& in) {
    uint8_t bytes[8] = {0};
    if (!in.read(reinterpret_cast<char*>(bytes), 8)) {
        throw std::runtime_error("Truncated archive while reading 64-bit header field.");
    }
    uint64_t val = 0;
    for (int i = 0; i < 8; ++i) {
        val |= (static_cast<uint64_t>(bytes[i]) << (8 * i));
    }
    return val;
}

}  // namespace

DecompressionStats Decompressor::decompressFile(const std::string& archivePath,
                                              const std::string& outputPath) {
    if (archivePath.empty() || outputPath.empty()) {
        throw std::invalid_argument("Archive and output paths must not be empty.");
    }
    if (FileUtils::pathsReferToSameTarget(archivePath, outputPath)) {
        throw std::invalid_argument("Output path must differ from archive path.");
    }

    uint64_t archiveSize = 0;
    if (!FileUtils::getFileSize(archivePath, archiveSize)) {
        throw std::runtime_error("Archive file does not exist or is unreadable: " + archivePath);
    }
    if (archiveSize < 16ULL) {
        throw std::runtime_error("Invalid or truncated .zcore archive (header smaller than 16 bytes).");
    }

    std::ifstream in(archivePath, std::ios::binary);
    if (!in.is_open()) {
        throw std::runtime_error("Unable to open archive: " + archivePath);
    }

    auto startTime = std::chrono::steady_clock::now();

    uint8_t magic[4] = {0};
    if (!in.read(reinterpret_cast<char*>(magic), 4) ||
        magic[0] != 'Z' || magic[1] != 'C' || magic[2] != 'O' || magic[3] != 'R') {
        throw std::runtime_error("Invalid archive signature: expected ZCOR header.");
    }

    uint8_t version = 0;
    uint8_t paddingBits = 0;
    if (!in.read(reinterpret_cast<char*>(&version), 1) ||
        !in.read(reinterpret_cast<char*>(&paddingBits), 1)) {
        throw std::runtime_error("Truncated archive version or padding metadata.");
    }
    if (version != Compressor::FORMAT_VERSION) {
        throw std::runtime_error("Unsupported .zcore format version.");
    }
    if (paddingBits > 7) {
        throw std::runtime_error("Corrupted archive header: padding bits out of range (0..7).");
    }

    uint64_t originalSize = readUint64LE(in);
    uint16_t uniqueSymbols = readUint16LE(in);

    if (uniqueSymbols > 256) {
        throw std::runtime_error("Corrupted archive header: symbol count exceeds 256.");
    }

    uint64_t expectedHeaderSize = 16ULL + static_cast<uint64_t>(uniqueSymbols) * 9ULL;
    if (archiveSize < expectedHeaderSize) {
        throw std::runtime_error("Truncated archive: header metadata incomplete.");
    }

    std::array<uint64_t, 256> frequencies{};
    std::array<bool, 256> seen{};
    uint64_t sumFrequencies = 0;

    for (uint16_t i = 0; i < uniqueSymbols; ++i) {
        uint8_t sym = 0;
        if (!in.read(reinterpret_cast<char*>(&sym), 1)) {
            throw std::runtime_error("Truncated frequency table in archive.");
        }
        uint64_t freq = readUint64LE(in);
        if (seen[sym]) {
            throw std::runtime_error("Corrupted frequency table: duplicate symbol entry.");
        }
        if (freq == 0) {
            throw std::runtime_error("Corrupted frequency table: zero frequency entry.");
        }
        if (sumFrequencies > std::numeric_limits<uint64_t>::max() - freq) {
            throw std::runtime_error("Corrupted frequency table: frequency sum overflow.");
        }
        seen[sym] = true;
        frequencies[sym] = freq;
        sumFrequencies += freq;
    }

    if (sumFrequencies != originalSize) {
        throw std::runtime_error("Corrupted archive metadata: frequency sum does not match original size.");
    }

    uint64_t payloadBytes = archiveSize - expectedHeaderSize;
    if (originalSize == 0) {
        if (uniqueSymbols != 0 || paddingBits != 0 || payloadBytes != 0) {
            throw std::runtime_error("Corrupted empty-file archive metadata.");
        }
    } else {
        if (uniqueSymbols == 0 || payloadBytes == 0) {
            throw std::runtime_error("Truncated archive: missing encoded payload data.");
        }
    }

    HuffmanTree tree;
    if (originalSize > 0) {
        tree.build(frequencies);
        if (tree.empty()) {
            throw std::runtime_error("Failed to reconstruct Huffman tree from frequency table.");
        }
    }

    std::ofstream out(outputPath, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) {
        throw std::runtime_error("Unable to create restored output file: " + outputPath);
    }

    DecompressionStats stats;
    stats.archiveSize = archiveSize;
    stats.restoredSize = originalSize;
    stats.headerSize = expectedHeaderSize;
    stats.uniqueSymbols = uniqueSymbols;
    stats.inputPath = archivePath;
    stats.outputPath = outputPath;

    try {
        if (originalSize > 0) {
            BitReader reader(in, payloadBytes, paddingBits);
            std::vector<char> outBuffer;
            outBuffer.reserve(65536);

            if (tree.isSingleSymbol()) {
                const uint8_t onlySymbol = tree.root()->symbol;
                for (uint64_t decoded = 0; decoded < originalSize; ++decoded) {
                    bool bit = false;
                    if (!reader.readBit(bit)) {
                        throw std::runtime_error("Truncated encoded bitstream in single-symbol archive.");
                    }
                    if (bit) {
                        throw std::runtime_error("Corrupted bitstream in single-symbol archive.");
                    }
                    outBuffer.push_back(static_cast<char>(onlySymbol));
                    if (outBuffer.size() == 65536) {
                        out.write(outBuffer.data(), static_cast<std::streamsize>(outBuffer.size()));
                        if (!out) {
                            throw std::runtime_error("Failed writing restored bytes to disk.");
                        }
                        outBuffer.clear();
                    }
                }
            } else {
                const HuffmanNode* root = tree.root();
                for (uint64_t decoded = 0; decoded < originalSize; ++decoded) {
                    const HuffmanNode* current = root;
                    while (!current->isLeaf) {
                        bool bit = false;
                        if (!reader.readBit(bit)) {
                            throw std::runtime_error("Truncated encoded bitstream: unexpected end of data.");
                        }
                        current = bit ? current->right.get() : current->left.get();
                        if (current == nullptr) {
                            throw std::runtime_error("Corrupted Huffman traversal encountered null child.");
                        }
                    }
                    outBuffer.push_back(static_cast<char>(current->symbol));
                    if (outBuffer.size() == 65536) {
                        out.write(outBuffer.data(), static_cast<std::streamsize>(outBuffer.size()));
                        if (!out) {
                            throw std::runtime_error("Failed writing restored bytes to disk.");
                        }
                        outBuffer.clear();
                    }
                }
            }

            if (!outBuffer.empty()) {
                out.write(outBuffer.data(), static_cast<std::streamsize>(outBuffer.size()));
                if (!out) {
                    throw std::runtime_error("Failed writing final restored bytes to disk.");
                }
            }

            if (reader.hasMoreBits()) {
                throw std::runtime_error("Corrupted archive: unexpected trailing bits after decoded payload.");
            }
        }

        out.flush();
        if (!out) {
            throw std::runtime_error("Failed finalizing restored file.");
        }
        out.close();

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
