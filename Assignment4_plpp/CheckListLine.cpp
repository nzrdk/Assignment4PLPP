#include "ChecklistLine.h"

ChecklistLine::ChecklistLine(const std::string& i, bool c) : item(i), checked(c) {}

void ChecklistLine::print() const {
    std::cout << "[ " << (checked ? "x" : " ") << " ] " << item << std::endl;
}

std::string ChecklistLine::serialize() const {
    return "CHECKLIST|" + std::to_string(checked) + "|" + item;
}