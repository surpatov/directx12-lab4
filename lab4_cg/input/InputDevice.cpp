#include "InputDevice.h"

InputDevice::InputDevice(HWND hwnd)
    : m_hwnd(hwnd)
{
    RAWINPUTDEVICE devices[2] = {};

    devices[0].usUsagePage = 0x01;
    devices[0].usUsage = 0x02;
    devices[0].dwFlags = 0;
    devices[0].hwndTarget = m_hwnd;

    devices[1].usUsagePage = 0x01;
    devices[1].usUsage = 0x06;
    devices[1].dwFlags = 0;
    devices[1].hwndTarget = m_hwnd;

    if (!RegisterRawInputDevices(
        devices,
        2,
        sizeof(RAWINPUTDEVICE)))
    {
        OutputDebugStringW(
            L"Failed to register Raw Input devices.\n");
    }
}

void InputDevice::ProcessRawInput(HRAWINPUT rawInput)
{
    RAWINPUT raw = {};
    UINT size = sizeof(RAWINPUT);

    UINT result = GetRawInputData(
        rawInput,
        RID_INPUT,
        &raw,
        &size,
        sizeof(RAWINPUTHEADER)
    );

    if (result == static_cast<UINT>(-1))
        return;

    if (raw.header.dwType == RIM_TYPEKEYBOARD)
    {
        const RAWKEYBOARD& keyboard = raw.data.keyboard;

        OnKeyDown(
            keyboard.VKey,
            keyboard.Flags,
            keyboard.MakeCode
        );
    }
    else if (raw.header.dwType == RIM_TYPEMOUSE)
    {
        OnMouseMove(raw.data.mouse);
    }
}

void InputDevice::OnKeyDown(
    USHORT virtualKey,
    USHORT flags,
    USHORT makeCode)
{
    bool isReleased = (flags & RI_KEY_BREAK) != 0;

    Keys key = static_cast<Keys>(virtualKey);

    if (makeCode == 42)
        key = Keys::LeftShift;

    if (makeCode == 54)
        key = Keys::RightShift;

    if (isReleased)
    {
        RemovePressedKey(key);
    }
    else
    {
        AddPressedKey(key);
    }
}

void InputDevice::AddPressedKey(Keys key)
{
    m_keys.insert(key);
}

void InputDevice::RemovePressedKey(Keys key)
{
    m_keys.erase(key);
}

bool InputDevice::IsKeyDown(Keys key) const
{
    return m_keys.find(key) != m_keys.end();
}

void InputDevice::OnMouseMove(const RAWMOUSE& mouse)
{
    if (mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_DOWN)
        AddPressedKey(Keys::LeftButton);

    if (mouse.usButtonFlags & RI_MOUSE_LEFT_BUTTON_UP)
        RemovePressedKey(Keys::LeftButton);

    if (mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_DOWN)
        AddPressedKey(Keys::RightButton);

    if (mouse.usButtonFlags & RI_MOUSE_RIGHT_BUTTON_UP)
        RemovePressedKey(Keys::RightButton);

    if (mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_DOWN)
        AddPressedKey(Keys::MiddleButton);

    if (mouse.usButtonFlags & RI_MOUSE_MIDDLE_BUTTON_UP)
        RemovePressedKey(Keys::MiddleButton);

    POINT position{};

    if (GetCursorPos(&position))
    {
        ScreenToClient(m_hwnd, &position);
    }

    MouseMoveEventArgs args{};

    args.Position = position;
    args.Offset.x = mouse.lLastX;
    args.Offset.y = mouse.lLastY;

    if (mouse.usButtonFlags & RI_MOUSE_WHEEL)
    {
        args.WheelDelta =
            static_cast<SHORT>(mouse.usButtonData);
    }

    m_mousePosition = position;

    BroadcastMouseMove(args);
}

void InputDevice::SubscribeMouseMove(MouseMoveCallback callback)
{
    m_mouseMoveCallbacks.push_back(callback);
}

void InputDevice::BroadcastMouseMove(const MouseMoveEventArgs& args)
{
    for (const auto& callback : m_mouseMoveCallbacks)
    {
        if (callback)
        {
            callback(args);
        }
    }
}