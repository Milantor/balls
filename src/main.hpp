#include <string>

#include "raylib-cpp.hpp"
#include "entt/entt.hpp"
void UpdateDrawFrame(entt::registry &registry, raylib::Camera3D &camera);
void UpdateECS(entt::registry &registry);
void MoveOrbitals(entt::registry &registry);
void CreateSphereEntities(entt::registry &registry);

// Components
struct Enabled
{
};

struct Position
{
    raylib::Vector3 position;
};

struct SphereData
{
    float size;
    raylib::Color color;
};

struct OrbitalMove
{
    float Angle;
    float AngularSpeed;
    raylib::Vector3 targetPosition;
    float orbitAngle;
    float orbitAngularSpeed;
};