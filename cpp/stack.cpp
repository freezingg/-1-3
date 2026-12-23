#include "stack.h"
#include <sstream>

bool Stack::pop(std::string& v) {
    if (data_.empty()) return false;
    v = data_.back();
    data_.pop_back();
    return true;
}
bool Stack::peek(std::string& v) const {
    if (data_.empty()) return false;
    v = data_.back();
    return true;
}
std::string Stack::print() const {
    std::ostringstream o;
    for (std::size_t i = data_.size(); i > 0; --i) {
        if (i != data_.size()) o << " ";
        o << data_[i - 1];
    }
    return o.str();
}
