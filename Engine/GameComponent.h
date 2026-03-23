#pragma once
#include <d3d11.h>

class Game;

class GameComponent {
protected:
    Game* game;
public:
    GameComponent(Game* g) : game(g) {}
    virtual ~GameComponent() {}

    virtual void Initialize() = 0;
    virtual void Update(float deltaTime) = 0;
    virtual void Draw() = 0;
};