// red_black.cpp  -  Red-Black tree: the balanced BST used by std::map and
// std::set in most standard libraries.
//
// Like AVL, a Red-Black (RB) tree is a BST that stays balanced, but it balances
// more loosely, which means fewer rotations on insert and delete. Instead of
// tracking heights it colors each node RED or BLACK and maintains four rules:
//
//   1. Every node is red or black.
//   2. The root is black.
//   3. A red node never has a red child (no two reds in a row).
//   4. Every path from a node down to a null leaf passes through the same
//      number of black nodes (its "black height").
//
// Rules 3 and 4 together force the longest root-to-leaf path to be at most twice
// the shortest, so the height stays O(log n). After a normal BST insert we
// color the new node red and then run a "fix-up" of recolorings and rotations
// to restore any rule we broke.
//
// Complexity: search / insert : O(log n) guaranteed.
//
// This file implements insert (the instructive part) and a verifier that checks
// all four rules hold after a tricky sequence of inserts. Deletion follows the
// same idea with more cases and is left to the docs to describe.
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/red_black src/trees/red_black.cpp

#include <iostream>
#include <format>
#include <vector>

enum class Color { Red, Black };

struct Node {
    int key;
    Color color;
    Node* left;
    Node* right;
    Node* parent;
};

class RedBlackTree {
public:
    RedBlackTree() {
        nil = new Node{0, Color::Black, nullptr, nullptr, nullptr};
        root = nil;
    }
    ~RedBlackTree() {
        destroy(root);
        delete nil;
    }
    RedBlackTree(const RedBlackTree&) = delete;            // keep it simple:
    RedBlackTree& operator=(const RedBlackTree&) = delete; // no copying

    void insert(int key) {
        Node* z = new Node{key, Color::Red, nil, nil, nil};
        // Standard BST descent to find z's parent.
        Node* y = nil;
        Node* x = root;
        while (x != nil) {
            y = x;
            x = (z->key < x->key) ? x->left : x->right;
        }
        z->parent = y;
        if (y == nil)             root = z;       // tree was empty
        else if (z->key < y->key) y->left = z;
        else                      y->right = z;
        insert_fixup(z); // restore the red-black rules
    }

    std::vector<int> in_order() const {
        std::vector<int> out;
        in_order(root, out);
        return out;
    }

    // Returns the tree height (edges on the longest path) for illustration.
    int height() const { return height(root); }

    // Checks all four rules and returns true if the tree is a valid RB tree.
    bool is_valid() const {
        if (root->color != Color::Black) return false;     // rule 2
        int black_height = 0;
        return check(root, 0, black_height);
    }

private:
    Node* nil;   // shared sentinel standing in for every null leaf (always black)
    Node* root;

    void left_rotate(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        if (y->left != nil) y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nil)        root = y;
        else if (x == x->parent->left) x->parent->left = y;
        else                           x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    void right_rotate(Node* x) {
        Node* y = x->left;
        x->left = y->right;
        if (y->right != nil) y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nil)        root = y;
        else if (x == x->parent->right) x->parent->right = y;
        else                            x->parent->left = y;
        y->right = x;
        x->parent = y;
    }

    // After inserting red node z, the only rule that can break is rule 3 (a red
    // node with a red parent). We push the violation up the tree until it is
    // resolved, using the color of z's "uncle" to decide between recoloring
    // (cheap) and rotating (structural).
    void insert_fixup(Node* z) {
        while (z->parent->color == Color::Red) {
            if (z->parent == z->parent->parent->left) {
                Node* uncle = z->parent->parent->right;
                if (uncle->color == Color::Red) {
                    // Case 1: uncle red -> recolor and move up.
                    z->parent->color = Color::Black;
                    uncle->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->right) {
                        // Case 2: zig-zag -> rotate to a straight line.
                        z = z->parent;
                        left_rotate(z);
                    }
                    // Case 3: straight line -> recolor and rotate the grandparent.
                    z->parent->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    right_rotate(z->parent->parent);
                }
            } else {
                // Mirror image of the above, with left/right swapped.
                Node* uncle = z->parent->parent->left;
                if (uncle->color == Color::Red) {
                    z->parent->color = Color::Black;
                    uncle->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    z = z->parent->parent;
                } else {
                    if (z == z->parent->left) {
                        z = z->parent;
                        right_rotate(z);
                    }
                    z->parent->color = Color::Black;
                    z->parent->parent->color = Color::Red;
                    left_rotate(z->parent->parent);
                }
            }
        }
        root->color = Color::Black; // rule 2, always safe to enforce
    }

    void in_order(Node* n, std::vector<int>& out) const {
        if (n == nil) return;
        in_order(n->left, out);
        out.push_back(n->key);
        in_order(n->right, out);
    }

    int height(Node* n) const {
        if (n == nil) return 0;
        return 1 + std::max(height(n->left), height(n->right));
    }

    // Recursively verify rule 3 (no red-red) and rule 4 (equal black height).
    // black_so_far counts black nodes from the root to n's parent.
    bool check(Node* n, int black_so_far, int& black_height) const {
        if (n->color == Color::Black) black_so_far++;
        if (n == nil) {
            if (black_height == 0) black_height = black_so_far; // first leaf sets it
            return black_so_far == black_height;                // rule 4
        }
        if (n->color == Color::Red) { // rule 3
            if (n->left->color == Color::Red || n->right->color == Color::Red)
                return false;
        }
        return check(n->left, black_so_far, black_height)
            && check(n->right, black_so_far, black_height);
    }

    void destroy(Node* n) {
        if (n == nil) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
};

int main() {
    RedBlackTree tree;
    // Insert 1..15 in increasing order: the worst case for an unbalanced BST.
    std::cout << "Inserting 1..15 in increasing order.\n";
    for (int k = 1; k <= 15; ++k) tree.insert(k);

    std::cout << "In-order (sorted): ";
    for (int k : tree.in_order()) std::cout << k << ' ';
    std::cout << '\n';

    // 15 nodes: a balanced tree has height 4; a plain BST here would be 15.
    std::cout << std::format("RB tree height with 15 sorted inserts: {} "
                             "(a plain BST would be 15)\n", tree.height());
    std::cout << std::format("All four red-black rules hold? {}\n", tree.is_valid());
}
