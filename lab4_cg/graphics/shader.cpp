#include "Shader.h"

#include <Windows.h>

#pragma comment(lib, "d3dcompiler.lib")

bool Shader::Compile(
    const std::wstring& filename,
    const std::string& entryPoint,
    const std::string& target)
{
    Microsoft::WRL::ComPtr<ID3DBlob> errors;

    HRESULT hr = D3DCompileFromFile(
        filename.c_str(),
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        entryPoint.c_str(),
        target.c_str(),
        D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
        0,
        &m_bytecode,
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

    return true;
}

ID3DBlob* Shader::GetBytecode() const
{
    return m_bytecode.Get();
}