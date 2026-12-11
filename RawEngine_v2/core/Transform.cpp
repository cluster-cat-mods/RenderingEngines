#include "Transform.h"

#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>
#include <cmath>
#include <iostream>
#include <ostream>

namespace core
{
    void Transform::RebuildModelMatrix()
    {
        modelMatrix = glm::mat4(1.0f);
        modelMatrix = glm::translate(modelMatrix, position);
        modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, scale);
        isDirty = false;
    }

    Transform::Transform(glm::vec3 position, glm::vec3 rotation  = glm::vec3(0.0f), glm::vec3 scale  = glm::vec3(1.0f))
    {
        this->position = position;
        this->rotation = rotation;
        this->scale = scale;
        RebuildModelMatrix();
    }

}
