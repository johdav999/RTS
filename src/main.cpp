#include "fjord.hpp"
#include "engine/desktop.hpp"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string_view>

namespace {
using namespace engine;
using namespace thawline;
namespace fs = std::filesystem;

std::string secondsLeft(double target, double now) {
    return std::to_string(static_cast<int>(std::ceil(target - now))) + "s";
}

void updateText(TextLabel& widget, const std::string& value) {
    if (widget.text() != value) widget.setText(value);
}

class DispatchDesk {
public:
    DispatchDesk(GuiSystem& gui, Logistics& logistics) {
        auto& brief = gui.root().add<Panel>();
        brief.setAnchor(GuiAnchor::TopRight);
        brief.setPosition({20, 20});
        brief.setSize({481, 123});
        brief.style.background = {.027f, .063f, .085f, .96f};

        auto& title = brief.add<TextLabel>("THAW LINE  /  BREAKWATER FJORD");
        title.setPosition({14, 12});
        title.setSize({453, 22});
        title.style.foreground = {.51f, .85f, .83f, 1.f};
        auto& objective = brief.add<TextLabel>("Export machinery before the shipping window closes.");
        objective.setPosition({14, 38});
        objective.setSize({453, 22});
        ledger_ = &brief.add<TextLabel>();
        ledger_->setPosition({14, 65});
        ledger_->setSize({453, 22});
        forecast_ = &brief.add<TextLabel>();
        forecast_->setPosition({14, 91});
        forecast_->setSize({453, 22});
        forecast_->style.foreground = {1.f, .73f, .41f, 1.f};

        auto& dispatch = gui.root().add<Panel>();
        dispatch.setAnchor(GuiAnchor::BottomLeft);
        dispatch.setPosition({20, 20});
        dispatch.setSize({508, 84});
        dispatch.style.background = {.027f, .063f, .085f, .96f};

        cargo_ = &dispatch.add<TextLabel>();
        cargo_->setPosition({13, 9});
        cargo_->setSize({482, 22});
        ice_ = &routeButton(dispatch, "[I] Ice road", 12, 118, logistics, Route::IceRoad);
        inland_ = &routeButton(dispatch, "[L] Inland", 138, 108, logistics, Route::Inland);
        channel_ = &routeButton(dispatch, "[B] Barge 180 cr", 254, 145, logistics, Route::Channel);
        auto& reset = dispatch.add<Button>("[R] Retry");
        reset.setPosition({407, 39});
        reset.setSize({88, 31});
        reset.onClick([&logistics] { logistics = {}; });
    }

    void show(const Logistics& logistics) {
        updateText(*ledger_, "Exports " + std::to_string(logistics.revenue()) + " / " +
            std::to_string(Logistics::goal) + " cr    |    Balance " + std::to_string(logistics.credits()) + " cr");
        const double now = logistics.elapsed();
        switch (logistics.phase()) {
        case Phase::Frozen:
            updateText(*forecast_, "Ice road closes in " + secondsLeft(Logistics::iceClosesAt, now) +
                "  /  Channel opens in " + secondsLeft(Logistics::channelOpensAt, now));
            break;
        case Phase::Breaking:
            updateText(*forecast_, "Crossing closed  /  Channel opens in " + secondsLeft(Logistics::channelOpensAt, now));
            break;
        case Phase::Open:
            updateText(*forecast_, "Channel open  /  Shipping window " + secondsLeft(Logistics::deadline, now));
            break;
        }

        const char* route = "Ice road";
        if (logistics.route() == Route::Inland) route = "Inland road";
        if (logistics.route() == Route::Channel) route = "Barge channel";
        switch (logistics.outcome()) {
        case Outcome::Running:
            updateText(*cargo_, std::string(route) + "  /  Next shipment " +
                std::to_string(static_cast<int>(logistics.tripProgress() * 100)) + "%");
            break;
        case Outcome::Won: updateText(*cargo_, "Export target met  /  Press R to run it again"); break;
        case Outcome::Lost: updateText(*cargo_, "Shipping window closed  /  Press R to retry"); break;
        }
        ice_->setEnabled(logistics.routeAvailable(Route::IceRoad));
        inland_->setEnabled(logistics.routeAvailable(Route::Inland));
        channel_->setEnabled(logistics.routeAvailable(Route::Channel));
        const std::string label = logistics.hasBarge() ? "[B] Barge" : "[B] Barge 180 cr";
        if (channel_->text() != label) channel_->setText(label);
    }

private:
    static Button& routeButton(Panel& parent, const char* label, float x, float width,
                               Logistics& logistics, Route route) {
        auto& button = parent.add<Button>(label);
        button.setPosition({x, 39});
        button.setSize({width, 31});
        button.onClick([&logistics, route] { logistics.selectRoute(route); });
        return button;
    }

