#ifndef ZIPCORE_BIT_WRITER_HPP
#define ZIPCORE_BIT_WRITER_HPP

#include <cstdint>
#include <ostream>
#include <string>

namespace zipcore {

class BitWriter {
public:
    explicit BitWriter(std::ostream& out);

    void writeBit(bool bit);
    void writeBits(const std::string& bitString);
    uint8_t flush();

    uint64_t bytesWritten() const { return bytesWritten_; }

private:
    std::ostream& out_;
    uint8_t buffer_;
    uint8_t bitCount_;
    uint64_t bytesWritten_;
};

}  // namespace zipcore

#endif  // ZIPCORE_BIT_WRITER_HPP
