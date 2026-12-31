#ifndef ZIPCORE_HUFFMAN_NODE_HPP
#define ZIPCORE_HUFFMAN_NODE_HPP

#include <cstdint>
#include <memory>

namespace zipcore {

struct HuffmanNode {
    uint8_t symbol;
    uint64_t frequency;
    uint8_t minSymbol;
    uint32_t order;
    bool isLeaf;
    std::unique_ptr<HuffmanNode> left;
    std::unique_ptr<HuffmanNode> right;

    HuffmanNode(uint8_t sym, uint64_t freq, uint32_t creationOrder)
        : symbol(sym),
          frequency(freq),
          minSymbol(sym),
          order(creationOrder),
          isLeaf(true),
          left(nullptr),
          right(nullptr) {}

    HuffmanNode(uint64_t freq,
                uint8_t minSym,
                uint32_t creationOrder,
                std::unique_ptr<HuffmanNode> l,
                std::unique_ptr<HuffmanNode> r)
        : symbol(0),
          frequency(freq),
          minSymbol(minSym),
          order(creationOrder),
          isLeaf(false),
          left(std::move(l)),
          right(std::move(r)) {}
};

}  // namespace zipcore

#endif  // ZIPCORE_HUFFMAN_NODE_HPP
