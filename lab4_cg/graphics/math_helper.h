#pragma once

#include <DirectXMath.h>

using namespace DirectX;

class MathHelper
{
public:
    static XMMATRIX Identity()
    {
        return XMMatrixIdentity();
    }

    static XMMATRIX Rotation(float x, float y, float z)
    {
        return XMMatrixRotationRollPitchYaw(x, y, z);
    }

    static XMMATRIX Translation(float x, float y, float z)
    {
        return XMMatrixTranslation(x, y, z);
    }

    static XMMATRIX Perspective(
        float fov,
        float aspect,
        float nearZ,
        float farZ)
    {
        return XMMatrixPerspectiveFovLH(
            fov,
            aspect,
            nearZ,
            farZ
        );
    }

    static XMMATRIX LookAt(
        XMVECTOR position,
        XMVECTOR target,
        XMVECTOR up)
    {
        return XMMatrixLookAtLH(
            position,
            target,
            up
        );
    }
};