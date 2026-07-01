#pragma once
#include "includes.h"
#include "Line.h"

class Text {
    std::vector<Line*> lines;
public:
    void addLine(Line* line);
    void printAll() const;
    std::string serializeAll() const;
    ~Text();
};