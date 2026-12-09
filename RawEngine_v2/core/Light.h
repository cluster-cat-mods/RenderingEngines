#pragma once
#include "Object.h"

namespace core
{
    class Light : public Object
    {
    private:
        glm::vec4 color;
        float strength = 2.0f;
        //copy assignments?

    public:
        Light(Transform transform, glm::vec4 color, float strength = 1);
        ~Light() = default;

        glm::vec4 GetColor();
        void SetColor(glm::vec4 color);
        float GetStrength();
        void SetStrength(float strength);
    };
}
