#include "slist.h"
#include <sstream>

static void printReverseRec(const SListNode* n, std::ostringstream& o) {
    if (!n) return;
    printReverseRec(n->next, o);
    o << n->value << " -> ";
}

SinglyList::~SinglyList() {
    while (head_) { SListNode* n = head_; head_ = head_->next; delete n; }
}
void SinglyList::pushBack(const std::string& v) {
    auto* n = new SListNode(v);
    if (!head_) head_ = tail_ = n; else { tail_->next = n; tail_ = n; }
    ++size_;
}
void SinglyList::pushFront(const std::string& v) {
    auto* n = new SListNode(v);
    n->next = head_; head_ = n;
    if (!tail_) tail_ = n;
    ++size_;
}
bool SinglyList::insertBefore(const std::string& target, const std::string& v) {
    if (!head_) return false;
    if (head_->value == target) { pushFront(v); return true; }
    SListNode* p = head_;
    while (p->next && p->next->value != target) p = p->next;
    if (!p->next) return false;
    auto* n = new SListNode(v);
    n->next = p->next; p->next = n;
    ++size_; return true;
}
bool SinglyList::insertAfter(const std::string& target, const std::string& v) {
    for (SListNode* p = head_; p; p = p->next) {
        if (p->value == target) {
            auto* n = new SListNode(v);
            n->next = p->next; p->next = n;
            if (tail_ == p) tail_ = n;
            ++size_; return true;
        }
    }
    return false;
}
bool SinglyList::popFront() {
    if (!head_) return false;
    SListNode* n = head_; head_ = head_->next; delete n;
    --size_; if (!head_) tail_ = nullptr; return true;
}
bool SinglyList::popBack() {
    if (!head_) return false;
    if (head_ == tail_) return popFront();
    SListNode* p = head_;
    while (p->next != tail_) p = p->next;
    delete tail_; tail_ = p; tail_->next = nullptr;
    --size_; return true;
}
bool SinglyList::deleteBefore(const std::string& target) {
    if (!head_ || head_->value == target) return false;
    if (head_->next && head_->next->value == target) return popFront();
    SListNode* p = head_;
    while (p->next && p->next->next && p->next->next->value != target) p = p->next;
    if (!p->next || !p->next->next) return false;
    SListNode* n = p->next; p->next = n->next; delete n; --size_; return true;
}
bool SinglyList::deleteAfter(const std::string& target) {
    for (SListNode* p = head_; p; p = p->next) {
        if (p->value == target) {
            if (!p->next) return false;
            SListNode* n = p->next; p->next = n->next;
            if (tail_ == n) tail_ = p;
            delete n; --size_; return true;
        }
    }
    return false;
}
bool SinglyList::eraseValue(const std::string& v) {
    if (!head_) return false;
    if (head_->value == v) return popFront();
    SListNode* p = head_;
    while (p->next && p->next->value != v) p = p->next;
    if (!p->next) return false;
    SListNode* n = p->next; p->next = n->next;
    if (tail_ == n) tail_ = p;
    delete n; --size_; return true;
}
bool SinglyList::find(const std::string& v) const {
    for (auto* p = head_; p; p = p->next) if (p->value == v) return true;
    return false;
}
bool SinglyList::getAt(std::size_t i, std::string& v) const {
    auto* p = head_;
    while (p && i > 0) { p = p->next; --i; }
    if (!p) return false;
    v = p->value; return true;
}
std::string SinglyList::print() const {
    std::ostringstream o;
    for (auto* p = head_; p; p = p->next) o << p->value << " -> ";
    return o.str() + "NULL";
}
std::string SinglyList::printReverse() const {
    std::ostringstream o;
    printReverseRec(head_, o);
    return o.str() + "NULL";
}
std::vector<std::string> SinglyList::values() const {
    std::vector<std::string> v;
    for (auto* p = head_; p; p = p->next) v.push_back(p->value);
    return v;
}
