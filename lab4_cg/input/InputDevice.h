
#pragma once

#include <Windows.h>
#include <unordered_set>
#include <functional>
#include <vector>

#include "Keys.h"

class InputDevice
{
public:
    struct MouseMoveEventArgs
    {
        POINT Position{};
        POINT Offset{};
        int WheelDelta = 0;
    };

    using MouseMoveCallback =
        std::function<void(const MouseMoveEventArgs&)>;

public:
    InputDevice(HWND hwnd);
    ~InputDevice() = default;

    void AddPressedKey(Keys key);
    void RemovePressedKey(Keys key);
    bool IsKeyDown(Keys key) const;

    void SubscribeMouseMove(MouseMoveCallback callback);

    void ProcessRawInput(HRAWINPUT rawInput);

private:
    void OnKeyDown(USHORT virtualKey, USHORT flags, USHORT makeCode);
    void OnMouseMove(const RAWMOUSE& mouse);

    void BroadcastMouseMove(const MouseMoveEventArgs& args);

private:
    HWND m_hwnd = nullptr;

    std::unordered_set<Keys> m_keys;

    std::vector<MouseMoveCallback> m_mouseMoveCallbacks;

    POINT m_mousePosition{};
};
