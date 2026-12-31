#ifndef ZIPCORE_HUFFMAN_TREE_HPP
#define ZIPCORE_HUFFMAN_TREE_HPP

#include "HuffmanNode.hpp"

#include <array>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace zipcore {

class HuffmanTree {
public:
    HuffmanTree() = default;

    void build(const std::array<uint64_t, 256>& frequencies);
    void clear();

    bool empty() const { return root_ == nullptr; }
    bool isSingleSymbol() const;
    const HuffmanNode* root() const { return root_.get(); }
    const std::array<std::string, 256>& codeTable() const { return codes_; }
    std::vector<uint8_t> activeSymbols() const;

    bool validatePrefixFree() const;

private:
    std::unique_ptr<HuffmanNode> root_;
    std::array<std::string, 256> codes_{};

    void generateCodes(const HuffmanNode* node, const std::string& prefix);
};

}  // namespace zipcore

#endif  // ZIPCORE_HUFFMAN_TREE_HPP
