#include "RectComponent.h"
#include "../Engine/Game.h"
#include <d3dcompiler.h>

#pragma comment(lib, "d3dcompiler.lib")

struct Vertex { Vector4 pos; Vector4 col; };

void RectComponent::Initialize() {

    Vertex points[4] = {
        { { 0.5f,  0.5f, 0.0f, 1.0f }, {1,1,1,1} },
        { { 0.5f, -0.5f, 0.0f, 1.0f }, {1,1,1,1} },
        { {-0.5f, -0.5f, 0.0f, 1.0f }, {1,1,1,1} },
        { {-0.5f,  0.5f, 0.0f, 1.0f }, {1,1,1,1} }
    };
    int indices[] = { 0, 1, 2, 2, 3, 0 };

    D3D11_BUFFER_DESC vbDesc = { sizeof(Vertex) * 4, D3D11_USAGE_DEFAULT, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0 };
    D3D11_SUBRESOURCE_DATA vbData = { points };
    game->device->CreateBuffer(&vbDesc, &vbData, &vb);

    D3D11_BUFFER_DESC ibDesc = { sizeof(int) * 6, D3D11_USAGE_DEFAULT, D3D11_BIND_INDEX_BUFFER, 0, 0, 0 };
    D3D11_SUBRESOURCE_DATA ibData = { indices };
    game->device->CreateBuffer(&ibDesc, &ibData, &ib);

    D3D11_BUFFER_DESC cbDesc = { sizeof(TransformData), D3D11_USAGE_DEFAULT, D3D11_BIND_CONSTANT_BUFFER, 0, 0, 0 };
    game->device->CreateBuffer(&cbDesc, nullptr, &cb);

    ID3DBlob* vsBlob, * psBlob;
    D3DCompileFromFile(L"Shaders/PongShader.hlsl", nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, &vsBlob, nullptr);
    D3DCompileFromFile(L"Shaders/PongShader.hlsl", nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, &psBlob, nullptr);

    game->device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &vs);
    game->device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &ps);

    D3D11_INPUT_ELEMENT_DESC ied[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0}
    };
    game->device->CreateInputLayout(ied, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &layout);
}

void RectComponent::Draw() {
    TransformData data = { position, scale };
    game->context->UpdateSubresource(cb, 0, nullptr, &data, 0, 0);

    UINT stride = sizeof(Vertex), offset = 0;
    game->context->IASetInputLayout(layout);
    game->context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    game->context->IASetVertexBuffers(0, 1, &vb, &stride, &offset);
    game->context->IASetIndexBuffer(ib, DXGI_FORMAT_R32_UINT, 0);
    game->context->VSSetConstantBuffers(0, 1, &cb);
    game->context->VSSetShader(vs, nullptr, 0);
    game->context->PSSetShader(ps, nullptr, 0);

    game->context->DrawIndexed(6, 0, 0);
}

DirectX::BoundingBox RectComponent::GetHitbox() {
    return DirectX::BoundingBox(
        DirectX::XMFLOAT3(position.x, position.y, 0.0f),
        DirectX::XMFLOAT3(scale.x / 2.0f, scale.y / 2.0f, 1.0f)
    );
}

RectComponent::~RectComponent() {}