#include "graphicsObject.h"

#include <sstream>

#include "helperFunctions.h"

//set the transform attribute of the object by parsing the string value of the attribute and applying the transformations to the object
void GraphicsObject::setShapeTransform(std::string propValue)
{
    int i = 0;
    int start = 0;
    int cnt = 0;
    std::string prop = "";
    while (i < propValue.size())
    {
        while (i < propValue.size() && (propValue[i] == ' ' || propValue[i] == '(' || propValue[i] == ',' || propValue[i] == ')'))
            i++;
        start = i;
        while (i < propValue.size() && propValue[i] != ' ' && propValue[i] != '(' && propValue[i] != ',' && propValue[i] != ')')
            i++;
        std::string attribute = propValue.substr(start, i - start);
        if (attribute == "translate" || attribute == "scale")
        {
            prop = attribute;
        }
        else if (isNumber(attribute))
        {
            if (prop == "translate")
            {
                if (cnt == 0)
                    parsedTransform->moveTranslate(std::stold(attribute), 0);
                if (cnt == 1)
                    parsedTransform->moveTranslate(0, std::stold(attribute));
                cnt++;
                if (cnt == 2)
                    cnt = 0;
            }
            else if (prop == "scale")
            {
                if (cnt == 0)
                    parsedTransform->moveScale(std::stold(attribute), 1);
                if (cnt == 1)
                    parsedTransform->moveScale(1, std::stold(attribute));
                cnt++;
                if (cnt == 2)
                    cnt = 0;
            }
        }
        else
            prop = "";
        i++;
        start = i;
        continue;
    }
}

//set the style attribute of the object by parsing the string value of the attribute and applying the styles to the object
void GraphicsObject::setStyle(std::string style)
{
    removeEndline(style);
    removeSpaces(style);
    std::string property;
    std::stringstream styleBuff(style);
    while (std::getline(styleBuff, property, ';'))
    {
        std::string propName, propValue;
        std::stringstream propBuff(property);
        std::getline(propBuff, propName, ':');
        std::getline(propBuff, propValue, ':');
        if (propName == "fill")
            setFill(propValue);
        if (propName == "stroke-width")
            setStrokeWidth(std::stold(propValue));
        if (propName == "stroke")
            setStroke(propValue);
    }
}