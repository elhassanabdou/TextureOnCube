#pragma once
#include <GL/glew.h>
#include <iostream>
#include <string>
#include <vector>

struct PendingTexture
{
    std::string name;
    int width = 0;
    int height = 0;
    int channels = 0;
    std::vector<unsigned char> pixels;
};

class Texture
{
private:
    GLuint ID = 0;
    GLuint64 handle;
    int width = 0, height = 0, channels = 0;
public:
    Texture() = default;
    ~Texture();

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void upload(const unsigned char* data, int w, int h, int c);
    void bind(GLenum textureUnit = GL_TEXTURE0) const;

    GLuint getID() const { return ID; }
    int getWidth() const { return width; }
    int getHeight() const { return height; }
};