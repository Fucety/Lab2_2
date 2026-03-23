#include "Game.h"
#include <chrono>

Game::Game() : Display(nullptr), Input(nullptr), device(nullptr), context(nullptr), swapChain(nullptr), rtv(nullptr) {}

Game::~Game() {
    for (auto c : Components) delete c;
    if (rtv) rtv->Release();
    if (swapChain) swapChain->Release();
    if (context) context->Release();
    if (device) device->Release();
    delete Input;
    delete Display;
}

void Game::Initialize() {
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Width = Display->ClientWidth;
    sd.BufferDesc.Height = Display->ClientHeight;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = Display->hWnd;
    sd.Windowed = true;
    sd.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
    sd.SampleDesc.Count = 1;

    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, D3D11_CREATE_DEVICE_DEBUG,
        nullptr, 0, D3D11_SDK_VERSION, &sd, &swapChain, &device, nullptr, &context);

    ID3D11Texture2D* backTex;
    swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backTex);
    device->CreateRenderTargetView(backTex, nullptr, &rtv);
    backTex->Release();

    Input = new InputDevice(this);

    for (auto comp : Components) comp->Initialize();
}

void Game::Update(float deltaTime) {
    for (auto comp : Components) comp->Update(deltaTime);
}

void Game::Draw() {
    float clearColor[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    context->ClearRenderTargetView(rtv, clearColor);
    context->OMSetRenderTargets(1, &rtv, nullptr);

    D3D11_VIEWPORT viewport = { 0.0f, 0.0f, (float)Display->ClientWidth, (float)Display->ClientHeight, 0.0f, 1.0f };
    context->RSSetViewports(1, &viewport);

    for (auto comp : Components) comp->Draw();

    swapChain->Present(1, 0);
}

void Game::Run() {
    auto prevTime = std::chrono::steady_clock::now();
    MSG msg = {};
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else {
            auto curTime = std::chrono::steady_clock::now();
            float deltaTime = std::chrono::duration_cast<std::chrono::microseconds>(curTime - prevTime).count() / 1000000.0f;
            prevTime = curTime;

            if (Input->IsKeyDown(Keys::Escape)) break;

            Update(deltaTime);
            Draw();
        }
    }
}