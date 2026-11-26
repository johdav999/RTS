#pragma once

namespace thawline {

enum class Route { IceRoad, Inland, Channel };
enum class Phase { Frozen, Breaking, Open };
enum class Outcome { Running, Won, Lost };

class Logistics {
public:
    static constexpr int goal = 700;
    static constexpr int bargeCost = 180;
    static constexpr double iceClosesAt = 25.0;
    static constexpr double channelOpensAt = 30.0;
    static constexpr double deadline = 72.0;

    void advance(double seconds);
    bool selectRoute(Route route);
    bool routeAvailable(Route route) const;

    double elapsed() const { return elapsed_; }
    double tripProgress() const;
    Phase phase() const;
    Route route() const { return route_; }
    Outcome outcome() const { return outcome_; }
    int credits() const { return credits_; }
    int revenue() const { return revenue_; }
    bool hasBarge() const { return hasBarge_; }

private:
    double elapsed_ = 0;
    double tripSeconds_ = 0;
    int credits_ = 0;
    int revenue_ = 0;
    Route route_ = Route::IceRoad;
    Outcome outcome_ = Outcome::Running;
    bool hasBarge_ = false;
};

} // namespace thawline
