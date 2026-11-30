#include "gl_platform.h"

#ifndef __EMSCRIPTEN__
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#endif
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Solar System", NULL, NULL);
    glfwMakeContextCurrent(window);
#ifndef __EMSCRIPTEN__
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
#else
    emscripten_glfw_make_canvas_resizable(window, "window", NULL); // canvas fills the page
#endif