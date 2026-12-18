cbuffer ObjectConstants : register(b0)
{
    float4x4 gWorldViewProj;
    float4x4 gWorld;
};

cbuffer LightConstants : register(b1)
{
    float3 gCameraPosition;
    float gAmbientStrength;

    float3 gLightDirection;
    float gDiffuseStrength;

    float gSpecularStrength;
    float gShininess;
    float2 gLightPadding;
};

struct VertexInput
{
    float3 position : POSITION;
    float4 color : COLOR;
    float3 normal : NORMAL;
};

struct VertexOutput
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
    float3 worldPosition : TEXCOORD0;
    float3 worldNormal : TEXCOORD1;
};

VertexOutput VS(VertexInput input)
{
    VertexOutput output;

    float4 worldPosition = mul(
        float4(input.position, 1.0f),
        gWorld
    );

    output.position = mul(
        float4(input.position, 1.0f),
        gWorldViewProj
    );

    output.worldPosition = worldPosition.xyz;

    output.worldNormal = normalize(
        mul(
            float4(input.normal, 0.0f),
            gWorld
        ).xyz
    );

    output.color = input.color;

    return output;
}

float4 PS(VertexOutput input) : SV_TARGET
{
    float3 normal = normalize(input.worldNormal);

    float3 lightDirection = normalize(gLightDirection);

    float3 viewDirection = normalize(
        gCameraPosition - input.worldPosition
    );
    
    float3 ambient =
        input.color.rgb * gAmbientStrength;
    
    float diffuseFactor = max(
        dot(normal, lightDirection),
        0.0f
    );

    float3 diffuse =
        input.color.rgb *
        gDiffuseStrength *
        diffuseFactor;
    
    float3 reflectedDirection = reflect(
        -lightDirection,
        normal
    );

    float specularFactor = 0.0f;

    if (diffuseFactor > 0.0f)
    {
        specularFactor = pow(
            max(
                dot(reflectedDirection, viewDirection),
                0.0f
            ),
            gShininess
        );
    }

    float3 specular =
        float3(1.0f, 1.0f, 1.0f) *
        gSpecularStrength *
        specularFactor;
    
    float3 finalColor =
        ambient + diffuse + specular;

    finalColor = saturate(finalColor);

    return float4(finalColor, input.color.a);
}