#include "scene.h"

#include "camera/camera.h"
#include "celestial/solar_system.h"

typedef struct Scene {
    GLFWwindow* window;
    Camera camera;
} Scene;

static Scene scene;

void InitScene(GLFWwindow* window) {
    scene.window = window;
    scene.camera = CreateCamera(60.0f, window);

    InitSolarSystem(&scene.camera);
}

void UpdateScene(float delta) {
    UpdateCamera(&scene.camera, delta);
    UpdateSolarSystem(delta);
}

void ResizeScene(int width, int height) {
    ResizeCamera(&scene.camera, width, height);
}

void CursorMovedScene([[maybe_unused]] float x_pos, [[maybe_unused]] float y_pos, float x_delta, float y_delta) {
    RotateCamera(&scene.camera, x_delta, y_delta);
}

void DisposeScene() {
    DisposeSolarSystem();
}
