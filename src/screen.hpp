#ifndef ___SCREEN_HPP___
#define ___SCREEN_HPP___


/* NOTE:
 * aspect radio: 16 : 9
 * screen size: 144p
 * window size HD: 720p
 * window size 4K: 1440p
 * */

/*
 *
    extern inline const glm::ivec2 screenBaseSize = {640,360};    // basic
    extern inline const glm::ivec2 screenBaseSize = {512,288};    // basic
    extern inline const glm::ivec2 screenBaseSize = {256,144};    // basic
 * */


#include <glm/glm.hpp>

#define HI_DPI


#ifdef HI_DPI


    // extern inline const glm::ivec2 screenBaseSize = {2560,1440};    // basic

    extern inline const glm::ivec2 screenBaseSize = {256,144};    // basic
    // extern inline const glm::ivec2 screenBaseSize = {512,288};    // basic

    extern inline const int CELL_SIZE = 8;                        // cell size
    extern inline const glm::ivec2 windowSize = {2560,1440};                      // window size
    extern inline const int CELL_SCALE = (int)(windowSize.y / screenBaseSize.y);  // cell size scale for window size
    extern inline const int CELL_SCALED_SIZE = (int)CELL_SIZE * (int)CELL_SCALE;
#else

    extern inline const glm::ivec2 screenBaseSize = {512,288};    // basic
    extern inline const glm::ivec2 windowSize = {1280,720};                       // window size
    extern inline const int CELL_SCALE = (int)(windowSize.x / screenBaseSize.x);  // cell size scale for window size
    extern inline const int CELL_SCALED_SIZE = CELL_SIZE * CELL_SCALE;            // size to CELL_SIZE * CELL_SCALE
#endif



#endif
