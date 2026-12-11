#include "Input.h"

namespace core
{
    void Input::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        if (key < 0 || key > GLFW_KEY_LAST) return;

        if (action == GLFW_PRESS)
        {
            keysHeld[key] = true;
            keysDown[key] = true;
        }
        else if (action == GLFW_RELEASE)
        {
            keysHeld[key] = false;
            keysUp[key] = true;
        }
    }

    void Input::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
    {
        if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return;

        if (action == GLFW_PRESS)
        {
            mouseHeld[button] = true;
            mouseDown[button] = true;
        }
        else if (action == GLFW_RELEASE)
        {
            mouseHeld[button] = false;
            mouseDown[button] = true;
        }
    }
    void Input::MouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset)
    {
        mouseScroll += glm::vec2(xoffset, yoffset);
    }

    void Input::MousePositionCallback(GLFWwindow* window, double xpos, double ypos)
    {
        mousePositionDelta = glm::vec2(xpos, ypos) - mousePosition;
        mousePosition = glm::vec2(xpos, ypos);
    }

    void Input::Init(GLFWwindow* window)
    {
        glfwWindow = window;

        glfwSetKeyCallback(window, KeyCallback);
        glfwSetMouseButtonCallback(window, MouseButtonCallback);
        glfwSetCursorPosCallback(window, MousePositionCallback);
        glfwSetScrollCallback(window, MouseScrollCallback);
    }
    void Input::Update()
    {
        for (int i = 0; i < GLFW_KEY_LAST + 1; i++)
        {
            keysDown[i] = false;
            keysUp[i] = false;
        }
        for (int i = 0; i < GLFW_MOUSE_BUTTON_LAST + 1; i++)
        {
            mouseDown[i] = false;
            mouseUp[i] = false;
        }

        mousePositionDelta = glm::vec2(0.0f);
        mouseScroll = glm::vec2(0.0f);

        glfwPollEvents();
    }

}

