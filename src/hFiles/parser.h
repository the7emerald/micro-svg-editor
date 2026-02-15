#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <memory>

#include "helperFunctions.h"

class GraphicsObject;

std::vector<std::unique_ptr<GraphicsObject>> parseSVG(const std::string &path, std::pair<double, double> &svgSize);

#endif