#pragma once
#include <unordered_map>
#include <future>
#include <mutex>
#include <vector>
#include <chrono>
#include <iostream>

#include "Texture.h"
#include "ThreadPool.h"
#include "stb_image/stb_image.h"

class TextureLibrary
{
private:
    ThreadPool& pool;
    std::unordered_map<std::string, Texture> textures;
    std::vector<std::future<PendingTexture>> pending;
    std::mutex mtx;

public:
    explicit TextureLibrary(ThreadPool& p);
    void load(const std::string& name, const std::string& path);
    void processUploads(); 
    Texture& get(const std::string& name);
    bool has(const std::string& name);
};
