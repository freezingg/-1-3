#pragma once
#include "istructure.h"
#include "node.h"
#include <cstddef>
#include <string>
#include <vector>

class DoublyList : public IStructure {
public:
    DoublyList() = default;
    ~DoublyList() override;
    std::string type() const override { return "L"; }

    void pushBack(const std::string& v);
    void pushFront(const std::string& v);
    bool insertBefore(const std::string& t, const std::string& v);
    bool insertAfter(const std::string& t, const std::string& v);
    bool popFront();
    bool popBack();
    bool deleteBefore(const std::string& t);
    bool deleteAfter(const std::string& t);
    bool eraseValue(const std::string& v);
    bool find(const std::string& v) const;
    bool getAt(std::size_t i, std::string& v) const;

    std::string print() const override;
    std::string printBackward() const;
    std::vector<std::string> values() const override;
    std::size_t length() const { return size_; }

private:
    ListNode* head_ = nullptr;
    ListNode* tail_ = nullptr;
    std::size_t size_ = 0;
};
