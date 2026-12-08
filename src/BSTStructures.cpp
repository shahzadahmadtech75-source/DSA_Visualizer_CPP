#include "BSTStructures.h"
#include <queue>
#include <algorithm>
#include <climits>

bool BinarySearchTree::insert(int val) {
    bool success = false;
    m_root = insertRec(m_root, val, success);
    if (success) m_size++;
    return success;
}

BSTNode* BinarySearchTree::insertRec(BSTNode* node, int val, bool& success) {
    if (!node) {
        success = true;
        return new BSTNode(val);
    }
    if (val < node->val) node->left = insertRec(node->left, val, success);
    else if (val > node->val) node->right = insertRec(node->right, val, success);
    else success = false; // Duplicate rejected
    return node;
}

bool BinarySearchTree::search(int val, std::vector<int>& path) {
    path.clear();
    BSTNode* curr = m_root;
    while (curr) {
        path.push_back(curr->val);
        if (val == curr->val) return true;
        if (val < curr->val) curr = curr->left;
        else curr = curr->right;
    }
    return false;
}

bool BinarySearchTree::remove(int val) {
    bool success = false;
    m_root = removeRec(m_root, val, success);
    if (success) m_size--;
    return success;
}

BSTNode* BinarySearchTree::removeRec(BSTNode* node, int val, bool& success) {
    if (!node) return nullptr;
    if (val < node->val) node->left = removeRec(node->left, val, success);
    else if (val > node->val) node->right = removeRec(node->right, val, success);
    else {
        success = true;
        // Case 1 & 2: No child or one child
        if (!node->left) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (!node->right) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        // Case 3: Two children
        BSTNode* temp = findMinNode(node->right);
        node->val = temp->val;
        node->right = removeRec(node->right, temp->val, success);
    }
    return node;
}

BSTNode* BinarySearchTree::findMinNode(BSTNode* node) const {
    while (node && node->left) node = node->left;
    return node;
}

int BinarySearchTree::getMin() const {
    BSTNode* n = findMinNode(m_root);
    return n ? n->val : -1;
}

int BinarySearchTree::getMax() const {
    BSTNode* n = m_root;
    while (n && n->right) n = n->right;
    return n ? n->val : -1;
}

int BinarySearchTree::height() const {
    return getHeightRec(m_root);
}

int BinarySearchTree::getHeightRec(BSTNode* node) const {
    if (!node) return 0;
    return 1 + std::max(getHeightRec(node->left), getHeightRec(node->right));
}

void BinarySearchTree::clear() {
    clearRec(m_root);
    m_root = nullptr;
    m_size = 0;
}

void BinarySearchTree::clearRec(BSTNode* node) {
    if (!node) return;
    clearRec(node->left);
    clearRec(node->right);
    delete node;
}

std::vector<int> BinarySearchTree::inorder() const {
    std::vector<int> out;
    inorderRec(m_root, out);
    return out;
}
void BinarySearchTree::inorderRec(BSTNode* node, std::vector<int>& out) const {
    if (!node) return;
    inorderRec(node->left, out);
    out.push_back(node->val);
    inorderRec(node->right, out);
}

std::vector<int> BinarySearchTree::preorder() const {
    std::vector<int> out;
    preorderRec(m_root, out);
    return out;
}
void BinarySearchTree::preorderRec(BSTNode* node, std::vector<int>& out) const {
    if (!node) return;
    out.push_back(node->val);
    preorderRec(node->left, out);
    preorderRec(node->right, out);
}

std::vector<int> BinarySearchTree::postorder() const {
    std::vector<int> out;
    postorderRec(m_root, out);
    return out;
}
void BinarySearchTree::postorderRec(BSTNode* node, std::vector<int>& out) const {
    if (!node) return;
    postorderRec(node->left, out);
    postorderRec(node->right, out);
    out.push_back(node->val);
}

std::vector<int> BinarySearchTree::levelOrder() const {
    std::vector<int> out;
    if (!m_root) return out;
    std::queue<BSTNode*> q;
    q.push(m_root);
    while (!q.empty()) {
        BSTNode* curr = q.front();
        q.pop();
        out.push_back(curr->val);
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    return out;
}