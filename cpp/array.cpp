#include "array.h"
#include <sstream>

void DynamicArray::push(const std::string& value) {
    data_.push_back(value);
}
bool DynamicArray::insertAt(std::size_t i, const std::string& v) {
    if (i > data_.size()) return false;
    data_.insert(data_.begin() + static_cast<std::ptrdiff_t>(i), v);
    return true;
}
bool DynamicArray::get(std::size_t i, std::string& v) const {
    if (i >= data_.size()) return false;
    v = data_[i];
    return true;
}
bool DynamicArray::erase(std::size_t i) {
    if (i >= data_.size()) return false;
    data_.erase(data_.begin() + static_cast<std::ptrdiff_t>(i));
    return true;
}
bool DynamicArray::set(std::size_t i, const std::string& v) {
    if (i >= data_.size()) return false;
    data_[i] = v;
    return true;
}
std::size_t DynamicArray::length() const {
    return data_.size();
}
std::string DynamicArray::print() const {
    std::ostringstream out;
    out << "Array[" << data_.size() << "]: ";
    for (std::size_t i = 0; i < data_.size(); ++i) {
        if (i) out << " ";
        out << data_[i];
    }
    return out.str();
}
