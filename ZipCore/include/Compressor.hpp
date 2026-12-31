#ifndef ZIPCORE_COMPRESSOR_HPP
#define ZIPCORE_COMPRESSOR_HPP

#include <cstdint>
#include <string>

namespace zipcore {

struct CompressionStats {
    uint64_t originalSize = 0;
    uint64_t compressedSize = 0;
    uint64_t headerSize = 0;
    uint64_t payloadSize = 0;
    std::size_t uniqueSymbols = 0;
    uint8_t paddingBits = 0;
    double compressionRatio = 0.0;
    double spaceSavedPercent = 0.0;
    double durationMs = 0.0;
    std::string inputPath;
    std::string outputPath;
};

class Compressor {
public:
    static constexpr uint8_t FORMAT_VERSION = 1;

    CompressionStats compressFile(const std::string& inputPath,
                                  const std::string& outputPath);
};

}  // namespace zipcore

#endif  // ZIPCORE_COMPRESSOR_HPP
