#include "BitReader.hpp"

namespace zipcore {

BitReader::BitReader(std::istream& in, uint64_t payloadBytes, uint8_t paddingBits)
    : in_(in),
      totalValidBits_(0),
      bitsRead_(0),
      buffer_(0),
      bitPos_(8) {
    if (payloadBytes > 0 && paddingBits <= 7) {
        uint64_t rawBits = payloadBytes * 8ULL;
        if (rawBits >= paddingBits) {
            totalValidBits_ = rawBits - paddingBits;
        }
    }
}

bool BitReader::hasMoreBits() const {
    return bitsRead_ < totalValidBits_;
}

uint64_t BitReader::remainingBits() const {
    return (bitsRead_ < totalValidBits_) ? (totalValidBits_ - bitsRead_) : 0;
}

bool BitReader::readBit(bool& bit) {
    if (bitsRead_ >= totalValidBits_) {
        return false;
    }

    if (bitPos_ == 8) {
        char ch = 0;
        if (!in_.read(&ch, 1)) {
            return false;
        }
        buffer_ = static_cast<uint8_t>(ch);
        bitPos_ = 0;
    }

    bit = ((buffer_ >> (7U - bitPos_)) & 1U) != 0;
    ++bitPos_;
    ++bitsRead_;
    return true;
}

}  // namespace zipcore
