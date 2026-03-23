#pragma once
#include "../Engine/GameComponent.h"
#include <SimpleMath.h>
#include <DirectXCollision.h>

using namespace DirectX::SimpleMath;

struct TransformData {
    Vector2 offset;
    Vector2 scale;
};

class RectComponent : public GameComponent {
    ID3D11Buffer* vb = nullptr;
    ID3D11Buffer* ib = nullptr;
    ID3D11Buffer* cb = nullptr;
    ID3D11VertexShader* vs = nullptr;
    ID3D11PixelShader* ps = nullptr;
    ID3D11InputLayout* layout = nullptr;

public:
    Vector2 position;
    Vector2 scale;

    RectComponent(Game* g, Vector2 pos, Vector2 scl) : GameComponent(g), position(pos), scale(scl) {}
    ~RectComponent();

    void Initialize() override;
    void Update(float deltaTime) override {}
    void Draw() override;

    DirectX::BoundingBox GetHitbox(); 
};