#ifndef ISTRUCTURE_H
#define ISTRUCTURE_H
#include <string>
#include <vector>
 
class IStructure {
public:
    virtual ~IStructure() = default;
    virtual std::string type() const = 0;
    virtual std::string print() const = 0;
    virtual std::vector<std::string> values() const = 0;
};
#endif
