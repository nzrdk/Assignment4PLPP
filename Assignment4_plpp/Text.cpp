#include "Text.h"

void Text::addLine(Line* line) {
    lines.push_back(line);
}

void Text::printAll() const {
    for (size_t i = 0; i < lines.size(); ++i) {
        lines[i]->print();
    }
}

std::string Text::serializeAll() const {
    std::string result = "";
    for (size_t i = 0; i < lines.size(); ++i) {
        result += lines[i]->serialize() + "\n";
    }
    return result;
}

Text::~Text() {
    for (size_t i = 0; i < lines.size(); ++i) {
        delete lines[i];
    }
}