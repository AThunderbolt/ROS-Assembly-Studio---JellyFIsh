#pragma once

struct Face{
    int faceID;

    float width;
    float height;
    float studSpaceing;
    float GetArea() const{return width *height;}
};