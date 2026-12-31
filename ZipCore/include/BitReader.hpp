
#ifndef ZIPCORE_BIT_READER_HPP
#define ZIPCORE_BIT_READER_HPP

#include <cstdint>
#include <istream>

namespace zipcore {

class BitReader {
public:
    explicit BitReader(std::istream& in, uint64_t payloadBytes, uint8_t paddingBits);

    bool readBit(bool& bit);
    bool hasMoreBits() const;
    uint64_t remainingBits() const;

private:
    std::istream& in_;
    uint64_t payloadBytes_;
    uint64_t bytesLoaded_;
    uint64_t totalValidBits_;
    uint64_t bitsRead_;
    uint8_t paddingBits_;
    uint8_t buffer_;
    uint8_t bitPos_;
};

}  // namespace zipcore

#endif  // ZIPCORE_BIT_READER_HPP
