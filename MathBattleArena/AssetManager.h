#pragma once

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace MBA {
    // Owns loaded images so they can be reused without repeatedly reading files.
    // Call ReleaseAll (or delete the manager) when the game is shutting down.
    public ref class AssetManager sealed
    {
    private:
        Dictionary<String^, Bitmap^>^ imageCache;

    public:
        AssetManager();
        ~AssetManager();
        !AssetManager();

        // Returns a cached bitmap, loading it on the first request.
        // Returns nullptr when the path is invalid or the image cannot be loaded.
        Bitmap^ GetImage(String^ path);

        // Disposes every cached bitmap and clears the cache.
        void ReleaseAll();

        property int CachedImageCount {
            int get() { return imageCache == nullptr ? 0 : imageCache->Count; }
        }
    };
}
