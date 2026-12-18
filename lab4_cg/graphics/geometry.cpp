#include "geometry.h"

#include <cstring>
#include <cstdint>

bool Geometry::CreateBuffer(
    ID3D12Device* device,
    ID3D12GraphicsCommandList* commandList,
    const void* data,
    UINT size,
    D3D12_RESOURCE_STATES finalState,
    Microsoft::WRL::ComPtr<ID3D12Resource>& buffer,
    Microsoft::WRL::ComPtr<ID3D12Resource>& uploadBuffer)
{
    D3D12_HEAP_PROPERTIES defaultHeap = {};
    defaultHeap.Type = D3D12_HEAP_TYPE_DEFAULT;

    D3D12_RESOURCE_DESC bufferDesc = {};

    bufferDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
    bufferDesc.Width = size;
    bufferDesc.Height = 1;
    bufferDesc.DepthOrArraySize = 1;
    bufferDesc.MipLevels = 1;
    bufferDesc.SampleDesc.Count = 1;
    bufferDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

    HRESULT hr = device->CreateCommittedResource(
        &defaultHeap,
        D3D12_HEAP_FLAG_NONE,
        &bufferDesc,
        D3D12_RESOURCE_STATE_COPY_DEST,
        nullptr,
        IID_PPV_ARGS(&buffer)
    );

    if (FAILED(hr))
        return false;

    D3D12_HEAP_PROPERTIES uploadHeap = {};
    uploadHeap.Type = D3D12_HEAP_TYPE_UPLOAD;

    hr = device->CreateCommittedResource(
        &uploadHeap,
        D3D12_HEAP_FLAG_NONE,
        &bufferDesc,
        D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr,
        IID_PPV_ARGS(&uploadBuffer)
    );

    if (FAILED(hr))
        return false;

    void* mappedData = nullptr;

    D3D12_RANGE readRange = { 0, 0 };

    hr = uploadBuffer->Map(
        0,
        &readRange,
        &mappedData
    );

    if (FAILED(hr))
        return false;

    memcpy(mappedData, data, size);

    uploadBuffer->Unmap(0, nullptr);

    commandList->CopyBufferRegion(
        buffer.Get(),
        0,
        uploadBuffer.Get(),
        0,
        size
    );

    D3D12_RESOURCE_BARRIER barrier = {};

    barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;

    barrier.Transition.pResource = buffer.Get();

    barrier.Transition.StateBefore =
        D3D12_RESOURCE_STATE_COPY_DEST;

    barrier.Transition.StateAfter = finalState;

    barrier.Transition.Subresource =
        D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;

    commandList->ResourceBarrier(1, &barrier);

    return true;
}

