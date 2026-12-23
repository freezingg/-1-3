#pragma once
#include "istructure.h"
#include <cstddef>
#include <string>
#include <vector>

struct SListNode {
    std::string value;
    SListNode* next = nullptr;
    explicit SListNode(const std::string& v) : value(v) {}
};

class SinglyList : public IStructure {
public:
    SinglyList() = default;
    ~SinglyList() override;
    std::string type() const override { return "F"; }

    void pushBack(const std::string& v);
    void pushFront(const std::string& v);
    bool insertBefore(const std::string& target, const std::string& v);
    bool insertAfter(const std::string& target, const std::string& v);
    bool popFront();
    bool popBack();
    bool deleteBefore(const std::string& target);
    bool deleteAfter(const std::string& target);
    bool eraseValue(const std::string& v);
    bool find(const std::string& v) const;
    bool getAt(std::size_t i, std::string& v) const;

    std::string print() const override;
    std::string printReverse() const;
    std::vector<std::string> values() const override;
    std::size_t length() const { return size_; }

private:
    SListNode* head_ = nullptr;
    SListNode* tail_ = nullptr;
    std::size_t size_ = 0;
};
