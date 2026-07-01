#include "ContactLine.h"

ContactLine::ContactLine(const std::string& n, const std::string& s, const std::string& e)
    : name(n), surname(s), email(e) {}

void ContactLine::print() const {
    std::cout << "Contact - " << name << " " << surname << ", E-mail: " << email << std::endl;
}

std::string ContactLine::serialize() const {
    return "CONTACT|" + name + "|" + surname + "|" + email;
}