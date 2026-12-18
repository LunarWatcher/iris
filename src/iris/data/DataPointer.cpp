#include "DataPointer.hpp"

#include <sstream>

namespace iris {

bool DataPointer::operator==(const DataPointer& other) const {
    return path == other.path;
}
bool DataPointer::operator<(const DataPointer& other) const {
    return path < other.path;
}
bool DataPointer::operator>(const DataPointer& other) const {
    return path > other.path;
}

bool DataPointer::operator<=(const DataPointer& other) const {
    return path <= other.path;
}
bool DataPointer::operator>=(const DataPointer& other) const {
    return path >= other.path;
}
std::strong_ordering DataPointer::operator<=>(const DataPointer &other) const {
  return path <=> other.path;
}

std::string DataPointer::join() const {
    return rawPath;
}

}
