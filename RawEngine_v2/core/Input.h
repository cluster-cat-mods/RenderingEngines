#pragma once
#include <iostream>
#include <GLFW/glfw3.h>
#include <functional>
#include <glm/vec2.hpp>

namespace core
{
    class Input
    {
    private:
        static inline GLFWwindow* glfwWindow = nullptr;

        static inline bool keysHeld[GLFW_KEY_LAST + 1] = { false };
        static inline bool keysDown[GLFW_KEY_LAST + 1] = { false };
        static inline bool keysUp[GLFW_KEY_LAST + 1] = { false };

        static inline bool mouseHeld[GLFW_MOUSE_BUTTON_LAST + 1] = { false };
        static inline bool mouseDown[GLFW_MOUSE_BUTTON_LAST + 1] = { false };
        static inline bool mouseUp[GLFW_MOUSE_BUTTON_LAST + 1] = { false };

        static inline glm::vec2 mousePosition = glm::vec2(0.0f);
        static inline glm::vec2 mousePositionDelta = glm::vec2(0.0f);
        static inline glm::vec2 mouseScroll = glm::vec2(0.0f);

        static void KeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
        static void MousePositionCallback(GLFWwindow* window, double xpos, double ypos);
        static void MouseScrollCallback(GLFWwindow* window, double xoffset, double yoffset);

        //add cursor hide and disable

    public:
        static void Init(GLFWwindow* window);
        static void Update();

        static bool GetKey(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysHeld[key]; }
        static bool GetKeyDown(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysDown[key]; }
        static bool GetKeyUp(int key) {if (key < 0 || key > GLFW_KEY_LAST) return false; return keysUp[key]; }

        static bool GetMouseButton(int button) {if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false; return mouseHeld[button]; }
        static bool GetMouseButtonDown(int button) {if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false; return mouseDown[button]; }
        static bool GetMouseButtonUp(int button) {if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) return false; return mouseUp[button]; }
        static const glm::vec2& GetMousePosition() {return mousePosition; }
        static const glm::vec2& GetMousePositionDelta() {return mousePositionDelta; }

        static bool GetMouseScroll() {return mouseScroll != glm::vec2(0.0f); }
        static bool GetMouseScrollX() {return mouseScroll.x != 0; }
        static bool GetMouseScrollLeft() {return mouseScroll.x < 0; }
        static bool GetMouseScrollRight() {return mouseScroll.x > 0; }
        static bool GetMouseScrollY() {return mouseScroll.y != 0; }
        static bool GetMouseScrollDown() {return mouseScroll.y < 0; }
        static bool GetMouseScrollUp() {return mouseScroll.y > 0; }
        static const glm::vec2& GetMouseScrollDelta() {return mouseScroll; }

        //add get onmove
        //add scroll enum
    };


}


