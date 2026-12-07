#pragma once
#include <vector>

enum class ListType { Singly, Doubly, Circular };

// Genuine pointer-based node
struct Node {
    int data;
    Node* next = nullptr;
    Node* prev = nullptr;
    explicit Node(int val) : data(val) {}
};

// Helper struct to pass to the renderer
struct RenderNode {
    int id;         // Unique identifier for animations
    int data;
    bool isHead;
    bool isTail;
    bool isHighlight;
    bool isSearching;
};

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList() { clear(); }

    // Prevent copying to avoid double-free bugs
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void setType(ListType type);
    ListType type() const { return m_type; }

    bool insertFront(int val);
    bool insertEnd(int val);
    bool insertPos(int val, int pos);
    bool deleteFront();
    bool deleteEnd();
    bool deletePos(int pos);
    bool updatePos(int pos, int val);
    void clear();

    int size() const { return m_size; }
    int get(int pos) const;
    bool search(int val, int& outPos) const;

    std::vector<RenderNode> getRenderNodes() const;

private:
    Node* m_head = nullptr;
    Node* m_tail = nullptr;
    int m_size = 0;
    ListType m_type = ListType::Singly;
};