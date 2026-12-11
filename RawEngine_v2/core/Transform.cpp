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
        const glm::vec3 rot = glm::eulerAngles(rotation);
        modelMatrix = glm::rotate(modelMatrix, rot.z, glm::vec3(0.0f, 0.0f, 1.0f));
        modelMatrix = glm::rotate(modelMatrix, rot.y, glm::vec3(0.0f, 1.0f, 0.0f));
        modelMatrix = glm::rotate(modelMatrix, rot.x, glm::vec3(1.0f, 0.0f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, scale);
        isDirty = false;
    }

    Transform::Transform(glm::vec3 position, glm::vec3 rotation  = glm::vec3(0.0f), glm::vec3 scale  = glm::vec3(1.0f))
    {
        this->position = position;
        this->rotation = glm::quat(glm::radians(rotation));
        this->scale = scale;
        RebuildModelMatrix();
    }

}
