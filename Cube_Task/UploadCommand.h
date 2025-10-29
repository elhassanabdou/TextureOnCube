#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Vertex.h"

struct TextureData
{
    int width = 0;
    int height = 0;
    int channels = 0;
    std::vector<unsigned char> pixels;

    TextureData() = default;
    bool valid() const { return !pixels.empty() && width > 0 && height > 0; }
};

struct UploadCommand
{
    std::string name;
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;
    TextureData texture;

    UploadCommand() = default;

    UploadCommand(const std::string& name,
        const std::vector<Vertex>& vertices,
        const std::vector<uint32_t>& indices,
        const TextureData& texture = {})
        : name(name), vertices(vertices), indices(indices), texture(texture)
    {
    }
    UploadCommand(const UploadCommand& cmd)
        : name(cmd.name),
        vertices(cmd.vertices),
        indices(cmd.indices),
        texture(cmd.texture)
    {
    }

    UploadCommand(UploadCommand&&) noexcept = default;
    UploadCommand& operator=(UploadCommand&&) noexcept = default;
};
