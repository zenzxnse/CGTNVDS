// btree.cpp  -  B-Tree: a balanced search tree where each node holds MANY keys.
//
// Binary trees branch two ways. A B-tree branches many ways: each node holds a
// sorted run of keys and has one more child than it has keys, so a node with
// keys [10, 20, 30] has four children holding values <10, 10..20, 20..30, >30.
// Fewer, fatter nodes means a very shallow tree, which is why B-trees (and their
// cousin the B+ tree) are the structure behind databases and filesystems: each
// node maps to a disk block, and a shallow tree means few slow disk reads.
//
// A B-tree of "minimum degree" t obeys:
//   - every node except the root has between t-1 and 2t-1 keys;
//   - a non-leaf node with k keys has k+1 children;
//   - all leaves sit at the same depth, which is what keeps it balanced.
//
// Insertion keeps the tree balanced by SPLITTING any full node (2t-1 keys) it
// meets on the way down: the median key moves up into the parent and the node
// becomes two. Because we split on the way down, the parent always has room.
//
// Complexity (t fixed): search / insert : O(log n).
//
// Build: g++ -std=c++23 -O2 -Wall -Wextra -o bin/trees/btree src/trees/btree.cpp

#include <iostream>
#include <format>
#include <memory>
#include <vector>
#include <algorithm>

struct BNode {
    std::vector<int> keys;
    std::vector<std::unique_ptr<BNode>> children;
    bool leaf = true;
};

class BTree {
public:
    explicit BTree(int min_degree) : t(min_degree) {}

    bool contains(int k) const { return contains(root.get(), k); }

    void insert(int k) {
        if (!root) {
            root = std::make_unique<BNode>();
            root->keys.push_back(k);
            return;
        }
        if (std::ssize(root->keys) == 2 * t - 1) {
            // Root is full: grow the tree one level by making a new empty root
            // above the old one, then split the old root into two.
            auto new_root = std::make_unique<BNode>();
            new_root->leaf = false;
            new_root->children.push_back(std::move(root));
            split_child(new_root.get(), 0);
            root = std::move(new_root);
        }
        insert_nonfull(root.get(), k);
    }

    std::vector<int> in_order() const {
        std::vector<int> out;
        in_order(root.get(), out);
        return out;
    }

    void print_structure() const { print(root.get(), 0); }

private:
    int t;
    std::unique_ptr<BNode> root;

    bool contains(const BNode* n, int k) const {
        if (!n) return false;
        int i = 0;
        while (i < std::ssize(n->keys) && k > n->keys[i]) ++i;
        if (i < std::ssize(n->keys) && k == n->keys[i]) return true;
        if (n->leaf) return false;
        return contains(n->children[i].get(), k);
    }

    // Split parent->children[i], which must be full, into two nodes, lifting its
    // median key up into parent at position i.
    void split_child(BNode* parent, int i) {
        BNode* full = parent->children[i].get();
        auto right = std::make_unique<BNode>();
        right->leaf = full->leaf;

        // The right node takes the top t-1 keys; keys[t-1] is the median.
        for (int j = 0; j < t - 1; ++j)
            right->keys.push_back(full->keys[t + j]);
        int median = full->keys[t - 1];

        if (!full->leaf) {
            for (int j = 0; j < t; ++j)
                right->children.push_back(std::move(full->children[t + j]));
            full->children.resize(t);
        }
        full->keys.resize(t - 1);

        parent->children.insert(parent->children.begin() + i + 1, std::move(right));
        parent->keys.insert(parent->keys.begin() + i, median);
    }

    void insert_nonfull(BNode* n, int k) {
        if (n->leaf) {
            auto pos = std::upper_bound(n->keys.begin(), n->keys.end(), k);
            n->keys.insert(pos, k); // sorted insert into a node with room
            return;
        }
        int i = std::ssize(n->keys) - 1;
        while (i >= 0 && k < n->keys[i]) --i;
        ++i; // descend into child i
        if (std::ssize(n->children[i]->keys) == 2 * t - 1) {
            split_child(n, i);
            if (k > n->keys[i]) ++i; // median moved up; pick the correct half
        }
        insert_nonfull(n->children[i].get(), k);
    }

    void in_order(const BNode* n, std::vector<int>& out) const {
        if (!n) return;
        int i = 0;
        for (; i < std::ssize(n->keys); ++i) {
            if (!n->leaf) in_order(n->children[i].get(), out);
            out.push_back(n->keys[i]);
        }
        if (!n->leaf) in_order(n->children[i].get(), out); // rightmost child
    }

    void print(const BNode* n, int depth) const {
        if (!n) return;
        std::cout << std::string(depth * 2, ' ') << "[";
        for (int j = 0; j < std::ssize(n->keys); ++j)
            std::cout << n->keys[j] << (j + 1 < std::ssize(n->keys) ? " " : "");
        std::cout << "]" << (n->leaf ? " (leaf)" : "") << '\n';
        for (const auto& c : n->children) print(c.get(), depth + 1);
    }
};

int main() {
    BTree tree(3); // minimum degree t = 3, so nodes hold 2..5 keys
    std::cout << "B-tree with minimum degree t=3 (each node holds 2 to 5 keys).\n";
    std::cout << "Inserting 1..20 in order.\n\n";
    for (int k = 1; k <= 20; ++k) tree.insert(k);

    std::cout << "Tree structure (indentation = depth):\n";
    tree.print_structure();

    std::cout << "\nIn-order (sorted): ";
    for (int k : tree.in_order()) std::cout << k << ' ';
    std::cout << '\n';
    std::cout << std::format("contains(14)? {}   contains(21)? {}\n",
                             tree.contains(14), tree.contains(21));
}
