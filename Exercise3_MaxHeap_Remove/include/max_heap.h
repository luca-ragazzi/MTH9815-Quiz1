// max_heap.h: a max-heap built from linked nodes, each with a left and a right child.
// Exercise 3: the Exercise 2 heap extended with RemoveMax() and Remove(value).
//
// Shape: the tree is always complete. Nodes are numbered in level order from 1 (the
// children of k are 2k and 2k+1, as in the textbook array heap). The binary digits of a
// position after its leading 1 spell the path from the root (0 = left, 1 = right), so
// the next free slot (size + 1) and the last node (size) are reached in O(log n).
// Order: every node's value is >= its children's values, so the maximum is at the root.

#ifndef DSA_MAX_HEAP_H
#define DSA_MAX_HEAP_H

#include <cstddef>
#include <memory>
#include <ostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace dsa {

// T must be movable and provide operator< (a strict weak ordering).
template <typename T>
class MaxHeap {
public:
    MaxHeap() = default;
    MaxHeap(const MaxHeap& other);                // deep copy
    MaxHeap(MaxHeap&& other) noexcept;            // source is left empty
    MaxHeap& operator=(const MaxHeap& other);
    MaxHeap& operator=(MaxHeap&& other) noexcept;
    ~MaxHeap() = default;  // unique_ptr recursion depth = tree height = O(log n)

    // Inserts `value`. O(log n). Strong guarantee if allocation fails.
    void Add(T value);

    // Removes and returns the largest element. O(log n).
    // Throws std::out_of_range if the heap is empty.
    T RemoveMax();

    // Removes one element equal to `value`; returns false (heap unchanged) if absent.
    // O(n) search (subtrees whose root < value are skipped) + O(log n) repair.
    bool Remove(const T& value);

    // True if an element equal to `value` is present. O(n).
    [[nodiscard]] bool Contains(const T& value) const;

    // Largest element. O(1). Throws std::out_of_range if the heap is empty.
    [[nodiscard]] const T& Max() const;

    [[nodiscard]] std::size_t Size() const noexcept { return size_; }
    [[nodiscard]] bool IsEmpty() const noexcept { return size_ == 0; }

    // Elements in level order (root first). O(n).
    [[nodiscard]] std::vector<T> ToVector() const;

    // Checks completeness, heap order, parent links and size. O(n). For tests/debugging.
    [[nodiscard]] bool IsValid() const;

    // Draws the tree sideways: root on the left, right subtree above, left below.
    void PrintTree(std::ostream& out) const;

private:
    struct Node {
        Node(T node_value, Node* parent_node)
            : value(std::move(node_value)), parent(parent_node) {}
        T value;
        Node* parent;  // non-owning
        std::unique_ptr<Node> left;
        std::unique_ptr<Node> right;
    };

    Node* NodeAt(std::size_t position) const;
    Node* Find(const T& value) const;
    void SiftUp(Node* node);
    void SiftDown(Node* node);
    void RestoreOrder(Node* node);
    void RemoveNode(Node* target);
    void DetachLastNode(Node* last);
    static std::unique_ptr<Node> CloneSubtree(const Node* source, Node* parent);
    static void PrintSubtree(std::ostream& out, const Node* node, std::size_t depth);

    std::unique_ptr<Node> root_;
    std::size_t size_ = 0;
};

template <typename T>
MaxHeap<T>::MaxHeap(const MaxHeap& other)
    : root_(CloneSubtree(other.root_.get(), nullptr)), size_(other.size_) {}

template <typename T>
MaxHeap<T>::MaxHeap(MaxHeap&& other) noexcept
    : root_(std::move(other.root_)), size_(std::exchange(other.size_, 0)) {}

template <typename T>
MaxHeap<T>& MaxHeap<T>::operator=(const MaxHeap& other) {
    if (this != &other) {
        MaxHeap copy(other);  // may throw; *this is untouched until the copy succeeds
        *this = std::move(copy);
    }
    return *this;
}

template <typename T>
MaxHeap<T>& MaxHeap<T>::operator=(MaxHeap&& other) noexcept {
    if (this != &other) {
        root_ = std::move(other.root_);
        size_ = std::exchange(other.size_, 0);
    }
    return *this;
}

template <typename T>
void MaxHeap<T>::Add(T value) {
    if (!root_) {
        root_ = std::make_unique<Node>(std::move(value), nullptr);
        size_ = 1;
        return;
    }
    const std::size_t position = size_ + 1;
    Node* parent = NodeAt(position / 2);
    std::unique_ptr<Node>& slot = (position % 2 == 0) ? parent->left : parent->right;
    slot = std::make_unique<Node>(std::move(value), parent);
    ++size_;
    SiftUp(slot.get());
}

template <typename T>
T MaxHeap<T>::RemoveMax() {
    if (!root_) {
        throw std::out_of_range("MaxHeap::RemoveMax called on an empty heap");
    }
    T top = std::move(root_->value);
    RemoveNode(root_.get());
    return top;
}

template <typename T>
bool MaxHeap<T>::Remove(const T& value) {
    Node* target = Find(value);
    if (target == nullptr) {
        return false;
    }
    RemoveNode(target);
    return true;
}

