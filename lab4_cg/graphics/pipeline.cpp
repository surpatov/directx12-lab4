#include "Pipeline.h"

#include <Windows.h>
#include <d3dcompiler.h>

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "d3dcompiler.lib")

bool Pipeline::Initialize(ID3D12Device* device)
{
    if (!m_vertexShader.Compile(
        L"shaders/color.hlsl",
        "VS",
        "vs_5_1"))
    {
        return false;
    }

    if (!m_pixelShader.Compile(
        L"shaders/color.hlsl",
        "PS",
        "ps_5_1"))
    {
        return false;
    }

    if (!CreateRootSignature(device))
        return false;

    if (!CreatePipelineState(device))
        return false;

    return true;
}

bool Pipeline::CreateRootSignature(ID3D12Device* device)
{
    D3D12_ROOT_PARAMETER rootParameters[2] = {};

    rootParameters[0].ParameterType =
        D3D12_ROOT_PARAMETER_TYPE_CBV;
    rootParameters[0].Descriptor.ShaderRegister = 0;
    rootParameters[0].Descriptor.RegisterSpace = 0;
    rootParameters[0].ShaderVisibility =
        D3D12_SHADER_VISIBILITY_VERTEX;

    rootParameters[1].ParameterType =
        D3D12_ROOT_PARAMETER_TYPE_CBV;
    rootParameters[1].Descriptor.ShaderRegister = 1;
    rootParameters[1].Descriptor.RegisterSpace = 0;
    rootParameters[1].ShaderVisibility =
        D3D12_SHADER_VISIBILITY_PIXEL;

    D3D12_ROOT_SIGNATURE_DESC desc = {};

    desc.NumParameters = 2;
    desc.pParameters = rootParameters;

    desc.Flags =
        D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT;

    Microsoft::WRL::ComPtr<ID3DBlob> signature;
    Microsoft::WRL::ComPtr<ID3DBlob> errors;

    HRESULT hr = D3D12SerializeRootSignature(
        &desc,
        D3D_ROOT_SIGNATURE_VERSION_1,
        &signature,
        &errors
    );

    if (FAILED(hr))
    {
        if (errors)
        {
            OutputDebugStringA(
                static_cast<const char*>(errors->GetBufferPointer())
            );
        }

        return false;
    }

    hr = device->CreateRootSignature(
        0,
        signature->GetBufferPointer(),
        signature->GetBufferSize(),
        IID_PPV_ARGS(&m_rootSignature)
    );

    return SUCCEEDED(hr);
}

bool Pipeline::CreatePipelineState(ID3D12Device* device)
{
    D3D12_INPUT_ELEMENT_DESC inputElements[] =
    {
        {
            "POSITION", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 0,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "COLOR", 0,
            DXGI_FORMAT_R32G32B32A32_FLOAT,
            0, 12,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        },
        {
            "NORMAL", 0,
            DXGI_FORMAT_R32G32B32_FLOAT,
            0, 28,
            D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0
        }
    };

    D3D12_GRAPHICS_PIPELINE_STATE_DESC psoDesc = {};

    psoDesc.InputLayout.pInputElementDescs = inputElements;
    psoDesc.InputLayout.NumElements = _countof(inputElements);

    psoDesc.pRootSignature = m_rootSignature.Get();

    psoDesc.VS.pShaderBytecode =
        m_vertexShader.GetBytecode()->GetBufferPointer();

    psoDesc.VS.BytecodeLength =
        m_vertexShader.GetBytecode()->GetBufferSize();

    psoDesc.PS.pShaderBytecode =
        m_pixelShader.GetBytecode()->GetBufferPointer();

    psoDesc.PS.BytecodeLength =
        m_pixelShader.GetBytecode()->GetBufferSize();

    D3D12_RASTERIZER_DESC rasterizer = {};

    rasterizer.FillMode = D3D12_FILL_MODE_SOLID;

    rasterizer.CullMode = D3D12_CULL_MODE_BACK;

    rasterizer.FrontCounterClockwise = FALSE;
    rasterizer.DepthClipEnable = TRUE;

    psoDesc.RasterizerState = rasterizer;

    D3D12_BLEND_DESC blend = {};

    D3D12_RENDER_TARGET_BLEND_DESC rtBlend = {};

    rtBlend.BlendEnable = FALSE;
    rtBlend.LogicOpEnable = FALSE;

    rtBlend.SrcBlend = D3D12_BLEND_ONE;
    rtBlend.DestBlend = D3D12_BLEND_ZERO;
    rtBlend.BlendOp = D3D12_BLEND_OP_ADD;

    rtBlend.SrcBlendAlpha = D3D12_BLEND_ONE;
    rtBlend.DestBlendAlpha = D3D12_BLEND_ZERO;
    rtBlend.BlendOpAlpha = D3D12_BLEND_OP_ADD;

    rtBlend.LogicOp = D3D12_LOGIC_OP_NOOP;

    rtBlend.RenderTargetWriteMask =
        D3D12_COLOR_WRITE_ENABLE_ALL;

    for (UINT i = 0;
        i < D3D12_SIMULTANEOUS_RENDER_TARGET_COUNT;
        ++i)
    {
        blend.RenderTarget[i] = rtBlend;
    }

    psoDesc.BlendState = blend;

    D3D12_DEPTH_STENCIL_DESC depth = {};

    depth.DepthEnable = TRUE;
    depth.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
    depth.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
    depth.StencilEnable = FALSE;

    psoDesc.DepthStencilState = depth;

    psoDesc.SampleMask = UINT_MAX;

    psoDesc.PrimitiveTopologyType =
        D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

    psoDesc.NumRenderTargets = 1;

    psoDesc.RTVFormats[0] =
        DXGI_FORMAT_R8G8B8A8_UNORM;

    psoDesc.DSVFormat =
        DXGI_FORMAT_D24_UNORM_S8_UINT;

    psoDesc.SampleDesc.Count = 1;

    HRESULT hr = device->CreateGraphicsPipelineState(
        &psoDesc,
        IID_PPV_ARGS(&m_pipelineState)
    );

    return SUCCEEDED(hr);
}

ID3D12PipelineState* Pipeline::GetPSO() const
{
    return m_pipelineState.Get();
}

ID3D12RootSignature* Pipeline::GetRootSignature() const
{
    return m_rootSignature.Get();
}