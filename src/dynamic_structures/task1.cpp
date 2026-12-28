#include <iostream>
#include <memory>
#include <utility>

struct Node {
    int value = 0;
    std::unique_ptr<Node> next = nullptr;
};

class Queue {
public:
    ~Queue() {
        while (m_head) {
            auto nextNode = std::move(m_head->next);
            m_head = std::move(nextNode);
        }
    }

    void Push(int x) {
        auto newNode = std::make_unique<Node>(x, nullptr);
        Node* newTail = newNode.get();

        if (!m_tail) {
            m_head = std::move(newNode);
        } else {
            m_tail->next = std::move(newNode);
        }

        m_tail = newTail;
    }

    int Pop() {
        int value = m_head->value;
        auto nextNode = std::move(m_head->next);
        m_head = std::move(nextNode);
        if (!m_head) {
            m_tail = nullptr;
        }

        return value;
    }

private:
    std::unique_ptr<Node> m_head = nullptr;
    Node* m_tail = nullptr;
};

int Task1() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    std::cin >> n;

    Queue queue;
    for (int i = 0; i < n; ++i) {
        char op;
        std::cin >> op;
        if (op == '+') {
            int x = 0;
            std::cin >> x;
            queue.Push(x);
        } else {
            std::cout << queue.Pop() << '\n';
        }
    }

    return 0;
}
