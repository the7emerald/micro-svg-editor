#include "graphicsObject.h"

#include "helperFunctions.h"

//parse the xml tag and initialize the variables
void GraphicsObject::init(std::string xml, int layer, ShapeType shapeType)
{   
    //initialize the variables
    parsedTransform->reset();
    this->shapeType = shapeType;
    this->layer = layer;

    //parse the xml tag
    removeEndline(xml);
    int i = 0;
    int start = 0;
    while (i < xml.size())
    {
        while (i < xml.size() && xml[i] == ' ')
            i++;
        start = i;
        while (i < xml.size() && xml[i] != '=' && xml[i] != ' ')
            i++;
        if (i == xml.size()) // no spaces for propValue:error
            break;
        std::string propName, propValue;
        propName = xml.substr(start, i - start);

        while (i < xml.size() && xml[i] == ' ')
            i++;
        i += 2;
        start = i;
        while (i < xml.size() && xml[i] != '"' && xml[i] != '\'')
            i++;
        propValue = xml.substr(start, i - start);
        i++;
        start = i;
        if (GraphicsObject::setPropValuePair(propName, propValue))
            continue;
        setPropValuePair(propName, propValue);
    }
    if (id == "Default")
        setId(generateRandomId()); //assign a unique id to each object
    setBoundingBox();   //set the bounding box according to the shape and style
}

//set the geenral shape prop values according to the xml tag
bool GraphicsObject::setPropValuePair(std::string propName, std::string propValue)
{
    if (propName == "id")
        setId(propValue);
    else if (propName == "style")
        setStyle(propValue);
    else if (propName == "fill")
        setFill(propValue);
    else if (propName == "stroke")
        setStroke(propValue);
    else if (propName == "stroke-width")
        setStrokeWidth(std::stold(propValue));
    else if (propName == "transform")
        setHeheTransform(propValue);
    else
        return false;
    return true;
}