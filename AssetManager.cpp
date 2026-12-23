#include "pch.h"
#include "AssetManager.h"

using namespace System::IO;

namespace MBA {
    AssetManager::AssetManager()
    {
        imageCache = gcnew Dictionary<String^, Bitmap^>(StringComparer::OrdinalIgnoreCase);
    }

    AssetManager::~AssetManager()
    {
        this->!AssetManager();
        GC::SuppressFinalize(this);
    }

    AssetManager::!AssetManager()
    {
        ReleaseAll();
    }

    Bitmap^ AssetManager::GetImage(String^ path)
    {
        if (String::IsNullOrWhiteSpace(path) || imageCache == nullptr)
            return nullptr;

        String^ key;
        try {
            key = Path::GetFullPath(path);
        }
        catch (Exception^) {
            return nullptr;
        }

        Bitmap^ cached = nullptr;
        if (imageCache->TryGetValue(key, cached))
            return cached;

        MemoryStream^ stream = nullptr;
        Image^ source = nullptr;
        Bitmap^ copy = nullptr;

        try {
            // Read into memory and clone the image so the original file is not locked.
            array<Byte>^ bytes = File::ReadAllBytes(key);
            stream = gcnew MemoryStream(bytes);
            source = Image::FromStream(stream);
            copy = gcnew Bitmap(source);
            imageCache->Add(key, copy);
        }
        catch (Exception^) {
            if (copy != nullptr) delete copy;
            if (source != nullptr) delete source;
            if (stream != nullptr) delete stream;
            return nullptr;
        }

        if (source != nullptr) delete source;
        if (stream != nullptr) delete stream;
        return copy;
    }

    void AssetManager::ReleaseAll()
    {
        if (imageCache == nullptr) return;

        for each (KeyValuePair<String^, Bitmap^> item in imageCache) {
            if (item.Value != nullptr)
                delete item.Value;
        }
        imageCache->Clear();
    }
}
