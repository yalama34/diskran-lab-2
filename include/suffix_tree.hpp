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

    std::string text;
    std::vector<Node> nodes;

public:
    explicit SuffixTree(const std::string& text);
};