#pragma once
#include <glm/vec3.hpp>
#include <vector>

#include "Camera.h"
#include "Light.h"
#include "Model.h"

namespace core
{
    class Scene
    {
    private:
        std::string name =  "Scene";
        std::list<core::Model> models;
        std::list<Camera> cameras;
        std::list<core::Light> lights;

        core::Camera* activeCamera{};

        glm::vec4 ambientColor = glm::vec4(0.16f, 0.21f, 0.32f, 1.0f);
        float ambientIntensity = 0.1f;

        std::vector<GLuint> frameBufferShaderPrograms = {};
        std::vector<std::pair<std::string, std::string>> frameBufferShaderPaths = {};

        glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f);

    public:

        Scene() = default;

        const std::string& GetName() const {return name; }
        void SetName(const std::string& name) {this->name = name; }

        core::Model* Instantiate(core::Model);
        core::Camera* Instantiate(core::Camera);
        core::Light* Instantiate(core::Light);

        std::list<core::Model>* GetModels();
        std::list<core::Camera>* GetCameras();
        std::list<core::Light>* GetLights();

        void SetActiveCamera(core::Camera*);
        core::Camera* GetActiveCamera();

        const glm::vec4& GetAmbientColor() const {return ambientColor; }
        float GetAmbientIntensity() const {return ambientIntensity; }//ref not worth it?
        void SetAmbientColor(glm::vec4 ambientColor) {this->ambientColor = ambientColor; }
        void SetAmbientIntensity(float ambientIntensity) {this->ambientIntensity = ambientIntensity; }

        std::string readFileToString(const std::string &filePath);
        GLuint generateShader(const std::string &shaderPath, GLuint shaderType);

        GLuint CreateFrameBufferShaderProgram(int index);
        GLuint AddFrameBufferShaderProgram(std::string vertexShaderPath = "defaultAssets/shaders/framebuffer_default.vs", std::string fragmentShaderPath = "defaultAssets/shaders/framebuffer_default.fs");
        void RemoveFrameBufferShaderProgram(int index);
        void SetFrameBufferVertexShader(int index, std::string vertexShaderPath);
        void SetFrameBufferFragmentShader(int index, std::string fragmentShaderPath);
        std::vector<GLuint>* GetFrameBufferShaderPrograms();
        std::string GetFrameBufferVertexShaderPath(int index);
        std::string GetFrameBufferFragmentShaderPath(int index);

        glm::vec3 GetWorldUp();
        void SetWorldUp(glm::vec3);

    };
}

