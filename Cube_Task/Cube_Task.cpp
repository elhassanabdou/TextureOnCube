#include "Window.h"
#include "ThreadPool.h"
#include "UploadCommand.h"
#include "Buffers.h"
#include "Texture.h"
#include "TextureLibrary.h"
#include "Shader.h"
#include "ShaderLibrary.h"
#include "Framebuffer.h"
#include "Camera.h"
#include "Transform.h"
#include "DirectionalLight.h"
#include "Material.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <future>
#include <iostream>

int main()
{
    Window window(1270, 800, "Cube with Framebuffer");

    ThreadPool pool(4);
    TextureLibrary textures(pool);
    ShaderLibrary shaders(pool);

    shaders.load("cube", "vertexShader.txt", "fragmentShader.txt");
    shaders.load("grayscale", "grayscaleVertexShaderSrc.txt", "grayscaleFragmentShaderSrc.txt");
    textures.load("crate", "../textures/bricks.png");

    Framebuffer FBO(1270, 800);
    FBO.attachColorTexture();
    FBO.attachDepthTexture();

    GLenum drawBuffers[] = { GL_COLOR_ATTACHMENT0 };
    glNamedFramebufferDrawBuffers(FBO.getID(), 1, drawBuffers);

    if (glCheckNamedFramebufferStatus(FBO.getID(), GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        std::cout << "Framebuffer incomplete!\n";
    else
        std::cout << "Framebuffer complete!\n";

   
    Material material;
    material.ambient = glm::vec3(0.1f, 0.1f, 0.1f);  
    material.diffuse = glm::vec3(0.0f, 1.0f, 0.0f);  
    material.specular = glm::vec3(1.0f, 1.0f, 1.0f);   
    material.shininess = 32.0f;                       

    DirectionalLight dirLights[2] = {
    {
        glm::vec3(-0.2f, -1.0f, -0.3f), 0.0f,           
        glm::vec3(0.2f, 0.2f, 0.2f),   0.0f,             
        glm::vec3(0.5f, 0.5f, 0.5f),   0.0f,             
        glm::vec3(1.0f, 1.0f, 1.0f),   0.0f             
    },
    {
        glm::vec3(0.3f, -1.0f, 0.2f),  0.0f,
        glm::vec3(0.1f, 0.1f, 0.1f),   0.0f,
        glm::vec3(0.3f, 0.3f, 0.4f),   0.0f,
        glm::vec3(0.8f, 0.8f, 1.0f),   0.0f
    }
    };


    GLuint dirLightBuffer;
    glCreateBuffers(1, &dirLightBuffer);

    glNamedBufferData(
        dirLightBuffer,
        sizeof(DirectionalLight) * 2,
        dirLights,
        GL_STATIC_DRAW 
    );

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, dirLightBuffer);


    GLuint materialBuffer;
    glCreateBuffers(1, &materialBuffer);

    glNamedBufferData(
        materialBuffer,
        sizeof(Material),
        &material,
        GL_STATIC_DRAW
    );

    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, materialBuffer);

    bool grayscale = true;

    std::future<UploadCommand> futureMesh
        = pool.enqueue<UploadCommand>([]() {
        std::vector<Vertex> vertices = {
            {{-0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}, {0.0f,  0.0f,  1.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}, {0.0f,  0.0f,  1.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}, {0.0f,  0.0f,  1.0f}},
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}, {0.0f,  0.0f,  1.0f}},

            {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}, {0.0f,  0.0f, -1.0f}},
            {{ 0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}, {0.0f,  0.0f, -1.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}, {0.0f,  0.0f, -1.0f}},
            {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}, {0.0f,  0.0f, -1.0f}},

            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}, {-1.0f,  0.0f,  0.0f}},
            {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f}, {-1.0f,  0.0f,  0.0f}},
            {{-0.5f,  0.5f,  0.5f}, {1.0f, 1.0f}, {-1.0f,  0.0f,  0.0f}},
            {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}, {-1.0f,  0.0f,  0.0f}},

            {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}, {1.0f,  0.0f,  0.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {0.0f, 0.0f}, {1.0f,  0.0f,  0.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {0.0f, 1.0f}, {1.0f,  0.0f,  0.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}, {1.0f,  0.0f,  0.0f}},

            {{-0.5f,  0.5f, -0.5f}, {0.0f, 1.0f}, {0.0f,  1.0f,  0.0f}},
            {{ 0.5f,  0.5f, -0.5f}, {1.0f, 1.0f}, {0.0f,  1.0f,  0.0f}},
            {{ 0.5f,  0.5f,  0.5f}, {1.0f, 0.0f}, {0.0f,  1.0f,  0.0f}},
            {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f}, {0.0f,  1.0f,  0.0f}},

            {{-0.5f, -0.5f, -0.5f}, {0.0f, 0.0f}, {0.0f, -1.0f,  0.0f}},
            {{ 0.5f, -0.5f, -0.5f}, {1.0f, 0.0f}, {0.0f, -1.0f,  0.0f}},
            {{ 0.5f, -0.5f,  0.5f}, {1.0f, 1.0f}, {0.0f, -1.0f,  0.0f}},
            {{-0.5f, -0.5f,  0.5f}, {0.0f, 1.0f}, {0.0f, -1.0f,  0.0f}},
        };


        std::vector<uint32_t> indices = {
            0, 1, 2, 2, 3, 0,
            4, 5, 6, 6, 7, 4,
            8, 9,10,10,11, 8,
            12,13,14,14,15,12,
            16,17,18,18,19,16,
            20,21,22,22,23,20
        };

        return UploadCommand("CubeMesh", std::move(vertices), std::move(indices));
        });

    UploadCommand command = futureMesh.get();
    Buffers buffer(command);

    float time = 0.0f;
    Transform transform;
    Camera camera;
    camera.setPos(glm::vec3(3.f, 3.f, 3.f));

    std::unordered_map<int, int> prevKeys;
    std::unordered_map<int, int> currKeys;

    while (!window.shouldClose())
    {
        window.pollEvents();

        currKeys[GLFW_KEY_Q] = glfwGetKey(window.getCoreWindow(), GLFW_KEY_Q);

        if (currKeys[GLFW_KEY_Q] == GLFW_PRESS && prevKeys[GLFW_KEY_Q] == GLFW_RELEASE)
        {
            grayscale = !grayscale;
        }

        prevKeys = currKeys;

        textures.processUploads();
        shaders.processUploads();
        camera.updateMatrices();

        FBO.bind();
        glEnable(GL_DEPTH_TEST);
        glClearColor(0.05f, 0.05f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (shaders.has("cube"))
        {
            Shader& shader = shaders.get("cube");
            shader.use();

            if (textures.has("crate"))
            {
                Texture& tex = textures.get("crate");
                tex.bind(GL_TEXTURE0);
                shader.set("texture1", 0);
            }

            time += 0.02f;
            transform.setRotation(glm::vec3(0.3f * time, 1.0f * time, 0.0f));

            shader.set("view", camera.getView());
            shader.set("projection", camera.getProj());
            shader.set("model", transform.getModelMatrix());

            buffer.bind();
            buffer.draw();
        }

        FBO.unbind();

        glDisable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT);

        if (shaders.has("grayscale"))
        {
            Shader& post = shaders.get("grayscale");
            post.use();
            post.set("grayscale", grayscale);
            GLuint colorTex = FBO.getColorBuffers()[0];
            glBindTextureUnit(0, colorTex);
            post.set("screenTexture", 0);

            glDrawArrays(GL_TRIANGLES, 0, 6);
        }

        window.endDrawing();
    }

    FBO.destroy();
    glDeleteBuffers(1, &materialBuffer);
    glDeleteBuffers(1, &dirLightBuffer);

    return 0;
}
