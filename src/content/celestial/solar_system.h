#ifndef ACCURATE_SOLAR_SYSTEM_SOLAR_SYSTEM_HPP
#define ACCURATE_SOLAR_SYSTEM_SOLAR_SYSTEM_HPP

typedef struct Camera Camera;

void InitSolarSystem(Camera* camera);
void UpdateSolarSystem(float delta);
void DisposeSolarSystem();

#endif //ACCURATE_SOLAR_SYSTEM_SOLAR_SYSTEM_HPP
