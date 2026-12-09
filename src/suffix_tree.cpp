#include "../include/suffix_tree.hpp"

SuffixTree::SuffixTree(const std::string& text): text(text) {}

int SuffixTree::createNode(int start, int end) {
    nodes_.push_back(Node{start, end, ROOT, {}});
    return static_cast<int>(nodes_.size()) - 1;
}
