#include "HuffmanTree.hpp"

#include <algorithm>
#include <queue>
#include <utility>
#include <vector>

namespace zipcore {

namespace {

struct NodeComparator {
    bool operator()(const std::unique_ptr<HuffmanNode>& lhs,
                    const std::unique_ptr<HuffmanNode>& rhs) const {
        if (lhs->frequency != rhs->frequency) {
            return lhs->frequency > rhs->frequency;
        }
        if (lhs->minSymbol != rhs->minSymbol) {
            return lhs->minSymbol > rhs->minSymbol;
        }
        return lhs->order > rhs->order;
    }
};

}  // namespace

void HuffmanTree::clear() {
    root_.reset();
    codes_.fill("");
}

void HuffmanTree::build(const std::array<uint64_t, 256>& frequencies) {
    clear();

    std::priority_queue<std::unique_ptr<HuffmanNode>,
                        std::vector<std::unique_ptr<HuffmanNode>>,
                        NodeComparator>
        pq;

    uint32_t nextOrder = 0;
    for (std::size_t i = 0; i < 256; ++i) {
        if (frequencies[i] > 0) {
            pq.push(std::make_unique<HuffmanNode>(
                static_cast<uint8_t>(i), frequencies[i], nextOrder++));
        }
    }

    if (pq.empty()) {
        return;
    }

    while (pq.size() > 1) {
        auto left = std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
        pq.pop();
        auto right = std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
        pq.pop();

        uint64_t combinedFreq = left->frequency + right->frequency;
        uint8_t minSym = std::min(left->minSymbol, right->minSymbol);
        auto parent = std::make_unique<HuffmanNode>(
            combinedFreq, minSym, nextOrder++, std::move(left), std::move(right));
        pq.push(std::move(parent));
    }

    root_ = std::move(const_cast<std::unique_ptr<HuffmanNode>&>(pq.top()));
    pq.pop();

    if (root_->isLeaf) {
        codes_[root_->symbol] = "0";
    } else {
        generateCodes(root_.get(), "");
    }
}

void HuffmanTree::generateCodes(const HuffmanNode* node, const std::string& prefix) {
    if (node == nullptr) {
        return;
    }
    if (node->isLeaf) {
        codes_[node->symbol] = prefix.empty() ? "0" : prefix;
        return;
    }
    if (node->left != nullptr) {
        generateCodes(node->left.get(), prefix + '0');
    }
    if (node->right != nullptr) {
        generateCodes(node->right.get(), prefix + '1');
    }
}

bool HuffmanTree::isSingleSymbol() const {
    return root_ != nullptr && root_->isLeaf;
}

std::vector<uint8_t> HuffmanTree::activeSymbols() const {
    std::vector<uint8_t> symbols;
    for (std::size_t i = 0; i < 256; ++i) {
        if (!codes_[i].empty()) {
            symbols.push_back(static_cast<uint8_t>(i));
        }
    }
    return symbols;
}

bool HuffmanTree::validatePrefixFree() const {
    std::vector<std::string> active;
    for (const auto& code : codes_) {
        if (!code.empty()) {
            active.push_back(code);
        }
    }
    for (std::size_t i = 0; i < active.size(); ++i) {
        for (std::size_t j = 0; j < active.size(); ++j) {
            if (i == j) {
                continue;
            }
            const std::string& a = active[i];
            const std::string& b = active[j];
            if (a.size() <= b.size() && b.compare(0, a.size(), a) == 0) {
                return false;
            }
        }
    }
    return true;
}

}  // namespace zipcore
