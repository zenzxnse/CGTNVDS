// bst.cpp  -  Binary Search Tree, the foundation for every ordered tree.
//
// A BST keeps values in sorted order using one simple invariant at every node:
//   everything in the LEFT subtree is smaller, everything in the RIGHT subtree
//   is larger. That single rule makes search, insert, and delete follow one
//   path down the tree instead of scanning everything.
//
// Complexity (h = height of the tree):
//   search / insert / delete : O(h)
//   in-order traversal       : O(n)
// For a balanced tree h is about log2(n). But a plain BST can degrade: insert
// already-sorted data and every node hangs to one side, making it a linked list
// with h = n and O(n) operations. Fixing that degradation is exactly what AVL
// and Red-Black trees (the next two files) do.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/bst src/trees/bst.cpp

#include <iostream>
#include <format>
#include <memory>
#include <vector>

// One node owns its two children through unique_ptr, so dropping the root
// recursively frees the whole tree with no manual delete.
struct Node {
    int key;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;
    explicit Node(int k) : key(k) {}
};

class BST {
public:
    void insert(int key) { root = insert(std::move(root), key); }

    bool contains(int key) const {
        const Node* cur = root.get();
        while (cur) {
            if (key == cur->key) return true;
            cur = (key < cur->key) ? cur->left.get() : cur->right.get();
        }
        return false;
    }

    void erase(int key) { root = erase(std::move(root), key); }

    // In-order traversal visits left, node, right, which yields the keys in
    // sorted order. This is the property that makes a BST "ordered".
    std::vector<int> in_order() const {
        std::vector<int> out;
        in_order(root.get(), out);
        return out;
    }

private:
    std::unique_ptr<Node> root;

    static std::unique_ptr<Node> insert(std::unique_ptr<Node> node, int key) {
        if (!node) return std::make_unique<Node>(key); // found the empty slot
        if (key < node->key)      node->left  = insert(std::move(node->left), key);
        else if (key > node->key) node->right = insert(std::move(node->right), key);
        // key == node->key: duplicate, ignore (a set, not a multiset)
        return node;
    }

    // Deleting a node has three cases. The hard one is a node with two children:
    // we replace its key with the smallest key in the right subtree (its
    // in-order successor), then delete that successor, which has at most one
    // child and so falls into an easy case.
    static std::unique_ptr<Node> erase(std::unique_ptr<Node> node, int key) {
        if (!node) return nullptr;
        if (key < node->key) {
            node->left = erase(std::move(node->left), key);
        } else if (key > node->key) {
            node->right = erase(std::move(node->right), key);
        } else {
            // Found it.
            if (!node->left)  return std::move(node->right); // 0 or 1 child
            if (!node->right) return std::move(node->left);  // 1 child
            // Two children: find in-order successor (min of right subtree).
            Node* succ = node->right.get();
            while (succ->left) succ = succ->left.get();
            node->key = succ->key;                               // copy key up
            node->right = erase(std::move(node->right), succ->key); // remove it
        }
        return node;
    }

    static void in_order(const Node* node, std::vector<int>& out) {
        if (!node) return;
        in_order(node->left.get(), out);
        out.push_back(node->key);
        in_order(node->right.get(), out);
    }
};

int main() {
    BST tree;
    for (int k : {50, 30, 70, 20, 40, 60, 80, 35}) tree.insert(k);

    std::cout << "Inserted 8 keys. In-order (should be sorted): ";
    for (int k : tree.in_order()) std::cout << k << ' ';
    std::cout << '\n';

    std::cout << std::format("contains(40)? {}\n", tree.contains(40));
    std::cout << std::format("contains(99)? {}\n", tree.contains(99));

    std::cout << "Deleting 30 (a node with two children)...\n";
    tree.erase(30);
    std::cout << "In-order after delete: ";
    for (int k : tree.in_order()) std::cout << k << ' ';
    std::cout << '\n';
    std::cout << std::format("contains(30)? {}\n", tree.contains(30));
}
