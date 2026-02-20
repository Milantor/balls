#include "main.hpp"

int main()
{
    // window init
    raylib::Window window(GetScreenWidth(), GetScreenHeight(), "raylib-cpp [core] example - basic window");
    raylib::Camera3D camera(raylib::Vector3{0.f, 0.f, -2.f}, raylib::Vector3{0.f, 1.f, 0.f}, raylib::Vector3{0.f, 1.f, 0.f}, 45.f, CAMERA_PERSPECTIVE);
    window.ToggleBorderless().SetTargetFPS(60);
    DisableCursor();

    // ecs init
    entt::registry Registry;
    CreateSphereEntities(Registry);

    // cycle
    while (!window.ShouldClose())
    {
        camera.Update(CAMERA_FIRST_PERSON);
        UpdateECS(Registry);
        UpdateDrawFrame(Registry, camera);
    }

    // bye-bye
    return 0;
}

// shit
void UpdateDrawFrame(entt::registry &registry, raylib::Camera3D &camera)
{
    BeginDrawing();
    ClearBackground(RAYWHITE);
    camera.BeginMode();
    auto view = registry.view<Position, SphereData, Enabled>();
    if (raylib::Keyboard::IsKeyDown(KEY_SPACE))
    {
        auto view = registry.view<Position, SphereData>();
        for (auto [entity, pos, data] : view.each())
        {
            registry.emplace_or_replace<Enabled>(entity);
        }
    }
    for (auto [entity, pos, data] : view.each())
    {
        float cole = (pos.position.z + 1.f) / 2.f - .1f;
        if (cole < 0.f)
            cole = 0.f;
        if (data.color == BLACK)
        {
            pos.position.DrawSphere(data.size, raylib::Color{raylib::Vector4{cole, cole, cole, 1.f}});
            continue;
        }
        pos.position.DrawSphere(data.size, data.color);
    }
    camera.EndMode();
    DrawFPS(10, 10);
    EndDrawing();
}

void CreateSphereEntities(entt::registry &registry)
{
    // big  b a l l
    auto entity = registry.create();
    registry.emplace<Enabled>(entity);
    registry.emplace<SphereData>(entity, .3f, YELLOW);
    registry.emplace<Position>(entity, raylib::Vector3{0.f, 1.f, 0.f});

    // small  b a l l s
    for (int i = 0; i < 200; i++)
    {
        entity = registry.create();
        registry.emplace<SphereData>(entity, .1f, BLACK);
        registry.emplace<Position>(entity, raylib::Vector3{0.f, 1.f, 1.f});
        registry.emplace<OrbitalMove>(entity, 0.f + 10.f * i, .02f, raylib::Vector3{0.f, 1.f, 0.f}, 0.f + 15.f * i, 0.0005f);
        if (i % 4 == 0)
            registry.emplace<Enabled>(entity);
    }
}

// Systems
void UpdateECS(entt::registry &registry)
{
    MoveOrbitals(registry);
}

void MoveOrbitals(entt::registry &registry)
{
    auto view = registry.view<Position, OrbitalMove>();
    for (auto [entity, pos, orb] : view.each())
    {
        orb.Angle += orb.AngularSpeed;
        orb.orbitAngle += orb.orbitAngularSpeed;
        raylib::Vector3 u{1.f, 0.f, 0.f};
        raylib::Vector3 v{0, cos(orb.orbitAngle), sin(orb.orbitAngle)};
        pos.position =
            raylib::Vector3{
                orb.targetPosition.x + cos(orb.Angle),
                orb.targetPosition.y + sin(orb.Angle) * sin(orb.orbitAngle),
                orb.targetPosition.z + sin(orb.Angle) * cos(orb.orbitAngle)};
    }
}