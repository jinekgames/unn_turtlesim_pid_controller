#pragma once

constexpr const char* kBridgeChannel = "model/vehicle_blue/cmd_vel";

struct KeyState {
    bool w = false;
    bool a = false;
    bool s = false;
    bool d = false;
};

KeyState ReadKeyInput();
