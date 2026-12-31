#include "FileUtils.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <vector>

namespace zipcore {

namespace {

std::string normalizePath(const std::string& p) {
    std::string out = p;
    std::replace(out.begin(), out.end(), '\\', '/');
#ifdef _WIN32
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
#endif
    return out;
}

}  // namespace

bool FileUtils::fileExists(const std::string& path) {
    if (path.empty()) {
        return false;
    }
    std::ifstream in(path, std::ios::binary);
    return in.good();
}

bool FileUtils::isReadableFile(const std::string& path) {
    if (path.empty()) {
        return false;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        return false;
    }
    in.peek();
    return !in.bad();
}

bool FileUtils::getFileSize(const std::string& path, uint64_t& sizeOut) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        return false;
    }
    std::ifstream::pos_type pos = in.tellg();
    if (pos < 0) {
        return false;
    }
    sizeOut = static_cast<uint64_t>(pos);
    return true;
}

bool FileUtils::pathsReferToSameTarget(const std::string& a, const std::string& b) {
    return !a.empty() && normalizePath(a) == normalizePath(b);
}

FrequencyReport FileUtils::analyzeFrequencies(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) {
        throw std::runtime_error("Unable to open file for frequency analysis: " + path);
    }

    FrequencyReport report;
    std::vector<char> chunk(65536);

    while (in.read(chunk.data(), static_cast<std::streamsize>(chunk.size())) || in.gcount() > 0) {
        std::streamsize count = in.gcount();
        for (std::streamsize i = 0; i < count; ++i) {
            uint8_t byte = static_cast<uint8_t>(chunk[static_cast<std::size_t>(i)]);
            ++report.frequencies[byte];
            ++report.totalBytes;
        }
    }

    if (in.bad()) {
        throw std::runtime_error("I/O error while reading file: " + path);
    }

    for (uint64_t freq : report.frequencies) {
        if (freq > 0) {
            ++report.uniqueSymbols;
        }
    }

    return report;
}

VerificationResult FileUtils::compareFilesByteByByte(const std::string& pathA,
                                                     const std::string& pathB) {
    std::ifstream fa(pathA, std::ios::binary);
    if (!fa.is_open()) {
        throw std::runtime_error("Unable to open original file: " + pathA);
    }
    std::ifstream fb(pathB, std::ios::binary);
    if (!fb.is_open()) {
        throw std::runtime_error("Unable to open restored file: " + pathB);
    }

    VerificationResult res;
    if (!getFileSize(pathA, res.firstFileSize) || !getFileSize(pathB, res.secondFileSize)) {
        throw std::runtime_error("Unable to determine file sizes for comparison.");
    }

    std::vector<char> bufA(65536);
    std::vector<char> bufB(65536);
    uint64_t offset = 0;

    while (true) {
        fa.read(bufA.data(), static_cast<std::streamsize>(bufA.size()));
        fb.read(bufB.data(), static_cast<std::streamsize>(bufB.size()));
        std::streamsize readA = fa.gcount();
        std::streamsize readB = fb.gcount();

        if (fa.bad() || fb.bad()) {
            throw std::runtime_error("I/O error during byte-by-byte verification.");
        }

        std::streamsize common = std::min(readA, readB);
        for (std::streamsize i = 0; i < common; ++i) {
            if (bufA[static_cast<std::size_t>(i)] != bufB[static_cast<std::size_t>(i)]) {
                res.identical = false;
                res.mismatchOffset = offset + static_cast<uint64_t>(i);
                res.message = "Byte mismatch detected at offset " +
                              std::to_string(res.mismatchOffset) + ".";
                return res;
            }
        }

        offset += static_cast<uint64_t>(common);

        if (readA != readB) {
            res.identical = false;
            res.mismatchOffset = offset;
            res.message = "File sizes differ (" + std::to_string(res.firstFileSize) +
                          " bytes vs " + std::to_string(res.secondFileSize) + " bytes).";
            return res;
        }

        if (readA == 0 && readB == 0) {
            break;
        }
    }

    res.identical = true;
    res.message = "Files are 100% byte-for-byte identical (" +
                  std::to_string(res.firstFileSize) + " bytes).";
    return res;
}

std::string FileUtils::formatByteLabel(uint8_t byte) {
    std::ostringstream oss;
    oss << "0x" << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
        << static_cast<unsigned int>(byte) << " ";
    if (byte == '\n') {
        oss << "('\\n')";
    } else if (byte == '\r') {
        oss << "('\\r')";
    } else if (byte == '\t') {
        oss << "('\\t')";
    } else if (byte == ' ') {
        oss << "(SPACE)";
    } else if (byte >= 32 && byte <= 126) {
        oss << "('" << static_cast<char>(byte) << "')";
    } else {
        oss << "(CTRL/BIN)";
    }
    return oss.str();
}

void FileUtils::removeFileQuietly(const std::string& path) {
    if (!path.empty()) {
        std::remove(path.c_str());
    }
}

}  // namespace zipcore
