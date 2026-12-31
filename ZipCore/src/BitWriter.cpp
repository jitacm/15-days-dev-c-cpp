#include "BitWriter.hpp"

#include <stdexcept>

namespace zipcore {

BitWriter::BitWriter(std::ostream& out)
    : out_(out), buffer_(0), bitCount_(0), bytesWritten_(0) {}

void BitWriter::writeBit(bool bit) {
    buffer_ = static_cast<uint8_t>((buffer_ << 1) | (bit ? 1U : 0U));
    ++bitCount_;

    if (bitCount_ == 8) {
        char byte = static_cast<char>(buffer_);
        out_.write(&byte, 1);
        if (!out_) {
            throw std::runtime_error("Failed while writing compressed byte stream.");
        }
        ++bytesWritten_;
        buffer_ = 0;
        bitCount_ = 0;
    }
}

void BitWriter::writeBits(const std::string& bitString) {
    for (char ch : bitString) {
        writeBit(ch == '1');
    }
}

uint8_t BitWriter::flush() {
    if (bitCount_ == 0) {
        return 0;
    }

    uint8_t paddingBits = static_cast<uint8_t>(8U - bitCount_);
    buffer_ = static_cast<uint8_t>(buffer_ << paddingBits);
    char byte = static_cast<char>(buffer_);
    out_.write(&byte, 1);
    if (!out_) {
        throw std::runtime_error("Failed while flushing final compressed byte.");
    }
    ++bytesWritten_;
    buffer_ = 0;
    bitCount_ = 0;
    return paddingBits;
}

}  // namespace zipcore
