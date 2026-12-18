#pragma once

namespace details {
template <std::movable T> struct Node {
    Node<T> *next = nullptr; // TODO: use shared_ptr
    T data;

    Node() = default;
    Node(const T &data) : data(data) {}
    Node(T &&data) : data(std::move(data)) {}
};
} // namespace details

// MPMC
template <typename T> class AtomicQueue {
    using Node = details::Node<T>;
    using enum std::memory_order;

public:
    void push(const T &value) { impl_push(new Node{value}); }

    void push(T &&value) { impl_push(new Node{std::move(value)}); }

    T pop() {
        // What do I want to do:
        // m_tail->next should become new tail.
        // m_tail = m_tail->next
        auto *tail = m_tail.load(relaxed);
        while (!m_tail.compare_exchange_strong(tail, tail->next, acq_rel))
            ;
        auto data = std::move(tail->data);
        delete tail;
        return data;

        // auto *node = m_head.load(mo::acquire);
        // if (node == nullptr) {
        //     throw std::runtime_error{"AtomicQueue is empty!"};
        // }
        // auto *new_head = node->next.load(mo::acquire);
        // bool acquired = false;
        // while (!acquired) {
        //     acquired = m_head.compare_exchange_weak(node, new_head, mo::acq_rel);
        //     if (acquired) {
        //         break;
        //     }
        //     new_head = node->next.load(mo::acquire);
        // }
        // if (!new_head) {
        //     m_tail.store(nullptr, mo::release);
        // }
        // auto ret = std::move(node->data);
        // delete node;
        // return ret;
    }

    ~AtomicQueue<T>() noexcept {
        // while (m_head.load(mo::acquire)) {
        //     try {
        //         pop();
        //     } catch (...) {
        //         break;
        //     }
        // }
    }

private:
    void impl_push(Node *new_node) {
        if (!new_node) {
            throw std::runtime_error("AtomicQueue: push nullptr!");
        }
        auto *head = m_head.load(relaxed);
        if (!head) {
            throw std::runtime_error("AtomicQueue: head is nullptr in push!");
        }
        while (!m_head.compare_exchange_strong(head, new_node, acq_rel)) {
            head = m_head.load(relaxed);
        }
        head->next = new_node;
    }

private:
    std::atomic<Node *> m_head{nullptr}; // writer (head is the last placed element)
    std::atomic<Node *> m_tail{nullptr}; // reader
};
