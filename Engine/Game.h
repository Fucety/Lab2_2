#pragma once
#include <d3d11.h>
#include <vector>
#include "DisplayWin32.h"
#include "../Input/InputDevice.h"
#include "GameComponent.h"

class Game {
public:
    DisplayWin32* Display;
    InputDevice* Input;

    ID3D11Device* device;
    ID3D11DeviceContext* context;
    IDXGISwapChain* swapChain;
    ID3D11RenderTargetView* rtv;

    std::vector<GameComponent*> Components;

    Game();
    virtual ~Game();

    virtual void Initialize();
    void Run();

protected:
    virtual void Update(float deltaTime);
    virtual void Draw();
};