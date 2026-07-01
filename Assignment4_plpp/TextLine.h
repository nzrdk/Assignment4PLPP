#pragma once
#include "Line.h"

class TextLine : public Line {
    std::string text;
public:
    TextLine(const std::string& t);
    void print() const override;
    std::string serialize() const override;
};