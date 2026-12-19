#pragma once

#include "Part.h"

class BoxPart : public Part{
    private:
        float length = 1.0f;
        float width = 1.0f;
        float height = 1.0f;
    public:
        float GetVolume() const override;
        int GetFaceCount() const override;
        float GetFaceArea(int faceIndex) const override;
        std::string GetShapeName() const override;
        float GetLength() const;
        float GetWidth() const;
        float GetHeight() const;
        void SetLength(float value);
        void SetWidth(float value);
        void SetHeight(float value);
};