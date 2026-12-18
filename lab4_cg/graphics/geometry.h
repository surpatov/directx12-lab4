#pragma once

#include <d3d12.h>
#include <wrl.h>
#include <cstdint>

#include "vertex.h"

class Geometry
{
public:
    bool Initialize(
        ID3D12Device* device,
        ID3D12GraphicsCommandList* commandList
    );

    void Bind(ID3D12GraphicsCommandList* commandList);

    void ReleaseUploadBuffers();

    UINT GetIndexCount() const;

private:
    bool CreateBuffer(
        ID3D12Device* device,
        ID3D12GraphicsCommandList* commandList,
        const void* data,
        UINT size,
        D3D12_RESOURCE_STATES finalState,
        Microsoft::WRL::ComPtr<ID3D12Resource>& buffer,
        Microsoft::WRL::ComPtr<ID3D12Resource>& uploadBuffer
    );

private:
    Microsoft::WRL::ComPtr<ID3D12Resource> m_vertexBuffer;
    Microsoft::WRL::ComPtr<ID3D12Resource> m_indexBuffer;

    Microsoft::WRL::ComPtr<ID3D12Resource> m_vertexUploadBuffer;
    Microsoft::WRL::ComPtr<ID3D12Resource> m_indexUploadBuffer;

    D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView = {};
    D3D12_INDEX_BUFFER_VIEW m_indexBufferView = {};

    UINT m_indexCount = 0;
};