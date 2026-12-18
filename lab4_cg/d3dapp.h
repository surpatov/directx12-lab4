#pragma once

#include <Windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <d3d12sdklayers.h>
#include <DirectXMath.h>

#include "game_timer.h"
#include "window.h"

#include "graphics/geometry.h"
#include "graphics/pipeline.h"
#include "graphics/constant_buffer.h"
#include "graphics/object_constants.h"
#include "graphics/light_constants.h"

class D3DApp
{
    static const UINT SwapChainBufferCount = 2;
    static const UINT WindowWidth = 1280;
    static const UINT WindowHeight = 720;

public:
    bool Initialize(HINSTANCE hInstance);
    int Run();
    ~D3DApp();

protected:
    HINSTANCE m_hAppInst = nullptr;
    Window m_window;

    Microsoft::WRL::ComPtr<ID3D12Device> m_d3dDevice;
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> m_commandAllocator;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;
    Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;

    UINT64 m_fenceValue = 0;
    HANDLE m_fenceEvent = nullptr;

    Microsoft::WRL::ComPtr<IDXGISwapChain3> m_swapChain;
    Microsoft::WRL::ComPtr<ID3D12Resource> m_backBuffers[SwapChainBufferCount];

    UINT m_currentBackBuffer = 0;

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
    Microsoft::WRL::ComPtr<ID3D12Resource> m_depthStencilBuffer;

    Geometry m_geometry;
    Pipeline m_pipeline;

    ConstantBuffer<ObjectConstants> m_objectCB;
    ConstantBuffer<LightConstants> m_lightCB;

    GameTimer m_timer;

    bool InitDirect3D();

    bool CreateCommandQueue();
    bool CreateCommandAllocator();
    bool CreateCommandList();
    bool CreateFence();

    bool CreateSwapChain();
    bool CreateBackBuffers();

    bool CreateRTVHeap();
    bool CreateRTVs();

    bool CreateDepthStencilBuffer();

    UINT GetCurrentBackBufferIndex() const;
    ID3D12Resource* GetCurrentBackBuffer() const;
    D3D12_CPU_DESCRIPTOR_HANDLE GetCurrentBackBufferView() const;
    D3D12_CPU_DESCRIPTOR_HANDLE GetDepthStencilView() const;

    void TransitionResource(
        ID3D12Resource* resource,
        D3D12_RESOURCE_STATES beforeState,
        D3D12_RESOURCE_STATES afterState
    );

    bool ResetCommandList();
    void ExecuteCommandList();
    void FlushCommandQueue();
    void UpdateObjectConstants();
    void UpdateLightConstants();
    void ClearBackBuffer();
    void Present();
};