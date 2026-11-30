#ifndef ACCURATE_SOLAR_SYSTEM_GL_PLATFORM_H
#define ACCURATE_SOLAR_SYSTEM_GL_PLATFORM_H

#ifdef __EMSCRIPTEN__
    #define GLFW_INCLUDE_ES3
    #include <GLFW/glfw3.h>
    #include <GLFW/emscripten_glfw3.h>
    #include <emscripten.h>
#else
    #include <glad/glad.h>
    #include <GLFW/glfw3.h>
#endif

#endif //ACCURATE_SOLAR_SYSTEM_GL_PLATFORM_H
