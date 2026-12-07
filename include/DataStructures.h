#pragma once
#include <vector>
#include <string>

// Pure logic data structures separated from rendering.
class VisualStack {
public:
    explicit VisualStack(int cap = 8) : m_capacity(cap) {}
    
    bool push(int val);
    bool pop();
    int peek() const;
    bool isEmpty() const;
    int size() const;
    int capacity() const { return m_capacity; }
    void clear() { m_data.clear(); }
    const std::vector<int>& data() const { return m_data; }

private:
    std::vector<int> m_data;
    int m_capacity;
};

class VisualQueue {
public:
    explicit VisualQueue(int cap = 8) : m_capacity(cap), m_front(0), m_size(0) {
        m_data.resize(cap, 0);
    }
    
    bool enqueue(int val);
    bool dequeue();
    int front() const;
    int rear() const;
    bool isEmpty() const { return m_size == 0; }
    int size() const { return m_size; }
    int capacity() const { return m_capacity; }
    void clear() { m_front = 0; m_size = 0; }

    // Access for renderer
    const std::vector<int>& raw() const { return m_data; }
    int getFrontIdx() const { return m_front; }
    int getRearIdx() const { return (m_front + m_size - 1 + m_capacity) % m_capacity; }

private:
    std::vector<int> m_data;
    int m_capacity;
    int m_front;
    int m_size;
};