#include "ObjectLayer.h"

ObjectLayer::ObjectLayer(int ObjectGroupID, std::string ObjectGroupName, int ID, std::string name, std::string type, float x, float y, float width, float height){
    this->ObjectGroupID = ObjectGroupID;
    this->ObjectGroupName = ObjectGroupName;
    this->ID = ID;
    this->name = name;
    this->type = type;
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
}

ObjectLayer::~ObjectLayer(){

}

std::string ObjectLayer:: getName(){
    return name;
}

std::string ObjectLayer:: getObjectGroupName(){
    return ObjectGroupName;
}

std::string ObjectLayer::getType(){
    return type;
}

int ObjectLayer::getID(){
    return ID;
}

int ObjectLayer::getObjectGroupID(){
    return ObjectGroupID;
}

float ObjectLayer::getX(){
    return x;
}

float ObjectLayer::getY(){
    return y;
}

float ObjectLayer::getWidth(){
    return width;
}

float ObjectLayer::getHeight(){
    return height;
}