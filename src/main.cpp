#include <iostream>
#include <string>
#include "../include/suffix_tree.hpp"

int main() {
    std::string s1, s2;
    std::cin >> s1 >> s2;
    int separatorPos = s1.size();
    std::string text = s1 + '\0' + s2 + '\1';

    SuffixTree tree(text);
    tree.build();

    auto result = tree.longestCommonSubstrings(separatorPos);

    if (result.empty()) {
        std::cout << 0 << '\n';
    } else {
        std::cout << result[0].size() << '\n';

        for (const auto& str : result) {
            std::cout << str << '\n';
        }
    }

    return 0;
}
