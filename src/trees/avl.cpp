// avl.cpp  -  AVL tree: a BST that keeps itself balanced after every insert.
//
// A plain BST can degrade into a linked list. An AVL tree prevents that by
// enforcing one extra rule on top of the BST rule:
//   for EVERY node, the heights of its two subtrees differ by at most 1.
// That difference (left height minus right height) is the node's BALANCE
// FACTOR, which stays in {-1, 0, +1}. When an insert pushes it to -2 or +2, the
// tree performs a ROTATION, a small local rearrangement that restores balance
// without breaking the BST ordering. Because balance is enforced, the height is
// always about log2(n).
//
// Complexity: search / insert : O(log n) guaranteed (not just on average).
//
// The four rotation cases (named by where the new node landed):
//   LL: heavy on left-left   -> one right rotation
//   RR: heavy on right-right -> one left rotation
//   LR: heavy on left-right  -> left-rotate child, then right-rotate node
//   RL: heavy on right-left  -> right-rotate child, then left-rotate node
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/avl src/trees/avl.cpp

#include <iostream>
#include <format>
#include <memory>
#include <vector>
#include <algorithm>

struct Node {
    int key;
    int height = 1; // height of this node (a leaf has height 1)
    std::unique_ptr<Node> left, right;
    explicit Node(int k) : key(k) {}
};

class AVL {
public:
    void insert(int key) { root = insert(std::move(root), key); }

    std::vector<int> in_order() const {
        std::vector<int> out;
        in_order(root.get(), out);
        return out;
    }

    int height() const { return h(root.get()); }

private:
    std::unique_ptr<Node> root;

    static int h(const Node* n) { return n ? n->height : 0; }

    static int balance_factor(const Node* n) {
        return n ? h(n->left.get()) - h(n->right.get()) : 0;
    }

    static void update_height(Node* n) {
        n->height = 1 + std::max(h(n->left.get()), h(n->right.get()));
    }

    // Right rotation around y. The left child x becomes the new subtree root.
    // Before:  y(/x(/A,B),C)      After:  x(/A, y(/B,C))
    // The BST order A < x < B < y < C is preserved by both shapes; only the
    // heights change, which is what rebalancing needs.
    static std::unique_ptr<Node> rotate_right(std::unique_ptr<Node> y) {
        std::unique_ptr<Node> x = std::move(y->left);
        y->left = std::move(x->right); // B moves under y
        update_height(y.get());
        x->right = std::move(y);        // y becomes x's right child
        update_height(x.get());
        return x;
    }

    // Left rotation around x (the mirror image of rotate_right).
    static std::unique_ptr<Node> rotate_left(std::unique_ptr<Node> x) {
        std::unique_ptr<Node> y = std::move(x->right);
        x->right = std::move(y->left);
        update_height(x.get());
        y->left = std::move(x);
        update_height(y.get());
        return y;
    }

    static std::unique_ptr<Node> rebalance(std::unique_ptr<Node> node) {
        update_height(node.get());
        int bf = balance_factor(node.get());

        if (bf > 1) { // left-heavy
            if (balance_factor(node->left.get()) < 0)      // LR case
                node->left = rotate_left(std::move(node->left));
            return rotate_right(std::move(node));          // LL (or finished LR)
        }
        if (bf < -1) { // right-heavy
            if (balance_factor(node->right.get()) > 0)     // RL case
                node->right = rotate_right(std::move(node->right));
            return rotate_left(std::move(node));           // RR (or finished RL)
        }
        return node; // already balanced
    }

    static std::unique_ptr<Node> insert(std::unique_ptr<Node> node, int key) {
        if (!node) return std::make_unique<Node>(key);
        if (key < node->key)      node->left  = insert(std::move(node->left), key);
        else if (key > node->key) node->right = insert(std::move(node->right), key);
        else return node; // no duplicates
        return rebalance(std::move(node)); // fix balance on the way back up
    }

    static void in_order(const Node* n, std::vector<int>& out) {
        if (!n) return;
        in_order(n->left.get(), out);
        out.push_back(n->key);
        in_order(n->right.get(), out);
    }
};

int main() {
    AVL tree;
    // Insert strictly increasing keys. A plain BST would become a height-7
    // "linked list" here; the AVL tree stays shallow by rotating.
    std::cout << "Inserting 1..7 in increasing order (worst case for a plain BST).\n";
    for (int k = 1; k <= 7; ++k) tree.insert(k);

    std::cout << "In-order (sorted): ";
    for (int k : tree.in_order()) std::cout << k << ' ';
    std::cout << '\n';

    // 7 nodes in a balanced tree have height 3 (ceil(log2(7+1)) = 3). A plain
    // BST fed sorted data would have height 7.
    std::cout << std::format("AVL height with 7 sorted inserts: {} "
                             "(a plain BST would be 7)\n", tree.height());
}
