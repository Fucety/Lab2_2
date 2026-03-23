#pragma once
#include <d3d11.h>
#include <d3dcompiler.h>
#include <directxmath.h>
#include <DirectXCollision.h> // По совету преподавателя
#include "SimpleMath.h"
#include "InputDevice.h"
#include <vector>

using namespace DirectX::SimpleMath;

// 1. Базовый класс компонента
class GameComponent {
public:
    virtual ~GameComponent() {}
    virtual void Initialize(ID3D11Device* device) {}
    virtual void Update(float deltaTime) {}
    virtual void Draw(ID3D11DeviceContext* context) {}
};

// 2. Структура для Константного Буфера (строго 16 байт!)
struct TransformData {
    Vector2 offset;
    Vector2 scale;
};

// 3. Компонент Прямоугольника (Используется для ракеток и мяча)
class RectComponent : public GameComponent {
protected:
    ID3D11Buffer* vertexBuffer = nullptr;
    ID3D11Buffer* indexBuffer = nullptr;
    ID3D11Buffer* constantBuffer = nullptr;

    struct Vertex { DirectX::XMFLOAT4 pos; DirectX::XMFLOAT4 col; };

public:
    Vector2 position = Vector2::Zero;
    Vector2 scale = Vector2::One;
    DirectX::XMFLOAT4 color = { 1.0f, 1.0f, 1.0f, 1.0f };

    void Initialize(ID3D11Device* device) override {
        // Создаем квадрат 1x1 с центром в 0,0
        Vertex points[4] = {
            { { 0.5f,  0.5f, 0.0f, 1.0f }, color },
            { { 0.5f, -0.5f, 0.0f, 1.0f }, color },
            { {-0.5f, -0.5f, 0.0f, 1.0f }, color },
            { {-0.5f,  0.5f, 0.0f, 1.0f }, color }
        };
        int indices[] = { 0, 1, 2, 2, 3, 0 };

        // Настройки Vertex Buffer
        D3D11_BUFFER_DESC vbDesc = {};
        vbDesc.Usage = D3D11_USAGE_DEFAULT;
        vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        vbDesc.ByteWidth = sizeof(Vertex) * 4;
        D3D11_SUBRESOURCE_DATA vbData = { points };
        device->CreateBuffer(&vbDesc, &vbData, &vertexBuffer);

        // Настройки Index Buffer
        D3D11_BUFFER_DESC ibDesc = {};
        ibDesc.Usage = D3D11_USAGE_DEFAULT;
        ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibDesc.ByteWidth = sizeof(int) * 6;
        D3D11_SUBRESOURCE_DATA ibData = { indices };
        device->CreateBuffer(&ibDesc, &ibData, &indexBuffer);

        // Настройки Constant Buffer
        D3D11_BUFFER_DESC cbDesc = {};
        cbDesc.Usage = D3D11_USAGE_DEFAULT;
        cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbDesc.ByteWidth = sizeof(TransformData);
        device->CreateBuffer(&cbDesc, nullptr, &constantBuffer);
    }

    void Draw(ID3D11DeviceContext* context) override {
        // Обновляем константный буфер позицией и масштабом
        TransformData cbData = { position, scale };
        context->UpdateSubresource(constantBuffer, 0, nullptr, &cbData, 0, 0);

        UINT stride = sizeof(Vertex), offset = 0;
        context->IASetVertexBuffers(0, 1, &vertexBuffer, &stride, &offset);
        context->IASetIndexBuffer(indexBuffer, DXGI_FORMAT_R32_UINT, 0);
        context->VSSetConstantBuffers(0, 1, &constantBuffer);
        context->DrawIndexed(6, 0, 0);
    }

    // Вспомогательная функция для коллизий по совету препода
    DirectX::BoundingBox GetBoundingBox() {
        return DirectX::BoundingBox(
            DirectX::XMFLOAT3(position.x, position.y, 0.0f),
            DirectX::XMFLOAT3(scale.x / 2.0f, scale.y / 2.0f, 1.0f)
        );
    }
};