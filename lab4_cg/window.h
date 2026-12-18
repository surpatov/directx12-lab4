#pragma once

#include <Windows.h>

#include "input/InputDevice.h"
#include <memory>

class Window
{
public:
    bool Create(HINSTANCE hInstance, const wchar_t* title,
        int width, int height);

    HWND GetHandle() const;

    ~Window();

private:
    static LRESULT CALLBACK WindowProc(
        HWND hwnd,
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

    LRESULT HandleMessage(
        UINT msg,
        WPARAM wParam,
        LPARAM lParam
    );

private:
    HWND m_hwnd = nullptr;

    std::unique_ptr<InputDevice> m_input;
};
