#pragma once

#include <d3d12.h>
#include <wrl.h>
#include <cstring>

template<typename T>
class ConstantBuffer
{
public:
    bool Initialize(ID3D12Device* device)
    {
        m_alignedSize = (sizeof(T) + 255) & ~255;

        D3D12_HEAP_PROPERTIES heapProperties = {};
        heapProperties.Type = D3D12_HEAP_TYPE_UPLOAD;

        D3D12_RESOURCE_DESC resourceDesc = {};
        resourceDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
        resourceDesc.Width = m_alignedSize;
        resourceDesc.Height = 1;
        resourceDesc.DepthOrArraySize = 1;
        resourceDesc.MipLevels = 1;
        resourceDesc.SampleDesc.Count = 1;
        resourceDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

        HRESULT hr = device->CreateCommittedResource(
            &heapProperties,
            D3D12_HEAP_FLAG_NONE,
            &resourceDesc,
            D3D12_RESOURCE_STATE_GENERIC_READ,
            nullptr,
            IID_PPV_ARGS(&m_buffer)
        );

        if (FAILED(hr))
            return false;

        D3D12_RANGE readRange = { 0, 0 };

        hr = m_buffer->Map(
            0,
            &readRange,
            reinterpret_cast<void**>(&m_mappedData)
        );

        return SUCCEEDED(hr);
    }

    void Update(const T& data)
    {
        memcpy(m_mappedData, &data, sizeof(T));
    }

    D3D12_GPU_VIRTUAL_ADDRESS GetGPUAddress() const
    {
        return m_buffer->GetGPUVirtualAddress();
    }

private:
    Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;

    T* m_mappedData = nullptr;

    UINT64 m_alignedSize = 0;
};