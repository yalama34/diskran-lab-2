#include "../include/suffix_tree.hpp"

SuffixTree::SuffixTree(const std::string& text): text_(text) {
    createNode(-1, -1);
}

int SuffixTree::createNode(int start, int end) {
    nodes_.push_back(Node{start, end, ROOT, {}});
    return static_cast<int>(nodes_.size()) - 1;
}

int SuffixTree::getEdgeEnd(int index) const {
    const Node &node = nodes_[index];
    if (node.start == -1 && node.end == -1) {
        return 0;
    } else if (node.end == -1) {
        return leafEnd_;
    }

   return node.end;
}
int SuffixTree::getEdgeLength(int index) const {
    const Node &node = nodes_[index];

    if (node.start == -1 && node.end == -1) {
        return 0;
    }

    return getEdgeEnd(index) - node.start + 1;
}
