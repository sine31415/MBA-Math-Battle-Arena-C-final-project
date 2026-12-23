#pragma once
#include "GameEngine.h"
#include "AssetManager.h"

namespace MBA {

    ref class RenderCache abstract sealed
    {
    public:
        static System::Drawing::Bitmap^ floorBitmap = nullptr;
    };

    void RenderArena(
        System::Drawing::Graphics^ g,
        const GameEngine& engine,
        System::Drawing::Font^ font,
        AssetManager^ assets
    );

    void InitializeFloor(AssetManager^ assets);
    void ReleaseFloor();
}