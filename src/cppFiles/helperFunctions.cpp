#include "helperFunctions.h"

#include <algorithm>
#include <sstream>
#include <random>

#include <QColor>

bool isEndline(char c) { return c == '\n'; } // checks if the character is an endline character
bool isSpace(char c) { return c == ' '; }    // checks if the character is a space character

// check if the given string is a valid number
bool isNumber(std::string s)
{
    try
    {
        long double _ = std::stold(s);
        return true;
    }
    catch (...)
    {
        return false;
    }
}

// remove all endlines from the given string
void removeEndline(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isEndline);
    str.erase(it, str.end());
}

// remove all spaces from the given string
void removeSpaces(std::string &str)
{
    auto it = std::remove_if(str.begin(), str.end(), isSpace);
    str.erase(it, str.end());
}

// generates a random id of the form id_<random_hexadecimal_value>
std::string generateRandomId()
{
    static std::mt19937_64 rng(std::random_device{}());  // get random number generator with seed from the system
    static std::uniform_int_distribution<uint64_t> dist; // convert the bits from rng into a value in the range [0, 2^64 - 1]
    uint64_t randomValue = dist(rng);                    // get a random value
    std::ostringstream ss;
    ss << "id_";
    ss << std::hex << randomValue; // convert to hexa and append to id_
    return ss.str();
}

// converts a string to a QColor object
QColor toQColor(const std::string &s)
{
    return QColor(QString::fromStdString(s));
}
