#include "TextLine.h"

TextLine::TextLine(const std::string& t) : text(t) {}

void TextLine::print() const {
    std::cout << "Text: " << text << std::endl;
}

std::string TextLine::serialize() const {
    return "TEXT|" + text;
}