#include <algorithm>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <utility>

struct Node {
    int value = 0;
    int height = 1;
    std::unique_ptr<Node> left = nullptr;
    std::unique_ptr<Node> right = nullptr;
};

struct AVL {
    std::unique_ptr<Node> root = nullptr;

    static int Height(const std::unique_ptr<Node>& node) { return node ? node->height : 0; }

    static int BalanceFactor(const std::unique_ptr<Node>& node) {
        return Height(node->right) - Height(node->left);
    }

    static void FixHeight(Node* node) {
        node->height = std::max(Height(node->left), Height(node->right)) + 1;
    }

    static void RotateRight(std::unique_ptr<Node>& node) {
        auto left = std::move(node->left);
        node->left = std::move(left->right);
        FixHeight(node.get());
        left->right = std::move(node);
        FixHeight(left.get());
        node = std::move(left);
    }

    static void RotateLeft(std::unique_ptr<Node>& node) {
        auto right = std::move(node->right);
        node->right = std::move(right->left);
        FixHeight(node.get());
        right->left = std::move(node);
        FixHeight(right.get());
        node = std::move(right);
    }

    static void Balance(std::unique_ptr<Node>& node) {
        FixHeight(node.get());
        if (BalanceFactor(node) == 2) {
            if (BalanceFactor(node->right) < 0) {
                RotateRight(node->right);
            }
            RotateLeft(node);
        } else if (BalanceFactor(node) == -2) {
            if (BalanceFactor(node->left) > 0) {
                RotateLeft(node->left);
            }
            RotateRight(node);
        }
    }

    static std::unique_ptr<Node> ExtractMin(std::unique_ptr<Node>& node) {
        if (!node->left) {
            auto minNode = std::move(node);
            node = std::move(minNode->right);
            return minNode;
        }

        auto minNode = ExtractMin(node->left);
        Balance(node);
        return minNode;
    }

    void Insert(std::unique_ptr<Node>& node, int x) {
        if (!node) {
            node = std::make_unique<Node>(x);
            return;
        }

        if (x < node->value) {
            Insert(node->left, x);
        } else if (x > node->value) {
            Insert(node->right, x);
        } else {
            return;
        }

        Balance(node);
    }

    void Erase(std::unique_ptr<Node>& node, int x) {
        if (!node) {
            return;
        }

        if (x < node->value) {
            Erase(node->left, x);
        } else if (x > node->value) {
            Erase(node->right, x);
        } else {
            if (!node->right) {
                node = std::move(node->left);
                return;
            }

            auto minNode = ExtractMin(node->right);
            minNode->left = std::move(node->left);
            minNode->right = std::move(node->right);
            node = std::move(minNode);
        }

        Balance(node);
    }

    bool Exists(int x) const {
        const Node* cur = root.get();
        while (cur) {
            if (x == cur->value) {
                return true;
            }

            cur = (x < cur->value) ? cur->left.get() : cur->right.get();
        }

        return false;
    }

    std::optional<int> Next(int x) const {
        const Node* cur = root.get();
        std::optional<int> ans;
        while (cur) {
            if (cur->value > x) {
                ans = cur->value;
                cur = cur->left.get();
            } else {
                cur = cur->right.get();
            }
        }

        return ans;
    }

    std::optional<int> Prev(int x) const {
        const Node* cur = root.get();
        std::optional<int> ans;
        while (cur) {
            if (cur->value < x) {
                ans = cur->value;
                cur = cur->right.get();
            } else {
                cur = cur->left.get();
            }
        }

        return ans;
    }
};

int Task4() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    AVL tree;
    std::string cmd;
    int x = 0;

    while (std::cin >> cmd >> x) {
        if (cmd == "insert") {
            tree.Insert(tree.root, x);
        } else if (cmd == "delete") {
            tree.Erase(tree.root, x);
        } else if (cmd == "exists") {
            std::cout << (tree.Exists(x) ? "true" : "false") << '\n';
        } else if (cmd == "next") {
            if (auto res = tree.Next(x)) {
                std::cout << *res << '\n';
            } else {
                std::cout << "none\n";
            }
        } else if (cmd == "prev") {
            if (auto res = tree.Prev(x)) {
                std::cout << *res << '\n';
            } else {
                std::cout << "none\n";
            }
        }
    }

    return 0;
}
