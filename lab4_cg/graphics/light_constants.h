#pragma once

#include <DirectXMath.h>

struct LightConstants
{
    DirectX::XMFLOAT3 cameraPosition;
    float ambientStrength;

    DirectX::XMFLOAT3 lightDirection;
    float diffuseStrength;

    float specularStrength;
    float shininess;
    DirectX::XMFLOAT2 padding;
};
