#ifndef QUEUE_H
#define QUEUE_H
#include "istructure.h"
#include <deque>
#include <string>
#include <vector>
class Queue : public IStructure {
    std::deque<std::string> data_;
public:
    std::string type() const override { return "Q"; }
    void push(const std::string& v) { data_.push_back(v); }
    bool pop(std::string& v); bool peek(std::string& v) const;
    std::size_t length() const { return data_.size(); }
    std::string print() const override; std::vector<std::string> values() const override;
};
#endif

