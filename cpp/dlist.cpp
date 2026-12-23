#include "dlist.h"
#include <sstream>

DoublyList::~DoublyList() {
    while (head_) { ListNode* n = head_; head_ = head_->next; delete n; }
}
void DoublyList::pushBack(const std::string& v) {
    auto* n = new ListNode(v);
    n->prev = tail_;
    if (tail_) tail_->next = n; else head_ = n;
    tail_ = n; ++size_;
}
void DoublyList::pushFront(const std::string& v) {
    auto* n = new ListNode(v);
    n->next = head_;
    if (head_) head_->prev = n; else tail_ = n;
    head_ = n; ++size_;
}
bool DoublyList::insertBefore(const std::string& t, const std::string& v) {
    for (auto* p = head_; p; p = p->next) {
        if (p->value == t) {
            if (p == head_) { pushFront(v); return true; }
            auto* n = new ListNode(v);
            n->prev = p->prev; n->next = p;
            p->prev->next = n; p->prev = n;
            ++size_; return true;
        }
    }
    return false;
}
bool DoublyList::insertAfter(const std::string& t, const std::string& v) {
    for (auto* p = head_; p; p = p->next) {
        if (p->value == t) {
            if (p == tail_) { pushBack(v); return true; }
            auto* n = new ListNode(v);
            n->next = p->next; n->prev = p;
            p->next->prev = n; p->next = n;
            ++size_; return true;
        }
    }
    return false;
}
bool DoublyList::popFront() {
    if (!head_) return false;
    auto* n = head_; head_ = head_->next;
    if (head_) head_->prev = nullptr; else tail_ = nullptr;
    delete n; --size_; return true;
}
bool DoublyList::popBack() {
    if (!tail_) return false;
    auto* n = tail_; tail_ = tail_->prev;
    if (tail_) tail_->next = nullptr; else head_ = nullptr;
    delete n; --size_; return true;
}
bool DoublyList::deleteBefore(const std::string& t) {
    for (auto* p = head_; p; p = p->next) {
        if (p->value == t) {
            if (!p->prev) return false;
            if (p->prev == head_) return popFront();
            auto* n = p->prev;
            n->prev->next = p; p->prev = n->prev;
            delete n; --size_; return true;
        }
    }
    return false;
}
bool DoublyList::deleteAfter(const std::string& t) {
    for (auto* p = head_; p; p = p->next) {
        if (p->value == t) {
            if (!p->next) return false;
            if (p->next == tail_) return popBack();
            auto* n = p->next;
            p->next = n->next; n->next->prev = p;
            delete n; --size_; return true;
        }
    }
    return false;
}
bool DoublyList::eraseValue(const std::string& v) {
    for (auto* p = head_; p; p = p->next) {
        if (p->value == v) {
            if (p == head_) return popFront();
            if (p == tail_) return popBack();
            p->prev->next = p->next; p->next->prev = p->prev;
            delete p; --size_; return true;
        }
    }
    return false;
}
bool DoublyList::find(const std::string& v) const {
    for (auto* p = head_; p; p = p->next) if (p->value == v) return true;
    return false;
}
bool DoublyList::getAt(std::size_t i, std::string& v) const {
    auto* p = head_;
    while (p && i > 0) { p = p->next; --i; }
    if (!p) return false;
    v = p->value; return true;
}
std::string DoublyList::print() const {
    std::ostringstream o; o << "NULL <-> ";
    for (auto* p = head_; p; p = p->next) o << p->value << " <-> ";
    return o.str() + "NULL";
}
std::string DoublyList::printBackward() const {
    std::ostringstream o; o << "NULL <-> ";
    for (auto* p = tail_; p; p = p->prev) o << p->value << " <-> ";
    return o.str() + "NULL";
}
std::vector<std::string> DoublyList::values() const {
    std::vector<std::string> v;
    for (auto* p = head_; p; p = p->next) v.push_back(p->value);
    return v;
}