template <typename T>
bool MaxHeap<T>::Contains(const T& value) const {
    return Find(value) != nullptr;
}

template <typename T>
const T& MaxHeap<T>::Max() const {
    if (!root_) {
        throw std::out_of_range("MaxHeap::Max called on an empty heap");
    }
    return root_->value;
}

template <typename T>
std::vector<T> MaxHeap<T>::ToVector() const {
    std::vector<T> result;
    result.reserve(size_);
    std::queue<const Node*> pending;
    if (root_) {
        pending.push(root_.get());
    }
    while (!pending.empty()) {
        const Node* node = pending.front();
        pending.pop();
        result.push_back(node->value);
        if (node->left) {
            pending.push(node->left.get());
        }
        if (node->right) {
            pending.push(node->right.get());
        }
    }
    return result;
}

template <typename T>
bool MaxHeap<T>::IsValid() const {
    if (!root_) {
        return size_ == 0;
    }
    if (root_->parent != nullptr) {
        return false;
    }
    // A tree is complete iff no node appears after the first missing child in level order.
    std::queue<const Node*> pending;
    pending.push(root_.get());
    std::size_t count = 0;
    bool seen_gap = false;
    while (!pending.empty()) {
        const Node* node = pending.front();
        pending.pop();
        ++count;
        for (const Node* child : {node->left.get(), node->right.get()}) {
            if (child == nullptr) {
                seen_gap = true;
                continue;
            }
            if (seen_gap || child->parent != node || node->value < child->value) {
                return false;
            }
            pending.push(child);
        }
    }
    return count == size_;
}

template <typename T>
void MaxHeap<T>::PrintTree(std::ostream& out) const {
    PrintSubtree(out, root_.get(), 0);
}

template <typename T>
typename MaxHeap<T>::Node* MaxHeap<T>::NodeAt(std::size_t position) const {
    std::size_t mask = 1;
    while (mask <= position / 2) {
        mask <<= 1;  // mask ends at the highest set bit of position
    }
    Node* node = root_.get();
    for (mask >>= 1; mask != 0; mask >>= 1) {
        node = (position & mask) != 0 ? node->right.get() : node->left.get();
    }
    return node;
}

template <typename T>
typename MaxHeap<T>::Node* MaxHeap<T>::Find(const T& value) const {
    std::vector<Node*> stack;
    if (root_) {
        stack.push_back(root_.get());
    }
    while (!stack.empty()) {
        Node* node = stack.back();
        stack.pop_back();
        if (node->value < value) {
            continue;  // everything below is <= node->value < value
        }
        if (!(value < node->value)) {
            return node;  // neither is smaller: equal
        }
        if (node->right) {
            stack.push_back(node->right.get());
        }
        if (node->left) {
            stack.push_back(node->left.get());
        }
    }
    return nullptr;
}

template <typename T>
void MaxHeap<T>::SiftUp(Node* node) {
    using std::swap;
    while (node->parent != nullptr && node->parent->value < node->value) {
        swap(node->parent->value, node->value);
        node = node->parent;
    }
}

template <typename T>
void MaxHeap<T>::SiftDown(Node* node) {
    using std::swap;
    while (node->left) {  // complete tree: no left child means no children
        Node* larger = node->left.get();
        if (node->right && larger->value < node->right->value) {
            larger = node->right.get();
        }
        if (!(node->value < larger->value)) {
            return;
        }
        swap(node->value, larger->value);
        node = larger;
    }
}

template <typename T>
void MaxHeap<T>::RestoreOrder(Node* node) {
    if (node->parent != nullptr && node->parent->value < node->value) {
        SiftUp(node);
    } else {
        SiftDown(node);
    }
}

template <typename T>
void MaxHeap<T>::RemoveNode(Node* target) {
    // Only the last node can be deleted without breaking completeness: move its value
    // into the target, delete it, then repair the order at the target.
    Node* last = NodeAt(size_);
    if (target == last) {
        DetachLastNode(last);
        return;
    }
    target->value = std::move(last->value);
    DetachLastNode(last);
    RestoreOrder(target);
}

template <typename T>
void MaxHeap<T>::DetachLastNode(Node* last) {
    if (last->parent == nullptr) {
        root_.reset();
    } else if (last->parent->right.get() == last) {
        last->parent->right.reset();
    } else {
        last->parent->left.reset();
    }
    --size_;
}

template <typename T>
std::unique_ptr<typename MaxHeap<T>::Node> MaxHeap<T>::CloneSubtree(const Node* source,
                                                                     Node* parent) {
    if (source == nullptr) {
        return nullptr;
    }
    auto copy = std::make_unique<Node>(source->value, parent);
    copy->left = CloneSubtree(source->left.get(), copy.get());
    copy->right = CloneSubtree(source->right.get(), copy.get());
    return copy;
}

template <typename T>
void MaxHeap<T>::PrintSubtree(std::ostream& out, const Node* node, std::size_t depth) {
    if (node == nullptr) {
        return;
    }
    PrintSubtree(out, node->right.get(), depth + 1);
    out << std::string(depth * 4, ' ') << node->value << '\n';
    PrintSubtree(out, node->left.get(), depth + 1);
}

}  // namespace dsa

#endif  // DSA_MAX_HEAP_H
