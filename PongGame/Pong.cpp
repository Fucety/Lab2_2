#include "Pong.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

Pong::Pong() {
    p1 = new RectComponent(this, Vector2(-0.8f, 0.0f), Vector2(0.05f, 0.4f));
    p2 = new RectComponent(this, Vector2(0.8f, 0.0f), Vector2(0.05f, 0.4f));
    ball = new RectComponent(this, Vector2(0.0f, 0.0f), Vector2(0.05f, 0.05f));

    Components.push_back(p1);
    Components.push_back(p2);
    Components.push_back(ball);
}

void Pong::Initialize() {
    Game::Initialize();
    srand(static_cast<unsigned int>(time(nullptr)));
    ResetBall();
}

void Pong::ResetBall() {
    ball->position = Vector2::Zero;
    ballSpeed = 1.0f;

    float randomDirX = (rand() % 2 == 0) ? 1.0f : -1.0f;

    float randomDirY = ((rand() % 100) / 100.0f) - 0.5f;

    ballVel = Vector2(randomDirX, randomDirY);
    ballVel.Normalize();
}

void Pong::Update(float dt) {
    Game::Update(dt);

    float paddleSpeed = 1.5f * dt;
    if (Input->IsKeyDown(Keys::W) && p1->position.y < 0.8f) p1->position.y += paddleSpeed;
    if (Input->IsKeyDown(Keys::S) && p1->position.y > -0.8f) p1->position.y -= paddleSpeed;
    if (Input->IsKeyDown(Keys::Up) && p2->position.y < 0.8f) p2->position.y += paddleSpeed;
    if (Input->IsKeyDown(Keys::Down) && p2->position.y > -0.8f) p2->position.y -= paddleSpeed;

    ball->position += ballVel * ballSpeed * dt;

    if (ball->position.y >= 0.95f || ball->position.y <= -0.95f) {
        ballVel.y *= -1.0f;
    }

    auto ballBox = ball->GetHitbox();
    auto p1Box = p1->GetHitbox();
    auto p2Box = p2->GetHitbox();

    if (ballBox.Intersects(p1Box) && ballVel.x < 0.0f) {
        ballVel.x *= -1.0f;         
        ballSpeed += 0.2f;         

        float hitFactor = (ball->position.y - p1->position.y) / (p1->scale.y / 2.0f);
        ballVel.y = hitFactor * 0.8f;
        ballVel.Normalize();
    }

    else if (ballBox.Intersects(p2Box) && ballVel.x > 0.0f) {
        ballVel.x *= -1.0f;          
        ballSpeed += 0.2f;          

        float hitFactor = (ball->position.y - p2->position.y) / (p2->scale.y / 2.0f);
        ballVel.y = hitFactor * 0.8f;
        ballVel.Normalize();
    }

    if (ball->position.x < -1.0f) {
        score2++;
        std::cout << "Score -> P1: " << score1 << " | P2: " << score2 << "\n";
        ResetBall();
    }
    if (ball->position.x > 1.0f) {
        score1++;
        std::cout << "Score -> P1: " << score1 << " | P2: " << score2 << "\n";
        ResetBall();
    }
}