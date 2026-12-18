#include "d3dapp.h"

#include <DirectXMath.h>

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

using namespace DirectX;

bool D3DApp::Initialize(HINSTANCE hInstance)
{
    m_hAppInst = hInstance;

    if (!m_window.Create(
        m_hAppInst,
        L"DirectX 12 Cube",
        WindowWidth,
        WindowHeight))
    {
        return false;
    }

    if (!InitDirect3D())
    {
        return false;
    }

    return true;
}

int D3DApp::Run()
{
    MSG msg = {};

    m_timer.Reset();

    while (true)
    {
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
            {
                return static_cast<int>(msg.wParam);
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }

        m_timer.Tick();

        ClearBackBuffer();
    }
}

bool D3DApp::InitDirect3D()
{
    HRESULT hr;

#if defined(DEBUG) || defined(_DEBUG)

    Microsoft::WRL::ComPtr<ID3D12Debug> debugController;

    hr = D3D12GetDebugInterface(
        IID_PPV_ARGS(&debugController)
    );

    if (SUCCEEDED(hr))
    {
        debugController->EnableDebugLayer();
    }

#endif

    hr = D3D12CreateDevice(
        nullptr,
        D3D_FEATURE_LEVEL_12_0,
        IID_PPV_ARGS(&m_d3dDevice)
    );

    if (FAILED(hr))
    {
        return false;
    }

    if (!CreateCommandQueue())
        return false;

    if (!CreateCommandAllocator())
        return false;

    if (!CreateCommandList())
        return false;

    if (!CreateFence())
        return false;

    m_fenceEvent = CreateEvent(
        nullptr,
        FALSE,
        FALSE,
        nullptr
    );

    if (m_fenceEvent == nullptr)
    {
        return false;
    }

    if (!CreateSwapChain())
        return false;

    if (!CreateBackBuffers())
        return false;

    if (!CreateRTVHeap())
        return false;

    if (!CreateRTVs())
        return false;

    if (!CreateDepthStencilBuffer())
        return false;

    if (!m_pipeline.Initialize(m_d3dDevice.Get()))
    {
        return false;
    }

    if (!m_objectCB.Initialize(m_d3dDevice.Get()))
    {
        return false;
    }

    if (!m_lightCB.Initialize(m_d3dDevice.Get()))
    {
        return false;
    }

    UpdateObjectConstants();
    UpdateLightConstants();

    if (!ResetCommandList())
    {
        return false;
    }

    if (!m_geometry.Initialize(
        m_d3dDevice.Get(),
        m_commandList.Get()))
    {
        return false;
    }

    ExecuteCommandList();

    FlushCommandQueue();

    m_geometry.ReleaseUploadBuffers();

    return true;
}

bool D3DApp::CreateCommandQueue()
{
    D3D12_COMMAND_QUEUE_DESC queueDesc = {};

    queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
    queueDesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;
    queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
    queueDesc.NodeMask = 0;

    HRESULT hr = m_d3dDevice->CreateCommandQueue(
        &queueDesc,
        IID_PPV_ARGS(&m_commandQueue)
    );

    return SUCCEEDED(hr);
}

bool D3DApp::CreateCommandAllocator()
{
    HRESULT hr = m_d3dDevice->CreateCommandAllocator(
        D3D12_COMMAND_LIST_TYPE_DIRECT,
        IID_PPV_ARGS(&m_commandAllocator)
    );

    return SUCCEEDED(hr);
}

bool D3DApp::CreateCommandList()
{
    HRESULT hr = m_d3dDevice->CreateCommandList(
        0,
        D3D12_COMMAND_LIST_TYPE_DIRECT,
        m_commandAllocator.Get(),
        nullptr,
        IID_PPV_ARGS(&m_commandList)
    );

    if (FAILED(hr))
    {
        return false;
    }

    hr = m_commandList->Close();

    return SUCCEEDED(hr);
}

