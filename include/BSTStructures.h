#pragma once
#include <vector>

struct BSTNode {
    int val;
    BSTNode* left = nullptr;
    BSTNode* right = nullptr;
    explicit BSTNode(int v) : val(v) {}
};

// Used by the layout engine to render the tree
struct RenderBSTNode {
    int id;
    int val;
    float x, y;
    bool isHighlight;
    bool isSearchPath;
    bool isNew;
};

class BinarySearchTree {
public:
    BinarySearchTree() = default;
    ~BinarySearchTree() { clear(); }

    // Prevent copying to avoid double-free bugs
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    bool insert(int val);
    bool search(int val, std::vector<int>& path);
    bool remove(int val);
    void clear();

    int getMin() const;
    int getMax() const;
    int height() const;
    int size() const { return m_size; }

    // Traversal generators (returns sequence of node values)
    std::vector<int> inorder() const;
    std::vector<int> preorder() const;
    std::vector<int> postorder() const;
    std::vector<int> levelOrder() const;

    BSTNode* root() const { return m_root; }

private:
    BSTNode* m_root = nullptr;
    int m_size = 0;

    BSTNode* insertRec(BSTNode* node, int val, bool& success);
    BSTNode* removeRec(BSTNode* node, int val, bool& success);
    BSTNode* findMinNode(BSTNode* node) const;
    int getHeightRec(BSTNode* node) const;
    void clearRec(BSTNode* node);
    void inorderRec(BSTNode* node, std::vector<int>& out) const;
    void preorderRec(BSTNode* node, std::vector<int>& out) const;
    void postorderRec(BSTNode* node, std::vector<int>& out) const;
};