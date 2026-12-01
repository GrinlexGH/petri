#include <iostream>
#include <memory>
#include <utility>

struct Node {
    int value = 0;
    Node* prev = nullptr;
    std::unique_ptr<Node> next = nullptr;
};

class Deque {
public:
    ~Deque() {
        while (m_head) {
            auto nextNode = std::move(m_head->next);
            m_head = std::move(nextNode);
        }
    }

    bool Empty() const { return m_head == nullptr; }
    int Front() const { return m_head->value; }
    int Back() const { return m_tail->value; }

    void PushFront(int x) {
        auto newNode = std::make_unique<Node>(x, nullptr, std::move(m_head));
        if (newNode->next) {
            newNode->next->prev = newNode.get();
        } else {
            m_tail = newNode.get();
        }
        m_head = std::move(newNode);
    }

    void PushBack(int x) {
        auto newNode = std::make_unique<Node>(x, m_tail, nullptr);
        Node* newTail = newNode.get();

        if (m_tail) {
            m_tail->next = std::move(newNode);
        } else {
            m_head = std::move(newNode);
        }

        m_tail = newTail;
    }

    void PopFront() {
        auto nextNode = std::move(m_head->next);
        m_head = std::move(nextNode);
        if (m_head) {
            m_head->prev = nullptr;
        } else {
            m_tail = nullptr;
        }
    }

    void PopBack() {
        m_tail = m_tail->prev;
        if (m_tail) {
            m_tail->next = nullptr;
        } else {
            m_head = nullptr;
        }
    }

    void MoveFrontToBack(int newValue) {
        if (m_head.get() == m_tail) {
            m_head->value = newValue;
            return;
        }

        auto node = std::move(m_head);
        m_head = std::move(node->next);
        m_head->prev = nullptr;

        node->value = newValue;
        node->prev = m_tail;
        m_tail->next = std::move(node);
        m_tail = m_tail->next.get();
    }

    void MoveBackToFront(int newValue) {
        if (m_head.get() == m_tail) {
            m_head->value = newValue;
            return;
        }

        Node* prevTail = m_tail->prev;
        auto node = std::move(prevTail->next);
        m_tail = prevTail;

        node->value = newValue;
        node->prev = nullptr;
        node->next = std::move(m_head);
        node->next->prev = node.get();
        m_head = std::move(node);
    }

private:
    std::unique_ptr<Node> m_head = nullptr;
    Node* m_tail = nullptr;
};

int IAbs(int a) { return (a < 0) ? -a : a; }

int EuMod(int a, int b) {
    int r;
    r = a % b;
    if (r < 0) r += IAbs(b);
    return r;
}

int Task3() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n = 0;
    int k = 0;
    std::cin >> n >> k;

    Deque deque;
    for (int i = 0; i < n; ++i) {
        int value = 0;
        std::cin >> value;
        deque.PushBack(value);
    }

    constexpr int kMod = 1u << 30u;
    for (int i = 0; i < k; ++i) {
        int x = deque.Front();
        int y = deque.Back();
        if (x < y) {
            deque.MoveFrontToBack((x + y) % kMod);
        } else {
            deque.MoveBackToFront(EuMod(y - x, kMod));
        }
    }

    while (!deque.Empty()) {
        std::cout << deque.Front() << ' ';
        deque.PopFront();
    }
    std::cout << '\n';

    return 0;
}
