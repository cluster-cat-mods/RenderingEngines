#include "Scene.h"

#include <fstream>
#include <iostream>
#include <sstream>

namespace core
{
    std::string Scene::readFileToString(const std::string &filePath)
    {
        std::ifstream fileStream(filePath, std::ios::in);
        if (!fileStream.is_open())
        {
            printf("Could not open file: %s\n", filePath.c_str());
            return "";
        }
        std::stringstream buffer;
        buffer << fileStream.rdbuf();
        return buffer.str();
    }

    GLuint Scene::generateShader(const std::string &shaderPath, GLuint shaderType)
    {
        printf("Loading shader: %s\n", shaderPath.c_str());
        const std::string shaderText = readFileToString(shaderPath);
        const GLuint shader = glCreateShader(shaderType);
        const char *s_str = shaderText.c_str();
        glShaderSource(shader, 1, &s_str, nullptr);
        glCompileShader(shader);
        GLint success = 0;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            char infoLog[512];
            glGetShaderInfoLog(shader, 512, NULL, infoLog);
            printf("Error! Shader issue [%s]: %s\n", shaderPath.c_str(), infoLog);
        }
        return shader;
    }

    std::string Scene::GetName()
    {
        return name;
    }
    void Scene::SetName(std::string name)
    {
        this->name = name;
    }

    core::Model* Scene::Instantiate(core::Model model)
    {
        this->models.push_back(model);
        return &models.back();
    }
    core::Camera* Scene::Instantiate(core::Camera camera)
    {
        this->cameras.push_back(camera);
        return &cameras.back();
    }
    core::Light* Scene::Instantiate(core::Light light)
    {
        this->lights.push_back(light);
        return &lights.back();
    }

    void Scene::SetActiveCamera(core::Camera* camera)
    {
        this->activeCamera = camera;
    }
    core::Camera* Scene::GetActiveCamera()
    {
        if (cameras.empty()) throw std::exception("No instantiated cameras");
        if (activeCamera == nullptr) throw std::exception("No active camera"); // error
        return activeCamera;
    }

    std::list<core::Model>* Scene::GetModels()
    {
        return &models;
    }
    std::list<core::Camera>* Scene::GetCameras()
    {
        return &cameras;
    }
    std::list<core::Light>* Scene::GetLights()
    {
        return &lights;
    }

    glm::vec4 Scene::GetAmbientColor()
    {
        return ambientColor;
    }
    float Scene::GetAmbientIntensity()
    {
        return ambientIntensity;
    }
    void Scene::SetAmbientColor(glm::vec4 ambientColor)
    {
        this->ambientColor = ambientColor;
    }
    void Scene::SetAmbientIntensity(float ambientIntensity)
    {
        this->ambientIntensity = ambientIntensity;
    }

    GLuint Scene::CreateFrameBufferShaderProgram(int index)
    {
        const GLuint frameBufferVertexShader = generateShader(frameBufferShaderPaths[index].first, GL_VERTEX_SHADER);
        const GLuint frameBufferFragmentShader = generateShader(frameBufferShaderPaths[index].second, GL_FRAGMENT_SHADER);

        int success;
        char infoLog[512];
        const unsigned int frameBufferShaderProgram = glCreateProgram();
        glAttachShader(frameBufferShaderProgram, frameBufferVertexShader);
        glAttachShader(frameBufferShaderProgram, frameBufferFragmentShader);
        glLinkProgram(frameBufferShaderProgram);
        glGetProgramiv(frameBufferShaderProgram, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(frameBufferShaderProgram, 512, NULL, infoLog);
            printf("Error! Making Shader Program: %s\n", infoLog);
        }

        glDeleteShader(frameBufferVertexShader);
        glDeleteShader(frameBufferFragmentShader);

        frameBufferShaderPrograms[index] = frameBufferShaderProgram;
        return frameBufferShaderProgram;
    }

    GLuint Scene::AddFrameBufferShaderProgram(std::string vertexShaderPath, std::string fragmentShaderPath)
    {
        std::cout << vertexShaderPath << std::endl;
        std::cout << fragmentShaderPath << std::endl;
        frameBufferShaderPaths.push_back(std::pair(vertexShaderPath, fragmentShaderPath));
        frameBufferShaderPrograms.push_back(0);
        CreateFrameBufferShaderProgram(frameBufferShaderPaths.size() - 1);
        return frameBufferShaderPrograms.back();
    }

    void Scene::RemoveFrameBufferShaderProgram(int index)
    {
        printf("fbsp length pre remove: %llu\n", frameBufferShaderPrograms.size());
        frameBufferShaderPrograms.erase(frameBufferShaderPrograms.begin() + index);
        frameBufferShaderPaths.erase(frameBufferShaderPaths.begin() + index);
        printf("fbsp length post remove: %llu\n", frameBufferShaderPrograms.size());
    }
    void Scene::SetFrameBufferVertexShader(int index, std::string vertexShaderPath)
    {
        frameBufferShaderPaths[index].first = vertexShaderPath;
        CreateFrameBufferShaderProgram(index);
    }
    void Scene::SetFrameBufferFragmentShader(int index, std::string fragmentShaderPath)
    {
        printf("fbsp length pre set: %llu\n", frameBufferShaderPrograms.size());
        frameBufferShaderPaths[index].second = fragmentShaderPath;
        CreateFrameBufferShaderProgram(index);
        printf("fbsp length post set: %llu\n", frameBufferShaderPrograms.size());
    }
    std::vector<GLuint>* Scene::GetFrameBufferShaderPrograms()
    {
        return &frameBufferShaderPrograms;
    }
    std::string Scene::GetFrameBufferVertexShaderPath(int index)
    {
        return frameBufferShaderPaths[index].first;
    }
    std::string Scene::GetFrameBufferFragmentShaderPath(int index)
    {
        return frameBufferShaderPaths[index].second;
    }

    glm::vec3 Scene::GetWorldUp()
    {
        return worldUp;
    }
    void Scene::SetWorldUp(glm::vec3 worldUp)
    {
        this->worldUp = worldUp;
    }



}
