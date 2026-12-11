#pragma once
#include <glm/fwd.hpp>
#include <glm/vec3.hpp>
#include <glm/ext/matrix_float4x4.hpp>

namespace core
{
    class Transform
    {
    private:
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 rotation = glm::vec3(0.0f);
        glm::vec3 scale = glm::vec3(1.0f);
        glm::mat4 modelMatrix = glm::mat4(1.0f);
        bool isDirty = true;

        void RebuildModelMatrix();

    public:
        Transform() {RebuildModelMatrix();}
        Transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

        const glm::vec3& GetPosition() const {return position; }
        const glm::vec3& GetRotation() const {return rotation; }
        const glm::vec3& GetScale() const {return scale; }

        void SetPosition(const glm::vec3& position) {this->position = position; isDirty = true; }
        void SetRotation(const glm::vec3& rotation) {this->rotation = rotation; isDirty = true; }
        void SetScale(const glm::vec3& scale) {this->scale = scale; isDirty = true; }

        void Translate(const glm::vec3& translation) {this->position += translation; isDirty = true; }
        void Rotate(const glm::vec3& rotation) {this->rotation += rotation; isDirty = true; }
        void Scale(const glm::vec3& scale) { this->scale += scale; isDirty = true; }

        glm::vec3 GetRight() {return glm::normalize(-glm::vec3(GetModelMatrix()[0])); }
        glm::vec3 GetUp() {return glm::normalize(-glm::vec3(GetModelMatrix()[1])); }
        glm::vec3 GetForward() {return glm::normalize(-glm::vec3(GetModelMatrix()[2])); } //no trailing const ([mutable]?)

        const glm::mat4& GetModelMatrix() {if (isDirty) RebuildModelMatrix(); return modelMatrix; }

    };


}


