#include "solar_system.h"

#include "fetcher.h"
#include "planet/planets.h"
#include "sun/sun.h"

void InitSolarSystem(Camera* camera) {
    InitFetcher();
    InitPlanets(camera);
    InitSun(camera);
}

void UpdateSolarSystem(float delta) {
    UpdatePlanets(delta);
    UpdateSun(delta);
}

void DisposeSolarSystem() {
    DisposeSun();
    DisposePlanets();
    DisposeFetcher();
}