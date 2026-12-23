#ifndef ARRAY_H
#define ARRAY_H
#include "istructure.h"
#include <string>
#include <vector>
 
class DynamicArray : public IStructure {
    std::vector<std::string> data_;
public:
    std::string type() const override { return "M"; }
    void push(const std::string& value);
    bool insertAt(std::size_t index, const std::string& value);
    bool get(std::size_t index, std::string& value) const;
    bool erase(std::size_t index);
    bool set(std::size_t index, const std::string& value);
    std::size_t length() const;
    std::string print() const override;
    std::vector<std::string> values() const override { return data_; }
};
#endif
