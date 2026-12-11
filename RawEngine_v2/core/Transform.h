#pragma once
#include <glm/fwd.hpp>
#include <glm/vec3.hpp>
#include <glm/detail/type_quat.hpp>
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/gtc/quaternion.hpp>

namespace core
{
    class Transform
    {
    private:
        glm::vec3 position = glm::vec3(0.0f);
        glm::quat rotation = glm::quat(glm::vec3(0.0f));
        glm::vec3 scale = glm::vec3(1.0f);
        glm::mat4 modelMatrix = glm::mat4(1.0f);
        bool isDirty = true;

        void RebuildModelMatrix();

    public:
        Transform() {RebuildModelMatrix();}
        Transform(glm::vec3 position, glm::vec3 rotation, glm::vec3 scale);

        const glm::vec3& GetPosition() const {return position; }
        const glm::vec3& GetRotation() const {return glm::degrees(glm::eulerAngles(rotation)); }
        const glm::vec3& GetScale() const {return scale; }

        void SetPosition(const glm::vec3& position) {this->position = position; isDirty = true; }
        void SetRotation(const glm::vec3& rotation) {this->rotation = glm::quat(glm::radians(rotation)); isDirty = true; }
        void SetScale(const glm::vec3& scale) {this->scale = scale; isDirty = true; }

        void Translate(const glm::vec3& translation) {this->position += translation; isDirty = true; }
        void Rotate(const glm::vec3& rotation) {this->rotation = glm::normalize(glm::quat(glm::radians(rotation)) * this->rotation); isDirty = true; }
        void Scale(const glm::vec3& scale) { this->scale += scale; isDirty = true; }

        void TranslateLocal(const glm::vec3& translation)
        {
            Translate(GetRight() * translation.x +
            GetUp() * translation.y +
            GetForward() * translation.z);
        }
        void RotateLocal(const glm::vec3& rotation) {this->rotation = glm::normalize(this->rotation * glm::quat(glm::radians(rotation))); isDirty = true; }

        glm::vec3 GetRight() {return glm::normalize(glm::vec3(GetModelMatrix()[0])); }
        glm::vec3 GetUp() {return glm::normalize(glm::vec3(GetModelMatrix()[1])); }
        glm::vec3 GetForward() {return glm::normalize(-glm::vec3(GetModelMatrix()[2])); } //no trailing const ([mutable]?)

        const glm::mat4& GetModelMatrix() {if (isDirty) RebuildModelMatrix(); return modelMatrix; }

    };


}


