#ifndef ZIPCORE_FILE_UTILS_HPP
#define ZIPCORE_FILE_UTILS_HPP

#include <array>
#include <cstdint>
#include <string>

namespace zipcore {

struct FrequencyReport {
    std::array<uint64_t, 256> frequencies{};
    uint64_t totalBytes = 0;
    std::size_t uniqueSymbols = 0;
};

struct VerificationResult {
    bool identical = false;
    uint64_t firstFileSize = 0;
    uint64_t secondFileSize = 0;
    uint64_t mismatchOffset = 0;
    std::string message;
};

class FileUtils {
public:
    static bool fileExists(const std::string& path);
    static bool isReadableFile(const std::string& path);
    static bool getFileSize(const std::string& path, uint64_t& sizeOut);
    static bool pathsReferToSameTarget(const std::string& a, const std::string& b);
    static FrequencyReport analyzeFrequencies(const std::string& path);
    static VerificationResult compareFilesByteByByte(const std::string& pathA,
                                                     const std::string& pathB);
    static std::string formatByteLabel(uint8_t byte);
    static void removeFileQuietly(const std::string& path);
};

}  // namespace zipcore

#endif  // ZIPCORE_FILE_UTILS_HPP
