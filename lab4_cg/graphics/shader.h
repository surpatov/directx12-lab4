#pragma once

#include <d3d12.h>
#include <d3dcompiler.h>
#include <wrl.h>

#include <string>

class Shader
{
public:
    bool Compile(
        const std::wstring& filename,
        const std::string& entryPoint,
        const std::string& target
    );

    ID3DBlob* GetBytecode() const;

private:
    Microsoft::WRL::ComPtr<ID3DBlob> m_bytecode;
};