#pragma once

#include "engine/scene.hpp"
#include "logistics.hpp"

namespace thawline {

class Fjord final : public engine::Scene {
public:
    Fjord();
    engine::ComponentId camera() const { return camera_; }
    void show(const Logistics& logistics);

private:
    engine::ComponentId camera_;
    engine::Actor* crossing_ = nullptr;
    engine::Actor* brokenIce_ = nullptr;
    engine::Actor* truck_ = nullptr;
    engine::Actor* barge_ = nullptr;
};

} // namespace thawline
