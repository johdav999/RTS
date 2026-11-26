#include "logistics.hpp"

#include <algorithm>

namespace thawline {
namespace {

struct RouteDetails { double duration; int payout; };

RouteDetails details(Route route) {
    switch (route) {
    case Route::IceRoad: return {9.0, 100};
    case Route::Inland: return {14.0, 110};
    case Route::Channel: return {10.0, 220};
    }
    return {14.0, 110};
}

} // namespace

Phase Logistics::phase() const {
    if (elapsed_ < iceClosesAt) return Phase::Frozen;
    if (elapsed_ < channelOpensAt) return Phase::Breaking;
    return Phase::Open;
}

bool Logistics::routeAvailable(Route route) const {
    if (outcome_ != Outcome::Running) return false;
    switch (route) {
    case Route::IceRoad: return phase() == Phase::Frozen;
    case Route::Inland: return true;
    case Route::Channel: return phase() == Phase::Open && (hasBarge_ || credits_ >= bargeCost);
    }
    return false;
}

bool Logistics::selectRoute(Route route) {
    if (!routeAvailable(route)) return false;
    if (route_ == route) return true;
    if (route == Route::Channel && !hasBarge_) {
        credits_ -= bargeCost;
        hasBarge_ = true;
    }
    route_ = route;
    tripSeconds_ = 0;
    return true;
}

double Logistics::tripProgress() const {
    return tripSeconds_ / details(route_).duration;
}

void Logistics::advance(double seconds) {
    const double end = std::min(elapsed_ + seconds, deadline);
    while (elapsed_ < end && outcome_ == Outcome::Running) {
        const auto trip = details(route_);
        const double arrival = elapsed_ + trip.duration - tripSeconds_;
        const bool iceRoad = route_ == Route::IceRoad;
        const double next = std::min({end, arrival, iceRoad ? iceClosesAt : deadline});
        tripSeconds_ += next - elapsed_;
        elapsed_ = next;

        if (next == arrival) {
            credits_ += trip.payout;
            revenue_ += trip.payout;
            tripSeconds_ = 0;
            if (revenue_ >= goal) outcome_ = Outcome::Won;
        }
        if (iceRoad && next == iceClosesAt && outcome_ == Outcome::Running) {
            selectRoute(Route::Inland);
        }
        if (next == deadline && outcome_ == Outcome::Running) outcome_ = Outcome::Lost;
    }
}

} // namespace thawline
