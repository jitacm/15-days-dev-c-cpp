
#include "BitReader.hpp"

#include <limits>
#include <stdexcept>

namespace zipcore {

BitReader::BitReader(std::istream& in, uint64_t payloadBytes, uint8_t paddingBits)
    : in_(in),
      payloadBytes_(payloadBytes),
      bytesLoaded_(0),
      totalValidBits_(0),
      bitsRead_(0),
      paddingBits_(paddingBits),
      buffer_(0),
      bitPos_(8) {

    if (paddingBits_ > 7) {
        throw std::invalid_argument("Invalid padding-bit count.");
    }

    if (payloadBytes_ == 0 && paddingBits_ != 0) {
        throw std::invalid_argument("Empty payload cannot contain padding bits.");
    }

    if (payloadBytes_ > std::numeric_limits<uint64_t>::max() / 8ULL) {
        throw std::overflow_error("Payload bit count exceeds supported range.");
    }

    totalValidBits_ = payloadBytes_ * 8ULL - paddingBits_;
}

bool BitReader::hasMoreBits() const {
    return bitsRead_ < totalValidBits_;
}

uint64_t BitReader::remainingBits() const {
    return (bitsRead_ < totalValidBits_)
               ? (totalValidBits_ - bitsRead_)
               : 0;
}

bool BitReader::readBit(bool& bit) {
    if (!hasMoreBits()) {
        return false;
    }

    if (bitPos_ == 8) {
        char ch = 0;

        if (!in_.read(&ch, 1)) {
            throw std::runtime_error("Unexpected end of compressed payload.");
        }

        buffer_ = static_cast<uint8_t>(ch);
        ++bytesLoaded_;
        bitPos_ = 0;

        // Validate unused bits in the final payload byte.
        if (bytesLoaded_ == payloadBytes_ && paddingBits_ > 0) {
            const uint8_t paddingMask =
                static_cast<uint8_t>((1U << paddingBits_) - 1U);

            if ((buffer_ & paddingMask) != 0) {
                throw std::runtime_error(
                    "Invalid archive: non-zero padding bits detected.");
            }
        }
    }

    bit = ((buffer_ >> (7U - bitPos_)) & 1U) != 0;

    ++bitPos_;
    ++bitsRead_;

    return true;
}

}  // namespace zipcore
