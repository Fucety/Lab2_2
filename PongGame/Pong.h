#pragma once
#include "../Engine/Game.h"
#include "RectComponent.h"

class Pong : public Game {
    RectComponent* p1;
    RectComponent* p2;
    RectComponent* ball;

    Vector2 ballVel;
    float ballSpeed;
    int score1 = 0;
    int score2 = 0;

public:
    Pong();
    void Initialize() override;
    void Update(float deltaTime) override;
    void ResetBall();
};