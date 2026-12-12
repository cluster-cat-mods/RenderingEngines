#include "Time.h"

#include <GLFW/glfw3.h>

namespace core
{
    void Time:: Update()
    {
        time = glfwGetTime();
        deltaTime = time - currentTime;
        currentTime = time;
    }
}
