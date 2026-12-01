#pragma once

// namespace details {
// template <typename T> struct Node {
//     std::atomic<Node<T> *> next = nullptr;
//     T data;
//     Node() = default;
//     Node(const T &data) : data(data) {}
//     Node(T &&data) : data(std::move(data)) {}
// };
// } // namespace details
//
// // MPMC
// template <typename T> class AtomicQueue {
//     using Node = details::Node<T>;
//     using mo = std::memory_order;
//
// public:
//     void push(const T &value) { impl_push(new Node{value}); }
//
//     void push(T &&value) { impl_push(new Node{std::move(value)}); }
//
//     T pop() {
//         auto *node = m_head.load(mo::acquire);
//         if (node == nullptr) {
//             throw std::runtime_error{"AtomicQueue is empty!"};
//         }
//         auto *new_head = node->next.load(mo::acquire);
//         bool acquired = false;
//         while (!acquired) {
//             acquired = m_head.compare_exchange_weak(node, new_head, mo::acq_rel);
//             if (acquired) {
//                 break;
//             }
//             new_head = node->next.load(mo::acquire);
//         }
//         if (!new_head) {
//             m_tail.store(nullptr, mo::release);
//         }
//         auto ret = std::move(node->data);
//         delete node;
//         return ret;
//     }
//
//     ~AtomicQueue<T>() noexcept {
//         while (m_head.load(mo::acquire)) {
//             try {
//                 pop();
//             } catch (...) {
//                 break;
//             }
//         }
//
//     private:
//         void impl_push(Node * new_node) {
//             auto *old = m_tail.load(mo::acquire);
//             bool acquired = false;
//             while (!acquired) {
//                 acquired = m_tail.compare_exchange_weak(old, new_node, mo::acq_rel);
//                 if (acquired) {
//                     break;
//                 }
//             }
//             if (old) {
//                 old->next.store(new_node, mo::release);
//             } else {
//                 m_head.compare_exchange_weak(old, new_node, mo::acq_rel);
//             }
//         }
//
//     private:
//         std::atomic<Node *> m_head{nullptr};
//         std::atomic<Node *> m_tail{nullptr};
//     };
