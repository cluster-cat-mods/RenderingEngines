#pragma once
#include <iostream>
#include <GLFW/glfw3.h>
#include <functional>

namespace core
{
    class Input
    {
    private:
        static inline GLFWwindow* glfwWindow = nullptr;

        static inline bool keysHeld[GLFW_KEY_LAST + 1] = { false };
        static inline bool keysDown[GLFW_KEY_LAST + 1] = { false };
        static inline bool keysUp[GLFW_KEY_LAST + 1] = { false };
        //mouse input adding?

        static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);

    public:
        static void Init(GLFWwindow* window);
        static void Update();

        static bool GetKey(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysHeld[key]; }
        static bool GetKeyDown(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysDown[key]; }
        static bool GetKeyUp(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysUp[key]; }

    };


}


