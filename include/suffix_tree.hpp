#pragma once

#include <string>
#include <vector>
#include <unordered_map>

class SuffixTree {
    struct Node {
        int start;
        int end;
        int suffixLink = 0;

        std::unordered_map<char, int> children;
    };
    int leafEnd_;
    std::string text_;
    std::vector<Node> nodes_;

    static constexpr int ROOT = 0;

    int activeNode_ = ROOT;
    int activeEdge_ = -1;
    int activeLength_ = 0;
    int remainingSuffixCount_ = 0;
public:
    explicit SuffixTree(const std::string& text);
    int createNode(int start, int end);
    int getEdgeEnd(int index) const;
    int getEdgeLength(int index) const;
    int getChild(int index, const char symb) const;
    void setChild(int parent_ind, const char symb, int child_ind);
    bool walkDown(int child_ind);
    int createLeaf(int parent_ind, int start_pos);
    int splitEdge(int child_ind, int pos);
    void setSuffixLink(int node_ind, int link_ind);
    void moveToNextSuffix(int pos);

    void extend(int pos);

    void build();

    int getLeafMask(int depth, int separatorPos) const;

    int dfs(int node, int depth, int separatorPos, int& bestDepth, std::vector<int>& bestNodes) const;

    std::vector<std::string> longestCommonSubstrings(int separatorPos) const;
};
