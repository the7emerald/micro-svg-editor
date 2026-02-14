#ifndef HELPER_H
#define HELPER_H

#include <string>

#include <QColor>

typedef long double ld;

bool isEndline(char c);
bool isSpace(char c);
bool isNumber(std::string s);
void removeEndline(std::string &str);
void removeSpaces(std::string &str);
std::string generateRandomId();
QColor toQColor(const std::string &s);

#endif