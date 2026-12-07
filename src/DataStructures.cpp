#include "DataStructures.h"

// --- Stack ---
bool VisualStack::push(int val) {
    if (static_cast<int>(m_data.size()) >= m_capacity) return false;
    m_data.push_back(val);
    return true;
}
bool VisualStack::pop() {
    if (m_data.empty()) return false;
    m_data.pop_back();
    return true;
}
int VisualStack::peek() const {
    if (m_data.empty()) return -1;
    return m_data.back();
}
bool VisualStack::isEmpty() const { return m_data.empty(); }
int VisualStack::size() const { return static_cast<int>(m_data.size()); }

// --- Queue ---
bool VisualQueue::enqueue(int val) {
    if (m_size >= m_capacity) return false;
    int rearIdx = (m_front + m_size) % m_capacity;
    m_data[rearIdx] = val;
    m_size++;
    return true;
}
bool VisualQueue::dequeue() {
    if (m_size == 0) return false;
    m_front = (m_front + 1) % m_capacity;
    m_size--;
    return true;
}
int VisualQueue::front() const {
    if (m_size == 0) return -1;
    return m_data[m_front];
}
int VisualQueue::rear() const {
    if (m_size == 0) return -1;
    return m_data[(m_front + m_size - 1) % m_capacity];
}