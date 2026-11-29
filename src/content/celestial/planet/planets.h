#ifndef ACCURATE_SOLAR_SYSTEM_PLANETS_H
#define ACCURATE_SOLAR_SYSTEM_PLANETS_H

typedef struct Camera Camera;

void InitPlanets(Camera* camera);
void UpdatePlanets(float delta);
void DisposePlanets();

#endif //ACCURATE_SOLAR_SYSTEM_PLANETS_H
