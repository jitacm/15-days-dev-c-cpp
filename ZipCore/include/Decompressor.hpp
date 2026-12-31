#ifndef ZIPCORE_DECOMPRESSOR_HPP
#define ZIPCORE_DECOMPRESSOR_HPP

#include <cstdint>
#include <string>

namespace zipcore {

struct DecompressionStats {
    uint64_t archiveSize = 0;
    uint64_t restoredSize = 0;
    uint64_t headerSize = 0;
    std::size_t uniqueSymbols = 0;
    double durationMs = 0.0;
    std::string inputPath;
    std::string outputPath;
};

class Decompressor {
public:
    DecompressionStats decompressFile(const std::string& archivePath,
                                      const std::string& outputPath);
};

}  // namespace zipcore

#endif  // ZIPCORE_DECOMPRESSOR_HPP
