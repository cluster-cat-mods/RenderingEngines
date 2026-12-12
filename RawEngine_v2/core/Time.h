#pragma once

namespace core
{
    class Time
    {
    private:
        static inline double time = 0.0f;
        static inline double currentTime = 0.0f;
        static inline float deltaTime = 0.0f;

    public:
        static void Update();

        static double GetTime() {return time; }
        static float GetDeltaTime() {return deltaTime; }

    };
}