bool D3DApp::CreateFence()
{
    HRESULT hr = m_d3dDevice->CreateFence(
        0,
        D3D12_FENCE_FLAG_NONE,
        IID_PPV_ARGS(&m_fence)
    );

    return SUCCEEDED(hr);
}

bool D3DApp::CreateSwapChain()
{
    DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};

    swapChainDesc.Width = WindowWidth;
    swapChainDesc.Height = WindowHeight;
    swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferCount = SwapChainBufferCount;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    swapChainDesc.Flags = 0;

    Microsoft::WRL::ComPtr<IDXGIFactory4> dxgiFactory;

    HRESULT hr = CreateDXGIFactory1(
        IID_PPV_ARGS(&dxgiFactory)
    );

    if (FAILED(hr))
    {
        return false;
    }

    Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain;

    hr = dxgiFactory->CreateSwapChainForHwnd(
        m_commandQueue.Get(),
        m_window.GetHandle(),
        &swapChainDesc,
        nullptr,
        nullptr,
        &swapChain
    );

    if (FAILED(hr))
    {
        return false;
    }

    hr = swapChain.As(&m_swapChain);

    return SUCCEEDED(hr);
}

bool D3DApp::CreateBackBuffers()
{
    for (UINT i = 0; i < SwapChainBufferCount; ++i)
    {
        HRESULT hr = m_swapChain->GetBuffer(
            i,
            IID_PPV_ARGS(&m_backBuffers[i])
        );

        if (FAILED(hr))
        {
            return false;
        }
    }

    return true;
}

bool D3DApp::CreateRTVHeap()
{
    D3D12_DESCRIPTOR_HEAP_DESC desc = {};

    desc.NumDescriptors = SwapChainBufferCount;
    desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
    desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

    HRESULT hr = m_d3dDevice->CreateDescriptorHeap(
        &desc,
        IID_PPV_ARGS(&m_rtvHeap)
    );

    return SUCCEEDED(hr);
}

bool D3DApp::CreateRTVs()
{
    UINT descriptorSize =
        m_d3dDevice->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_RTV
        );

    D3D12_CPU_DESCRIPTOR_HANDLE handle =
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart();

    for (UINT i = 0; i < SwapChainBufferCount; ++i)
    {
        m_d3dDevice->CreateRenderTargetView(
            m_backBuffers[i].Get(),
            nullptr,
            handle
        );

        handle.ptr += descriptorSize;
    }

    return true;
}

bool D3DApp::CreateDepthStencilBuffer()
{
    D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};

    heapDesc.NumDescriptors = 1;
    heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
    heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

    HRESULT hr = m_d3dDevice->CreateDescriptorHeap(
        &heapDesc,
        IID_PPV_ARGS(&m_dsvHeap)
    );

    if (FAILED(hr))
    {
        return false;
    }

    D3D12_RESOURCE_DESC resourceDesc = {};

    resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    resourceDesc.Alignment = 0;
    resourceDesc.Width = WindowWidth;
    resourceDesc.Height = WindowHeight;
    resourceDesc.DepthOrArraySize = 1;
    resourceDesc.MipLevels = 1;
    resourceDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    resourceDesc.SampleDesc.Count = 1;
    resourceDesc.SampleDesc.Quality = 0;
    resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    resourceDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;

    D3D12_HEAP_PROPERTIES heapProperties = {};

    heapProperties.Type = D3D12_HEAP_TYPE_DEFAULT;

    D3D12_CLEAR_VALUE clearValue = {};

    clearValue.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    clearValue.DepthStencil.Depth = 1.0f;
    clearValue.DepthStencil.Stencil = 0;

    hr = m_d3dDevice->CreateCommittedResource(
        &heapProperties,
        D3D12_HEAP_FLAG_NONE,
        &resourceDesc,
        D3D12_RESOURCE_STATE_DEPTH_WRITE,
        &clearValue,
        IID_PPV_ARGS(&m_depthStencilBuffer)
    );

    if (FAILED(hr))
    {
        return false;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle =
        m_dsvHeap->GetCPUDescriptorHandleForHeapStart();

    m_d3dDevice->CreateDepthStencilView(
        m_depthStencilBuffer.Get(),
        nullptr,
        dsvHandle
    );

    return true;
}

