#ifndef HELPER_HPP
#define HELPER_HPP

#include <random>



// random
    // std::random_device rd;
    const unsigned int kSeed = 12345u; // seed
    std::mt19937 gen(kSeed);
    // std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dice(0,100);

    // get random int in range is min <= max
    int GetRandomInt()
    {
        return dice(gen);
    }

    //
    // class Timer
    // {
    // private:
    //     float target = 0;
    //     float current = 0;
    //
    //     bool isTimeUp = false;
    //
    // public:
    //
    //     Timer()
    //     {
    //         target = 0.0f;
    //         // target = 0.04f;
    //     }
    //
    //     void Update()
    //     {
    //         if(isTimeUp == false)
    //         {
    //             current += GetFrameTime();
    //
    //             if(current > target)
    //             {
    //                 current = 0.0f;
    //                 isTimeUp = true;
    //             }
    //         }
    //     }
    //
    //     // if timeup ?
    //     bool getIsTimeUp()
    //     {
    //         return isTimeUp;
    //     }
    // };
    //     // physics
    //
    // // get mouse position in render texture
    // glm::vec2 GetMousePositionFromScreen()
    // {
    //     glm::ivec2 screenRadio  = screenBaseSize / windowSize; // get radio window to screen
    //
    //     // cancel out floatting point error
    //     glm::vec2 mouse = glm::vec2((float)ray::GetMouseX() * screenRadio.x,(float)ray::GetMouseY() * screenRadio.y);
    //     mouse.x = (int)(mouse.x);
    //     mouse.y = (int)(mouse.y);
    //
    //     return mouse;
    // }
    //
#endif
