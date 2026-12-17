#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct Node {
    int value = 0;
    std::unique_ptr<Node> left = nullptr;
    std::unique_ptr<Node> right = nullptr;
};

struct Huinya {
    std::unique_ptr<Node> root = nullptr;

    void Build(const std::vector<int>& preorder, std::size_t left, std::size_t right,
               std::unique_ptr<Node>& node) {
        if (left >= right) {
            return;
        }

        node = std::make_unique<Node>(preorder[left]);

        std::size_t mid = left + 1;
        while (mid < right && preorder[mid] < node->value) {
            ++mid;
        }

        Build(preorder, left + 1, mid, node->left);
        Build(preorder, mid, right, node->right);
    }

    void Draw(const Node* node, std::size_t depth, std::size_t& curCol,
              std::vector<std::string>& lines) const {
        if (!node) {
            return;
        }

        Draw(node->left.get(), depth + 1, curCol, lines);

        if (lines.size() <= depth) {
            lines.resize(depth + 1);
        }

        std::string s = std::to_string(node->value);
        lines[depth].append(curCol - lines[depth].size(), ' ');
        lines[depth].append(s);
        curCol += s.size();

        Draw(node->right.get(), depth + 1, curCol, lines);
    }
};

int Task3() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<int> preorder;
    int x = 0;
    while (std::cin >> x) {
        preorder.push_back(x);
    }

    Huinya bst;
    bst.Build(preorder, 0, preorder.size(), bst.root);

    std::vector<std::string> lines;
    std::size_t curCol = 0;
    bst.Draw(bst.root.get(), 0, curCol, lines);

    for (const std::string& line : lines) {
        std::cout << line << '\n';
    }

    return 0;
}
