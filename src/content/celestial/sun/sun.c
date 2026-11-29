#include "sun.h"

#include "../../camera/camera.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "../fetcher.h"
#include "../../../tools/program.h"

typedef struct Sun {
    Camera* camera;
    GLuint vao;
    GLuint program;
    GLint proj_loc;
    GLint view_loc;
    GLint view_pos_loc;
} Sun;

static Sun sun;

void InitSun(Camera* camera) {
    sun.camera = camera;

    glGenVertexArrays(1, &sun.vao);

    sun.program = CreateProgram(ASSETS_DIR "shaders/sun.vert", ASSETS_DIR "shaders/sun.frag");
    glUseProgram(sun.program);

    sun.proj_loc = glGetUniformLocation(sun.program, "uProj");
    sun.view_loc  = glGetUniformLocation(sun.program, "uView");
    sun.view_pos_loc = glGetUniformLocation(sun.program, "uViewPos");

    vec3 radii;
    FetchPlanetRadii("SUN", radii);
    float radius = (radii[0] + radii[1] + radii[2]) / 3.0f;
    glUniform1f(glGetUniformLocation(sun.program, "uRadius"), radius);

    glUniform1f(glGetUniformLocation(sun.program, "uBloom"), 200.0f);
}

void UpdateSun(float delta) {
    glBindVertexArray(sun.vao);
    glUseProgram(sun.program);

    glUniformMatrix4fv(sun.proj_loc, 1, GL_FALSE, (const float*) sun.camera->proj);
    glUniformMatrix4fv(sun.view_loc, 1, GL_FALSE, (const float*) sun.camera->view);
    glUniform3f(sun.view_pos_loc, sun.camera->pos[0], sun.camera->pos[1], sun.camera->pos[2]);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
}

void DisposeSun() {
    glDeleteProgram(sun.program);
    glDeleteVertexArrays(1, &sun.vao);
}