#include <cstddef>
#include <ios>
#include <iostream>
#include <string>

using namespace std;

struct Node {
    int value = 0;
    Node* left = nullptr;
    Node* right = nullptr;
    int size = 1;
};

struct Huinya {
    Node* root = nullptr;

    bool Add(Node*& node, int k) {
        if (!node) {
            node = new Node(k);
            return true;
        }

        if (k == node->value) {
            return false;
        }

        bool added = (k < node->value) ? Add(node->left, k) : Add(node->right, k);
        if (added) node->size++;
        return added;
    }

    int Get(size_t k) const {
        Node* cur = root;
        while (cur) {
            size_t leftSize = cur->left ? static_cast<size_t>(cur->left->size) : 0;
            if (k <= leftSize) {
                cur = cur->left;
            } else if (k == leftSize + 1) {
                return cur->value;
            } else {
                k -= leftSize + 1;
                cur = cur->right;
            }
        }
        return -1;
    }
};

int Task2() {
    ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Huinya bst;

    string cmd;
    int k = 0;
    while (cin >> cmd >> k) {
        if (cmd == "+") {
            bst.Add(bst.root, k);
        } else {
            cout << bst.Get(k) << '\n';
        }
    }

    return 0;
}
