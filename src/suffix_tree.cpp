#include "../include/suffix_tree.hpp"
#include <algorithm>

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
        return -1;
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


int SuffixTree::getChild(int index, const char symb) const {
    const Node &node = nodes_[index];
    auto it = node.children.find(symb);
    if (it == node.children.end()) {
        return -1;
    }
   return it->second;
}

void SuffixTree::setChild(int parent_ind, const char symb, int child_ind) {
        Node &node = nodes_[parent_ind];
    node.children[symb] = child_ind;
}

bool SuffixTree::walkDown(int child_ind) {
    int length = getEdgeLength(child_ind);

    if (activeLength_ < length) {
        return false;
    }

    activeEdge_ += length;
    activeLength_ -= length;
    activeNode_ = child_ind;

    return true;
}

int SuffixTree::createLeaf(int parent_ind, int start_pos) {
    int child_ind = createNode(start_pos, -1);
    setChild(parent_ind, text_[start_pos], child_ind);

    return child_ind;
}

int SuffixTree::splitEdge(int child_ind, int pos) {
    int start = nodes_[child_ind].start;

    int new_node = createNode(start, start + activeLength_ - 1);

    nodes_[child_ind].start += activeLength_;
    setChild(new_node, text_[nodes_[child_ind].start], child_ind);
    setChild(activeNode_, text_[start], new_node);

    createLeaf(new_node, pos);

    return new_node;
}

void SuffixTree::setSuffixLink(int node_ind, int link_ind) {
    nodes_[node_ind].suffixLink = link_ind;
    return;
}

void SuffixTree::moveToNextSuffix(int pos) {
    remainingSuffixCount_--;
    if (activeNode_ == ROOT && activeLength_ > 0) {
        activeEdge_ = pos - remainingSuffixCount_ + 1;
        activeLength_--;
    } else if (activeNode_ != ROOT) {
        activeNode_ = nodes_[activeNode_].suffixLink;
    }
    return;
}

void SuffixTree::extend(int pos) {
    leafEnd_ = pos;
    remainingSuffixCount_++;

    int lastNewNode = -1;

    while (remainingSuffixCount_ > 0) {
        if (activeLength_ == 0) {
            activeEdge_ = pos;
        }

        int child = getChild(activeNode_, text_[activeEdge_]);

        if (child == -1) {
            createLeaf(activeNode_, pos);
            if (lastNewNode != -1) {
                setSuffixLink(lastNewNode, activeNode_);
            }
            lastNewNode = -1;
        } else {
            if (walkDown(child)) {
                continue;
            } else {
                if (text_[nodes_[child].start + activeLength_] != text_[pos]) {
                    int split = splitEdge(child, pos);
                    if (lastNewNode != -1) {
                        setSuffixLink(lastNewNode, split);
                    }
                    lastNewNode = split;
                } else {
                    activeLength_++;
                    if (lastNewNode != -1) {
                        setSuffixLink(lastNewNode, activeNode_);
                    }
                    lastNewNode = -1;

                    break;
                }
            }
        }
        moveToNextSuffix(pos);
    }
}

void SuffixTree::build() {
    for (std::size_t i = 0; i < text_.size(); i++) {
        extend(i);
    }
}

int SuffixTree::getLeafMask(int depth, int separatorPos) const {
    int suffixStart = text_.size() - depth;

    if ((suffixStart > separatorPos && suffixStart < text_.size() - 1)) {
        return 2;
    } else if (suffixStart < separatorPos) {
        return 1;
    } else {
        return 0;
    }
}

int SuffixTree::dfs(int node, int depth, int separatorPos, int& bestDepth, std::vector<int>& bestNodes) const {
    if (nodes_[node].children.empty()) {
        return getLeafMask(depth, separatorPos);
    }

    int mask = 0;

    for (const auto& [symb, child] : nodes_[node].children) {
        mask |= dfs(child, depth + getEdgeLength(child), separatorPos, bestDepth, bestNodes);
    }

    if (mask == 3 && depth > 0) {
        if (depth > bestDepth) {
            bestDepth = depth;
            bestNodes.clear();
            bestNodes.push_back(node);
        } else if (depth == bestDepth) {
            bestNodes.push_back(node);
        }
    }

    return mask;
}

std::vector<std::string> SuffixTree::longestCommonSubstrings(int separatorPos) const {
    int bestDepth = 0;
    std::vector<int> bestNodes;

    dfs(ROOT, 0, separatorPos, bestDepth, bestNodes);

    std::vector<std::string> result;
    result.reserve(bestNodes.size());

    for (int node : bestNodes) {
        int start = getEdgeEnd(node) - bestDepth + 1;
        result.push_back(text_.substr(start, bestDepth));
    }

    std::sort(result.begin(), result.end());

    return result;
}
