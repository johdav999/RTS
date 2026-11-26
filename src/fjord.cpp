#include "fjord.hpp"

#include "engine/camera_component.hpp"
#include "engine/light_component.hpp"
#include "engine/mesh_component.hpp"

#include <array>
#include <cmath>

namespace thawline {
namespace {
using namespace engine;

constexpr Vec3 slate{.11f, .20f, .24f};
constexpr Vec3 rock{.18f, .26f, .32f};
constexpr Vec3 snow{.73f, .86f, .91f};
constexpr Vec3 ice{.46f, .75f, .79f};
constexpr Vec3 water{.03f, .16f, .24f};
constexpr Vec3 yellow{.97f, .50f, .12f};
constexpr Vec3 metal{.28f, .41f, .43f};
constexpr Vec3 red{.56f, .22f, .15f};

constexpr std::array iceRoute{Vec3{-10, .05f, -4}, Vec3{9, .05f, -4}};
constexpr std::array inlandRoute{Vec3{-10, .05f, -4}, Vec3{-10, .05f, 9},
                                 Vec3{9, .05f, 9}, Vec3{9, .05f, -4}};
constexpr std::array channelRoute{Vec3{-4, -.30f, -10}, Vec3{0, -.30f, -7},
                                  Vec3{0, -.30f, -3}, Vec3{4, -.30f, 0}};

float length(Vec3 direction) { return std::sqrt(dot(direction, direction)); }

MeshComponent& box(Node& parent, const char* name, Vec3 position, Vec3 extent, Vec3 color) {
    auto& part = parent.addChild<MeshComponent>(name, Mesh::cube());
    part.transform.position = position;
    part.transform.scale = extent;
    part.color = color;
    return part;
}

void warehouse(Node& parent, Vec3 center, Vec3 color) {
    box(parent, "Workshop walls", center + Vec3{0, .8f, 0}, {3, 1.6f, 2.2f}, color);
    box(parent, "Workshop roof", center + Vec3{0, 1.67f, 0}, {3.16f, .16f, 2.36f}, snow);
    box(parent, "Loading door", center + Vec3{-1.53f, .52f, 0}, {.07f, 1, 1.16f}, slate);
    box(parent, "Strip windows", center + Vec3{0, 1.12f, 1.12f}, {1.8f, .23f, .04f}, yellow);
}

void crane(Node& parent, Vec3 center) {
    box(parent, "Crane pedestal", center + Vec3{0, .18f, 0}, {1.25f, .36f, 1.2f}, slate);
    box(parent, "Crane tower", center + Vec3{0, 1.42f, 0}, {.37f, 2.7f, .42f}, yellow);
    box(parent, "Crane boom", center + Vec3{-.85f, 2.72f, 0}, {2.65f, .22f, .29f}, yellow);
    box(parent, "Crane hoist", center + Vec3{-1.91f, 2.12f, 0}, {.045f, 1, .045f}, slate);
}

void poseAlong(Actor& vehicle, std::span<const Vec3> path, double progress) {
    float totalLength = 0;
    for (std::size_t i = 1; i < path.size(); ++i) totalLength += length(path[i] - path[i - 1]);

    float distance = static_cast<float>(progress) * totalLength;
    for (std::size_t i = 1; i < path.size(); ++i) {
        const Vec3 direction = path[i] - path[i - 1];
        const float segment = length(direction);
        if (distance <= segment || i + 1 == path.size()) {
            vehicle.transform.position = path[i - 1] + direction * (distance / segment);
            vehicle.transform.rotation.y = std::atan2(direction.x, direction.z);
            return;
        }
        distance -= segment;
    }
}

} // namespace

Fjord::Fjord() : Scene("Breakwater Fjord") {
    auto& camera = addChild<CameraComponent>("Operations camera");
    camera.transform.position = {10, 28, 29};
    camera.lookAt({0, 0, 0});
    camera.setOrthographic(32, .1f, 120);
    camera_ = camera.id();

    auto& sun = addChild<LightComponent>("Winter sun", LightType::Directional);
    sun.direction = {-.48f, -.82f, -.31f};
    sun.color = {1, .91f, .79f};
    sun.intensity = 2.15f;
    sun.shadow.enabled = true;
    sun.shadow.halfExtent = 25;
    sun.shadow.halfDepth = 35;

    auto& terrain = spawn("Fjord");
    box(terrain, "Deep water", {0, -.77f, 0}, {95, .53f, 95}, water);
    box(terrain, "West bedrock", {-13, -.64f, -.5f}, {17, 1.23f, 27}, slate);
    box(terrain, "East bedrock", {13, -.64f, -.5f}, {17, 1.23f, 27}, slate);
    box(terrain, "West snowfield", {-13.25f, -.18f, 0}, {16.32f, .36f, 25.7f}, snow);
    box(terrain, "East snowfield", {13.25f, -.18f, 0}, {16.32f, .36f, 25.7f}, snow);
    box(terrain, "North breakwater", {0, -.36f, 10.1f}, {15, .71f, 3.6f}, rock);
    box(terrain, "Inland road", {-.5f, .008f, 9}, {19.9f, .012f, 1.24f}, metal);
    box(terrain, "Western approach", {-10, .008f, 2.5f}, {1.26f, .012f, 14.22f}, metal);
    box(terrain, "Eastern approach", {9, .008f, 2.5f}, {1.26f, .012f, 14.22f}, metal);
    box(terrain, "West loading pad", {-7.75f, .008f, -4}, {5.4f, .012f, 2.05f}, rock);
    box(terrain, "East loading pad", {7, .008f, -4}, {5.05f, .012f, 2.05f}, rock);
    box(terrain, "West pier", {-5.6f, -.06f, -10}, {3.6f, .22f, 2.35f}, metal);
    box(terrain, "East pier", {5.6f, -.06f, 0}, {3.6f, .22f, 2.35f}, metal);

    for (int i = 0; i < 7; ++i) {
        const float x = 5.4f + 2.05f * static_cast<float>(i);
        const float z = -10.6f - static_cast<float>(i % 3);
        box(terrain, "Rock ridge", {x, .35f, z}, {1.8f, 1.04f, 1.4f}, rock);
        box(terrain, "Snow on ridge", {x, .84f, z}, {1.58f, .22f, 1.2f}, snow);
    }

    auto& port = spawn("Port facilities");
    warehouse(port, {-12, .02f, -6.8f}, metal);
    warehouse(port, {-15.7f, .02f, -7.3f}, metal);
    warehouse(port, {11.6f, .02f, -5.8f}, red);
    warehouse(port, {13, .02f, -.45f}, red);
    crane(port, {-5.4f, .05f, -10.8f});
    crane(port, {5.6f, .05f, .75f});
    box(port, "Power stack", {-13.8f, 1.42f, -8.7f}, {.52f, 2.8f, .52f}, slate);
    box(port, "Power stack paint", {-13.8f, 2.48f, -8.7f}, {.55f, .22f, .55f}, red);
    for (int i = 0; i < 4; ++i) {
        const float line = static_cast<float>(i);
        box(port, "Export container", {9.7f + line, .34f, -.1f}, {.72f, .62f, 1.62f}, i % 2 ? red : metal);
        box(port, "Imported steel", {-7.1f - line, .23f, -8.46f}, {.72f, .42f, 1.3f}, i % 2 ? red : metal);
    }

    crossing_ = &spawn("Winter crossing");
    box(*crossing_, "Reinforced ice", {0, -.36f, -4}, {11.1f, .22f, 2.7f}, ice);
    box(*crossing_, "Graded track", {0, -.22f, -4}, {11.1f, .065f, 1.58f}, snow);
    for (const float x : {-4.f, -2.f, 0.f, 2.f, 4.f}) {
        box(*crossing_, "Trail marker", {x, .07f, -5.05f}, {.064f, .58f, .064f}, yellow);
    }
    brokenIce_ = &spawn("Ice fragments");
    for (const float x : {-3.75f, -2.05f, 2.2f, 4.1f}) {
        auto& floe = box(*brokenIce_, "Broken floe", {x, -.43f, -4.4f + x * .2f},
                         {1.4f, .15f, 1.25f}, ice);
        floe.transform.rotation.y = x;
    }

    truck_ = &spawn("Freight truck");
    box(*truck_, "Chassis", {0, .21f, 0}, {.64f, .28f, 1.4f}, slate);
    box(*truck_, "Cab", {0, .48f, .48f}, {.61f, .48f, .48f}, yellow);
    box(*truck_, "Freight", {0, .44f, -.26f}, {.67f, .37f, .83f}, metal);

    barge_ = &spawn("Cargo barge");
    box(*barge_, "Hull", {0, .01f, 0}, {1.15f, .32f, 2.65f}, red);
    box(*barge_, "Deck", {0, .2f, 0}, {1.03f, .095f, 2.55f}, slate);
    box(*barge_, "Wheelhouse", {0, .46f, .84f}, {.78f, .53f, .61f}, yellow);
    box(*barge_, "Machinery cargo", {0, .38f, -.48f}, {.8f, .39f, 1.08f}, metal);
}

void Fjord::show(const Logistics& logistics) {
    crossing_->setEnabled(logistics.phase() == Phase::Frozen);
    brokenIce_->setEnabled(logistics.phase() != Phase::Frozen);
    truck_->setEnabled(logistics.route() != Route::Channel);
    barge_->setEnabled(logistics.route() == Route::Channel);
    const double progress = logistics.outcome() == Outcome::Won ? 1.0 : logistics.tripProgress();
    switch (logistics.route()) {
    case Route::IceRoad: poseAlong(*truck_, iceRoute, progress); break;
    case Route::Inland: poseAlong(*truck_, inlandRoute, progress); break;
    case Route::Channel: poseAlong(*barge_, channelRoute, progress); break;
    }
}

} // namespace thawline
