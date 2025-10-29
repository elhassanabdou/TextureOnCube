#pragma once
#include <GL/glew.h>
#include <vector>
#include <iostream>

class Framebuffer
{
private:
    GLuint ID = 0;
    GLuint depthBuffer = 0;
    std::vector<GLuint> colorBuffers;
    int width = 0;
    int height = 0;

public:
    Framebuffer() = default;
    Framebuffer(int width, int height);
    ~Framebuffer();

    void create(int width, int height);
    void destroy();

    void attachColorTexture();
    void attachDepthTexture();

    void bind() const;
    void unbind() const;

    GLuint getID() const { return ID; }
    const std::vector<GLuint>& getColorBuffers() const;
    GLuint getDepthBuffer() const;
};
