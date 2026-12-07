#include "LinkedListStructures.h"
#include <stdexcept>

void LinkedList::setType(ListType type) {
    if (m_type == type) return;
    m_type = type;
    clear();
}

void LinkedList::clear() {
    Node* curr = m_head;
    if (m_type == ListType::Circular && m_tail) m_tail->next = nullptr; // break cycle
    
    while (curr) {
        Node* nextNode = curr->next;
        delete curr;
        curr = nextNode;
    }
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;
}

bool LinkedList::insertFront(int val) {
    Node* newNode = new Node(val);
    if (!m_head) {
        m_head = newNode;
        m_tail = newNode;
    } else {
        newNode->next = m_head;
        if (m_type == ListType::Doubly) m_head->prev = newNode;
        m_head = newNode;
    }
    if (m_type == ListType::Circular) m_tail->next = m_head;
    m_size++;
    return true;
}

bool LinkedList::insertEnd(int val) {
    Node* newNode = new Node(val);
    if (!m_head) {
        m_head = newNode;
        m_tail = newNode;
    } else {
        m_tail->next = newNode;
        if (m_type == ListType::Doubly) newNode->prev = m_tail;
        m_tail = newNode;
    }
    if (m_type == ListType::Circular) m_tail->next = m_head;
    m_size++;
    return true;
}

bool LinkedList::insertPos(int val, int pos) {
    if (pos < 0 || pos > m_size) return false;
    if (pos == 0) return insertFront(val);
    if (pos == m_size) return insertEnd(val);

    Node* curr = m_head;
    for (int i = 0; i < pos - 1; ++i) curr = curr->next;

    Node* newNode = new Node(val);
    newNode->next = curr->next;
    if (m_type == ListType::Doubly && curr->next) curr->next->prev = newNode;
    curr->next = newNode;
    m_size++;
    return true;
}

bool LinkedList::deleteFront() {
    if (!m_head) return false;
    Node* temp = m_head;
    m_head = m_head->next;
    if (m_head) {
        if (m_type == ListType::Doubly) m_head->prev = nullptr;
    } else {
        m_tail = nullptr;
    }
    if (m_type == ListType::Circular && m_tail) m_tail->next = m_head;
    delete temp;
    m_size--;
    return true;
}

bool LinkedList::deleteEnd() {
    if (!m_head) return false;
    if (m_head == m_tail) return deleteFront();

    Node* curr = m_head;
    while (curr->next != m_tail) curr = curr->next;
    
    delete m_tail;
    m_tail = curr;
    m_tail->next = (m_type == ListType::Circular) ? m_head : nullptr;
    m_size--;
    return true;
}

bool LinkedList::deletePos(int pos) {
    if (pos < 0 || pos >= m_size) return false;
    if (pos == 0) return deleteFront();
    if (pos == m_size - 1) return deleteEnd();

    Node* curr = m_head;
    for (int i = 0; i < pos - 1; ++i) curr = curr->next;

    Node* temp = curr->next;
    curr->next = temp->next;
    if (m_type == ListType::Doubly && temp->next) temp->next->prev = curr;
    delete temp;
    m_size--;
    return true;
}

bool LinkedList::updatePos(int pos, int val) {
    if (pos < 0 || pos >= m_size) return false;
    Node* curr = m_head;
    for (int i = 0; i < pos; ++i) curr = curr->next;
    curr->data = val;
    return true;
}

int LinkedList::get(int pos) const {
    if (pos < 0 || pos >= m_size) return -1;
    Node* curr = m_head;
    for (int i = 0; i < pos; ++i) curr = curr->next;
    return curr->data;
}

bool LinkedList::search(int val, int& outPos) const {
    Node* curr = m_head;
    int idx = 0;
    while (curr) {
        if (curr->data == val) {
            outPos = idx;
            return true;
        }
        curr = curr->next;
        idx++;
        if (m_type == ListType::Circular && curr == m_head) break;
    }
    return false;
}

std::vector<RenderNode> LinkedList::getRenderNodes() const {
    std::vector<RenderNode> out;
    Node* curr = m_head;
    int idx = 0;
    while (curr) {
        out.push_back({idx, curr->data, curr == m_head, curr == m_tail, false, false});
        curr = curr->next;
        idx++;
        if (m_type == ListType::Circular && curr == m_head) break;
    }
    return out;
}