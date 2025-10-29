#include "Window.h"

Window::Window(int width_, int height_, const std::string& title_)
    : width(width_), height(height_), title(title_)
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        glfwTerminate();
        return;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);

    window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);

    glfwSwapInterval(1);


    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
    {
        std::cerr << "Failed to initialize GLEW\n";
    }

    glEnable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

}

GLFWwindow* Window::getCoreWindow() const
{
    return window;
}

int Window::getWidth() const
{
    return width;
}

int Window::getHeight() const
{
    return height;
}

std::string Window::getTitle() const
{
    return title;
}

Window::~Window()
{
    if (window)
        glfwDestroyWindow(window);
    glfwTerminate();
}

bool Window::shouldClose() const
{
    return glfwWindowShouldClose(window);
}

void Window::pollEvents() const
{
    glfwPollEvents();
}

void Window::beginDrawing(GLclampf r, GLclampf g, GLclampf b, GLclampf a) const
{
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Window::endDrawing()
{
    glfwSwapBuffers(window);
}