UINT D3DApp::GetCurrentBackBufferIndex() const
{
    return m_swapChain->GetCurrentBackBufferIndex();
}

ID3D12Resource* D3DApp::GetCurrentBackBuffer() const
{
    return m_backBuffers[GetCurrentBackBufferIndex()].Get();
}

D3D12_CPU_DESCRIPTOR_HANDLE D3DApp::GetCurrentBackBufferView() const
{
    D3D12_CPU_DESCRIPTOR_HANDLE handle =
        m_rtvHeap->GetCPUDescriptorHandleForHeapStart();

    handle.ptr += GetCurrentBackBufferIndex() *
        m_d3dDevice->GetDescriptorHandleIncrementSize(
            D3D12_DESCRIPTOR_HEAP_TYPE_RTV
        );

    return handle;
}

D3D12_CPU_DESCRIPTOR_HANDLE D3DApp::GetDepthStencilView() const
{
    return m_dsvHeap->GetCPUDescriptorHandleForHeapStart();
}

void D3DApp::TransitionResource(
    ID3D12Resource* resource,
    D3D12_RESOURCE_STATES beforeState,
    D3D12_RESOURCE_STATES afterState)
{
    D3D12_RESOURCE_BARRIER barrier = {};

    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
    barrier.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;

    barrier.Transition.pResource = resource;
    barrier.Transition.StateBefore = beforeState;
    barrier.Transition.StateAfter = afterState;
    barrier.Transition.Subresource =
        D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    m_commandList->ResourceBarrier(1, &barrier);
}

bool D3DApp::ResetCommandList()
{
    HRESULT hr = m_commandAllocator->Reset();

    if (FAILED(hr))
    {
        return false;
    }

    hr = m_commandList->Reset(
        m_commandAllocator.Get(),
        nullptr
    );

    return SUCCEEDED(hr);
}

void D3DApp::ExecuteCommandList()
{
    m_commandList->Close();

    ID3D12CommandList* commandLists[] =
    {
        m_commandList.Get()
    };

    m_commandQueue->ExecuteCommandLists(
        _countof(commandLists),
        commandLists
    );
}

void D3DApp::FlushCommandQueue()
{
    ++m_fenceValue;

    HRESULT hr = m_commandQueue->Signal(
        m_fence.Get(),
        m_fenceValue
    );

    if (FAILED(hr))
    {
        return;
    }

    if (m_fence->GetCompletedValue() < m_fenceValue)
    {
        hr = m_fence->SetEventOnCompletion(
            m_fenceValue,
            m_fenceEvent
        );

        if (SUCCEEDED(hr))
        {
            WaitForSingleObject(m_fenceEvent, INFINITE);
        }
    }
}

void D3DApp::UpdateObjectConstants()
{
    XMMATRIX world = XMMatrixRotationRollPitchYaw(
        XMConvertToRadians(20.0f),
        XMConvertToRadians(35.0f),
        0.0f
    );

    XMVECTOR eyePosition = XMVectorSet(
        0.0f, 0.0f, -3.0f, 1.0f
    );

    XMVECTOR targetPosition = XMVectorSet(
        0.0f, 0.0f, 0.0f, 1.0f
    );

    XMVECTOR upDirection = XMVectorSet(
        0.0f, 1.0f, 0.0f, 0.0f
    );

    XMMATRIX view = XMMatrixLookAtLH(
        eyePosition,
        targetPosition,
        upDirection
    );

    XMMATRIX projection = XMMatrixPerspectiveFovLH(
        XM_PIDIV4,
        static_cast<float>(WindowWidth) / WindowHeight,
        0.1f,
        100.0f
    );

    XMMATRIX worldViewProjection =
        world * view * projection;

    ObjectConstants constants = {};

    XMStoreFloat4x4(
        &constants.worldViewProj,
        XMMatrixTranspose(worldViewProjection)
    );

    XMStoreFloat4x4(
        &constants.world,
        XMMatrixTranspose(world)
    );

    m_objectCB.Update(constants);
}