    TextLabel* ledger_ = nullptr;
    TextLabel* forecast_ = nullptr;
    TextLabel* cargo_ = nullptr;
    Button* ice_ = nullptr;
    Button* inland_ = nullptr;
    Button* channel_ = nullptr;
};

void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

void smoke(DesktopHost& host, Logistics& logistics, const ApplicationFrameCallbacks& frame,
           const fs::path& output) {
    fs::create_directories(output);
    const double end = host.nowSeconds() + 30;
    const auto step = [&] {
        require(host.nowSeconds() < end && host.step(frame), "Desktop smoke run timed out or closed");
        const auto diagnostics = host.diagnostics();
        if (!diagnostics.error.empty()) throw std::runtime_error(diagnostics.error);
    };
    const auto capture = [&](const char* filename) {
        const auto path = output / filename;
        host.captureFrame(path);
        do { step(); } while (host.capturePending());
        if (!host.captureError().empty()) throw std::runtime_error(host.captureError());
        require(fs::is_regular_file(path), "Desktop framebuffer capture was not saved");
    };

    do { step(); } while (host.diagnostics().presentedFrames < 2);
    require(host.backend() == DesktopBackend::Direct3D12, "Expected the direct D3D12 renderer");
    capture("frozen.ppm");
    require(!logistics.selectRoute(Route::Channel), "Channel opened ahead of the forecast");
    logistics.advance(Logistics::iceClosesAt);
    require(logistics.phase() == Phase::Breaking && logistics.route() == Route::Inland &&
        logistics.revenue() == 200, "Ice closure did not reroute the convoy");
    logistics.advance(Logistics::channelOpensAt - Logistics::iceClosesAt);
    require(logistics.selectRoute(Route::Channel) && logistics.credits() == 20,
        "Open channel did not commission the barge at the expected price");
    logistics.advance(4);
    capture("channel.ppm");
    logistics.advance(30);
    require(logistics.outcome() == Outcome::Won && logistics.revenue() == 860,
        "Barge exports did not meet the target");

    logistics = {};
    logistics.selectRoute(Route::Inland);
    logistics.advance(Logistics::deadline);
    require(logistics.outcome() == Outcome::Lost, "Deadline did not close the scenario");
    std::cout << "D3D12 renders, scheduled thaw, reroute, barge purchase, export win and deadline loss passed.\n";
}
} // namespace

int wmain(int argc, wchar_t** argv) try {
    fs::path evidence;
    if (argc == 3 && std::wstring_view(argv[1]) == L"--smoke") evidence = argv[2];
    else if (argc != 1) throw std::invalid_argument("Usage: thaw_line [--smoke output-directory]");

    Logistics logistics;
    DesktopSettings settings;
    settings.title = "Thaw Line | Breakwater Fjord";
    settings.width = 1200;
    settings.height = 760;
    settings.backend = DesktopBackend::Direct3D12;
    settings.hidden = !evidence.empty();
    settings.quality.msaaSamples = 4;
    DesktopHost host(settings);
    const auto font = readDesktopFile(host.baseDirectory() / "assets/fonts/NotoSans-Regular.ttf", 16 * 1024 * 1024);
    host.gui().setFont(GuiFont::loadTrustedTrueType(font, 17));

    auto content = std::make_unique<Fjord>();
    auto& fjord = *content;
    fjord.show(logistics);
    const auto scene = host.application().loadScene(std::move(content));
    const DesktopView view{fjord.camera(), std::array<float, 4>{.03f, .08f, .12f, 1}, false, false};
    host.setViews(scene, {&view, 1});
    DispatchDesk desk(host.gui(), logistics);
    host.setEventHandler([&](const DesktopEvent& event) {
        if (event.type != DesktopEventType::Control || !event.down || event.repeat || event.guiConsumed) return false;
        switch (event.control) {
        case DesktopControl::I: logistics.selectRoute(Route::IceRoad); return true;
        case DesktopControl::L: logistics.selectRoute(Route::Inland); return true;
        case DesktopControl::B: logistics.selectRoute(Route::Channel); return true;
        case DesktopControl::R: logistics = {}; return true;
        case DesktopControl::Escape: host.requestClose(); return true;
        default: return false;
        }
    });

    ApplicationFrameCallbacks frame;
    if (evidence.empty()) {
        frame.simulate = [&](Scene&, const ApplicationFrame& clocks) { logistics.advance(clocks.simulation.delta); };
    }
    frame.present = [&](Scene&, const ApplicationFrame&) {
        fjord.show(logistics);
        desk.show(logistics);
        const auto size = host.size();
        const float scale = std::clamp(std::min(size.width / 550.f, size.height / 390.f), .35f, 1.f);
        if (host.gui().scale() != scale) host.gui().setScale(scale);
    };
    host.application().start(scene);
    if (evidence.empty()) return host.run(frame);
    smoke(host, logistics, frame, evidence);
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
