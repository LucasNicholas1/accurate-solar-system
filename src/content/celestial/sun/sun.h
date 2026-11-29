#ifndef ACCURATE_SOLAR_SYSTEM_SUN_H
#define ACCURATE_SOLAR_SYSTEM_SUN_H

typedef struct Camera Camera;

void InitSun(Camera* camera);
void UpdateSun(float delta);
void DisposeSun();

#endif //ACCURATE_SOLAR_SYSTEM_SUN_H