void D3DApp::UpdateLightConstants()
{
    LightConstants constants = {};

    constants.cameraPosition = XMFLOAT3(0.0f, 0.0f, -3.0f);
    constants.ambientStrength = 0.20f;

    constants.lightDirection = XMFLOAT3(-0.83f, 0.53f, -0.18f);
    constants.diffuseStrength = 0.70f;

    constants.specularStrength = 0.65f;
    constants.shininess = 48.0f;
    constants.padding = XMFLOAT2(0.0f, 0.0f);

    m_lightCB.Update(constants);
}

D3DApp::~D3DApp()
{
    if (m_commandQueue && m_fence && m_fenceEvent != nullptr)
    {
        FlushCommandQueue();
    }

    if (m_fenceEvent != nullptr)
    {
        CloseHandle(m_fenceEvent);
        m_fenceEvent = nullptr;
    }
}

void D3DApp::ClearBackBuffer()
{
    FlushCommandQueue();

    if (!ResetCommandList())
    {
        return;
    }

    TransitionResource(
        GetCurrentBackBuffer(),
        D3D12_RESOURCE_STATE_PRESENT,
        D3D12_RESOURCE_STATE_RENDER_TARGET
    );

    const float clearColor[] =
    {
        0.1f, 0.02f, 0.3f, 1.0f
    };

    D3D12_CPU_DESCRIPTOR_HANDLE rtv =
        GetCurrentBackBufferView();

    D3D12_CPU_DESCRIPTOR_HANDLE dsv =
        GetDepthStencilView();

    m_commandList->ClearRenderTargetView(
        rtv,
        clearColor,
        0,
        nullptr
    );

    m_commandList->ClearDepthStencilView(
        dsv,
        D3D12_CLEAR_FLAG_DEPTH | D3D12_CLEAR_FLAG_STENCIL,
        1.0f,
        0,
        0,
        nullptr
    );

    m_commandList->OMSetRenderTargets(
        1,
        &rtv,
        FALSE,
        &dsv
    );

    D3D12_VIEWPORT viewport = {};

    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    viewport.Width = static_cast<float>(WindowWidth);
    viewport.Height = static_cast<float>(WindowHeight);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;

    m_commandList->RSSetViewports(
        1,
        &viewport
    );

    D3D12_RECT scissorRect = {};

    scissorRect.left = 0;
    scissorRect.top = 0;
    scissorRect.right = WindowWidth;
    scissorRect.bottom = WindowHeight;

    m_commandList->RSSetScissorRects(
        1,
        &scissorRect
    );

    m_commandList->SetGraphicsRootSignature(
        m_pipeline.GetRootSignature()
    );

    m_commandList->SetPipelineState(
        m_pipeline.GetPSO()
    );

    m_commandList->SetGraphicsRootConstantBufferView(
        0,
        m_objectCB.GetGPUAddress()
    );

    m_commandList->SetGraphicsRootConstantBufferView(
        1,
        m_lightCB.GetGPUAddress()
    );

    m_geometry.Bind(m_commandList.Get());

    m_commandList->DrawIndexedInstanced(
        m_geometry.GetIndexCount(),
        1,
        0,
        0,
        0
    );

    TransitionResource(
        GetCurrentBackBuffer(),
        D3D12_RESOURCE_STATE_RENDER_TARGET,
        D3D12_RESOURCE_STATE_PRESENT
    );

    ExecuteCommandList();

    Present();
}

void D3DApp::Present()
{
    m_swapChain->Present(1, 0);
}