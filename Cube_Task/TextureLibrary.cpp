#include "TextureLibrary.h"
#include <iostream>

TextureLibrary::TextureLibrary(ThreadPool& p)
    : pool(p)
{
}

void TextureLibrary::load(const std::string& name, const std::string& path)
{
    auto future = pool.enqueue<PendingTexture>([=]() {
        stbi_set_flip_vertically_on_load(true);

        int w, h, c;
        unsigned char* data = stbi_load(path.c_str(), &w, &h, &c, 0);
        if (!data)
            throw std::runtime_error("Failed to load texture: " + path);

        PendingTexture result;
        result.name = name;
        result.width = w;
        result.height = h;
        result.channels = c;
        result.pixels.assign(data, data + (w * h * c));
        stbi_image_free(data);

        std::cout << "Decoded texture: " << name
            << " (" << w << "x" << h << ", ch=" << c << ")\n";
        return result;
        });

    {
        std::lock_guard<std::mutex> lock(mtx);
        pending.push_back(std::move(future));
    }

    std::cout << "Scheduled texture load: " << name << "\n";
}

void TextureLibrary::processUploads()
{
    std::vector<std::future<PendingTexture>> ready;

    {
        std::lock_guard<std::mutex> lock(mtx);
        for (auto it = pending.begin(); it != pending.end(); )
        {
            if (it->wait_for(std::chrono::milliseconds(0)) == std::future_status::ready)
            {
                ready.push_back(std::move(*it));
                it = pending.erase(it);
            }
            else ++it;
        }
    }

    for (auto& f : ready)
    {
        try {
            PendingTexture texData = f.get();
            Texture tex;
            tex.upload(texData.pixels.data(), texData.width, texData.height, texData.channels);

            {
                std::lock_guard<std::mutex> lock(mtx);
                textures.emplace(texData.name, std::move(tex));
            }

            std::cout << "Uploaded texture: " << texData.name << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "Texture upload failed: " << e.what() << "\n";
        }
    }
}

Texture& TextureLibrary::get(const std::string& name)
{
    std::lock_guard<std::mutex> lock(mtx);
    return textures.at(name);
}

bool TextureLibrary::has(const std::string& name)
{
    std::lock_guard<std::mutex> lock(mtx);
    return textures.find(name) != textures.end();
}
