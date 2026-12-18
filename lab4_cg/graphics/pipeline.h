#pragma once

#include <d3d12.h>
#include <wrl.h>

#include "Shader.h"

class Pipeline
{
public:
    bool Initialize(ID3D12Device* device);

    ID3D12PipelineState* GetPSO() const;
    ID3D12RootSignature* GetRootSignature() const;

private:
    bool CreateRootSignature(ID3D12Device* device);
    bool CreatePipelineState(ID3D12Device* device);

private:
    Shader m_vertexShader;
    Shader m_pixelShader;

    Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
    Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pipelineState;
};