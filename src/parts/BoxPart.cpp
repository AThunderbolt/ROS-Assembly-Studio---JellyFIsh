#include "BoxPart.h"

float BoxPart::GetVolume() const{return length * width * height;}

int BoxPart::GetFaceCount() const{return 6;}

float BoxPart::GetFaceArea(int faceIndex) const{
    switch (faceIndex)
    {
        // Top and bottom
        case 0:
        case 1:
            return length * width;

        // Front and back
        case 2:
        case 3:
            return length * height;

        // Left and right
        case 4:
        case 5:
            return width * height;

        default:
            return 0.0f;
    }
}

std::string BoxPart::GetShapeName() const{ return "Box";}

float BoxPart::GetLength() const{return length;}

float BoxPart::GetWidth() const{return width;}

float BoxPart::GetHeight() const{return height;}

void BoxPart::SetLength(float value){
    if (value > 0.0f)
        length = value;
}

void BoxPart::SetWidth(float value){
    if (value > 0.0f)
        width = value;
}

void BoxPart::SetHeight(float value){
    if (value > 0.0f)
        height = value;
}