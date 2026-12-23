#ifndef STACK_H
#define STACK_H
#include "istructure.h"
#include <string>
#include <vector>
class Stack : public IStructure {
    std::vector<std::string> data_;
public:
    std::string type() const override { return "S"; }
    void push(const std::string& v) { data_.push_back(v); }
    bool pop(std::string& v); bool peek(std::string& v) const;
    std::size_t length() const { return data_.size(); }
    std::string print() const override; std::vector<std::string> values() const override { return data_; }
};
#endif

