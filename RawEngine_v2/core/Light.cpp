#include "Light.h"

namespace core
{
    Light::Light(core::Transform transform, glm::vec4 color, float strength)
    {
        this->transform = transform;
        this->color = color;
        this->strength = strength;
    }

    glm::vec4 Light::GetColor()
    {
        return this->color;
    }
    void Light::SetColor(glm::vec4 color)
    {
        this->color = color;
    }

    float Light::GetStrength()
    {
        return this->strength;
    }
    void Light::SetStrength(float strength)
    {
        this->strength = strength;
    }

}