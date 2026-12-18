#include <Windows.h>
#include "d3dapp.h"

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int)
{
    D3DApp app;

    if (!app.Initialize(hInstance))
    {
        MessageBoxW(
            nullptr,
            L"Failed to initialize application",
            L"Error",
            MB_OK | MB_ICONERROR
        );

        return -1;
    }

    return app.Run();
}