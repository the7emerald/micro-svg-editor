#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <unordered_map>
#include <QColor>
#include <QPainter>
#include <QPainterPath>

class GraphicsObject;

bool isEndline(char c);
bool isSpace(char c);

bool isNumber(std::string s);

void removeEndline(std::string &str);

void removeSpaces(std::string &str);

std::string generateRandomId();

QColor toQColor(const std::string &s);

std::vector<std::unique_ptr<GraphicsObject>> readSvgXml(const std::string &path, std::pair<long double, long double> &svgSize);

#endif