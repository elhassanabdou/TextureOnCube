#pragma once
#include <iostream>
#include <string>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

class Window
{
private:
    GLFWwindow* window = nullptr;
    int width = 800;
    int height = 600;
    std::string title;

public:
    Window(int width_, int height_, const std::string& title_);
    ~Window();

    GLFWwindow* getCoreWindow() const;
    int getWidth() const;
    int getHeight() const;
    std::string getTitle() const;
    bool shouldClose() const;
    void beginDrawing(GLclampf r, GLclampf g, GLclampf b, GLclampf a) const;
    void endDrawing();
    void pollEvents() const;
};
