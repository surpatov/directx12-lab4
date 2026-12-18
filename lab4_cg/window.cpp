#include "window.h"

bool Window::Create(
    HINSTANCE hInstance,
    const wchar_t* title,
    int width,
    int height) {
    const wchar_t* CLASS_NAME = L"DX12WindowClass";

    WNDCLASSEXW wc = {};
    
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);

    if (!RegisterClassExW(&wc))
    {
        if (GetLastError() != ERROR_CLASS_ALREADY_EXISTS)
            return false;
    }

    m_hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        title,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        width,
        height,
        nullptr,
        nullptr,
        hInstance,
        this
    );

    if (m_hwnd == nullptr) return false;

    m_input = std::make_unique<InputDevice>(m_hwnd);

    ShowWindow(m_hwnd, SW_SHOW);
    UpdateWindow(m_hwnd);

    return true;
}

HWND Window::GetHandle() const
{
    return m_hwnd;
}

LRESULT CALLBACK Window::WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam) {
    Window* window = nullptr;

    if (msg == WM_NCCREATE)
    {
        CREATESTRUCTW* createStruct =
            reinterpret_cast<CREATESTRUCTW*>(lParam);

        window = static_cast<Window*>(
            createStruct->lpCreateParams
            );

        SetWindowLongPtrW(
            hwnd,
            GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(window)
        );

        window->m_hwnd = hwnd;
    }
    else
    {
        window = reinterpret_cast<Window*>(
            GetWindowLongPtrW(hwnd, GWLP_USERDATA)
            );
    }

    if (window != nullptr)
    {
        return window->HandleMessage(msg, wParam, lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT Window::HandleMessage(
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
)
{
    switch (msg)
    {
    case WM_DESTROY:
    {
        m_hwnd = nullptr;
        PostQuitMessage(0);
        return 0;
    }
    case WM_INPUT:
    {
        if (m_input)
        {
            HRAWINPUT rawInput =
                reinterpret_cast<HRAWINPUT>(lParam);

            m_input->ProcessRawInput(rawInput);
        }

        return DefWindowProcW(m_hwnd, msg, wParam, lParam);
    }
    }

    return DefWindowProcW(m_hwnd, msg, wParam, lParam);
}

Window::~Window() = default;