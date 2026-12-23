#include "queue.h"
#include <sstream>

bool Queue::pop(std::string& v) {
    if (data_.empty()) return false;
    v = data_.front();
    data_.pop_front();
    return true;
}
bool Queue::peek(std::string& v) const {
    if (data_.empty()) return false;
    v = data_.front();
    return true;
}
std::string Queue::print() const {
    std::ostringstream o;
    for (std::size_t i = 0; i < data_.size(); ++i) {
        if (i) o << " ";
        o << data_[i];
    }
    return o.str();
}
std::vector<std::string> Queue::values() const {
    return {data_.begin(), data_.end()};
}
