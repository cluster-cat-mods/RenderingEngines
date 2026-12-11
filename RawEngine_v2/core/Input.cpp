#include "Input.h"

namespace core
{
    void Input::KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
        // Ignore unrecognized keys (GLFW_KEY_UNKNOWN is -1, which would cause an out-of-bounds crash)
        if (key < 0 || key > GLFW_KEY_LAST) return;

        if (action == GLFW_PRESS) {
            keysHeld[key] = true;
            keysDown[key] = true;
        }
        else if (action == GLFW_RELEASE) {
            keysHeld[key] = false;
            keysUp[key] = true;
        }
    }

    void Input::Init(GLFWwindow* window)
    {
        glfwWindow = window;
        glfwSetKeyCallback(window, KeyCallback);
    }
    void Input::Update()
    {
        for (int i = 0; i < GLFW_KEY_LAST + 1; i++)
        {
            keysDown[i] = false;
            keysUp[i] = false;
        }

        glfwPollEvents();
    }

}