bool Geometry::Initialize(
    ID3D12Device* device,
    ID3D12GraphicsCommandList* commandList)
{

    Vertex vertices[] =
    {
        // задн€€ грань
        {{-0.5f, -0.5f, -0.5f}, {1, 0, 0, 1}, { 0,  0, -1}},
        {{-0.5f,  0.5f, -0.5f}, {1, 0, 0, 1}, { 0,  0, -1}},
        {{ 0.5f,  0.5f, -0.5f}, {1, 0, 0, 1}, { 0,  0, -1}},
        {{ 0.5f, -0.5f, -0.5f}, {1, 0, 0, 1}, { 0,  0, -1}},

        // передн€€ грань
        {{-0.5f, -0.5f, 0.5f}, {0, 1, 0, 1}, { 0,  0,  1}},
        {{ 0.5f, -0.5f, 0.5f}, {0, 1, 0, 1}, { 0,  0,  1}},
        {{ 0.5f,  0.5f, 0.5f}, {0, 1, 0, 1}, { 0,  0,  1}},
        {{-0.5f,  0.5f, 0.5f}, {0, 1, 0, 1}, { 0,  0,  1}},

        // лева€ грань
        {{-0.5f, -0.5f, -0.5f}, {0, 0, 1, 1}, {-1,  0,  0}},
        {{-0.5f, -0.5f,  0.5f}, {0, 0, 1, 1}, {-1,  0,  0}},
        {{-0.5f,  0.5f,  0.5f}, {0, 0, 1, 1}, {-1,  0,  0}},
        {{-0.5f,  0.5f, -0.5f}, {0, 0, 1, 1}, {-1,  0,  0}},

        // права€ грань
        {{0.5f, -0.5f, -0.5f}, {1, 1, 0, 1}, { 1,  0,  0}},
        {{0.5f,  0.5f, -0.5f}, {1, 1, 0, 1}, { 1,  0,  0}},
        {{0.5f,  0.5f,  0.5f}, {1, 1, 0, 1}, { 1,  0,  0}},
        {{0.5f, -0.5f,  0.5f}, {1, 1, 0, 1}, { 1,  0,  0}},

        // верхн€€ грань
        {{-0.5f, 0.5f, -0.5f}, {1, 0, 1, 1}, { 0,  1,  0}},
        {{-0.5f, 0.5f,  0.5f}, {1, 0, 1, 1}, { 0,  1,  0}},
        {{ 0.5f, 0.5f,  0.5f}, {1, 0, 1, 1}, { 0,  1,  0}},
        {{ 0.5f, 0.5f, -0.5f}, {1, 0, 1, 1}, { 0,  1,  0}},

        // нижн€€ грань
        {{-0.5f, -0.5f, -0.5f}, {0, 1, 1, 1}, { 0, -1,  0}},
        {{ 0.5f, -0.5f, -0.5f}, {0, 1, 1, 1}, { 0, -1,  0}},
        {{ 0.5f, -0.5f,  0.5f}, {0, 1, 1, 1}, { 0, -1,  0}},
        {{-0.5f, -0.5f,  0.5f}, {0, 1, 1, 1}, { 0, -1,  0}}
    };

    uint16_t indices[] =
    {
        // задн€€ грань
        0, 1, 2,
        0, 2, 3,

        // передн€€ грань
        4, 5, 6,
        4, 6, 7,

        // лева€ грань
        8, 9, 10,
        8, 10, 11,

        // права€ грань
        12, 13, 14,
        12, 14, 15,

        // верхн€€ грань
        16, 17, 18,
        16, 18, 19,

        // нижн€€ грань
        20, 21, 22,
        20, 22, 23
    };

    UINT vertexBufferSize = sizeof(vertices);
    UINT indexBufferSize = sizeof(indices);

    m_indexCount = _countof(indices);

    if (!CreateBuffer(
        device,
        commandList,
        vertices,
        vertexBufferSize,
        D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER,
        m_vertexBuffer,
        m_vertexUploadBuffer))
    {
        return false;
    }

    if (!CreateBuffer(
        device,
        commandList,
        indices,
        indexBufferSize,
        D3D12_RESOURCE_STATE_INDEX_BUFFER,
        m_indexBuffer,
        m_indexUploadBuffer))
    {
        return false;
    }

    m_vertexBufferView.BufferLocation =
        m_vertexBuffer->GetGPUVirtualAddress();

    m_vertexBufferView.SizeInBytes = vertexBufferSize;
    m_vertexBufferView.StrideInBytes = sizeof(Vertex);

    m_indexBufferView.BufferLocation =
        m_indexBuffer->GetGPUVirtualAddress();

    m_indexBufferView.SizeInBytes = indexBufferSize;
    m_indexBufferView.Format = DXGI_FORMAT_R16_UINT;

    return true;
}

void Geometry::Bind(ID3D12GraphicsCommandList* commandList)
{
    commandList->IASetVertexBuffers(
        0,
        1,
        &m_vertexBufferView
    );

    commandList->IASetIndexBuffer(
        &m_indexBufferView
    );

    commandList->IASetPrimitiveTopology(
        D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST
    );
}

void Geometry::ReleaseUploadBuffers()
{
    m_vertexUploadBuffer.Reset();
    m_indexUploadBuffer.Reset();
}

UINT Geometry::GetIndexCount() const
{
    return m_indexCount;
}