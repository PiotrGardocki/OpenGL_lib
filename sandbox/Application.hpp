#pragma once
#include <vector>
#include <memory>
#include <list>
#include <functional>
#include <glm/glm.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "ShaderProgram.hpp"

#include "Texture.hpp"
#include "Cubemap.hpp"
#include "Mesh.hpp"
#include "Material.hpp"
#include "SceneObject.hpp"

#include "DirectionalLight.hpp"
#include "PointLight.hpp"

#include "Camera.hpp"
#include "SkyBox.hpp"

#include "Framebuffer.hpp"
#include "Renderbuffer.hpp"

#define SHADOW_MAP_SIZE 2048
#define MINIMAP_SIZE 400

class Application
{
public:
    Application(int windowWidth, int windowHeight, GLFWwindow *window);

    void run();
    void resizeWindow(int width, int height);
    void keyboard(int key, int scancode, int action, int mods);

private:
    void initFrameBuffers();
    void initScreenBuffer();
    void initShaders();
    void initSceneObjects();

    void drawScene();
    void drawSkyBox(const glm::mat4 &projection, const glm::mat4 &view);
    void drawPointLights(const glm::mat4 &projection, const glm::mat4 &view);
    void drawSceneObjects(ShaderProgram &sh, const glm::mat4 &projection,
                          const glm::mat4 &view, const glm::vec3 &viewPos,
                          const glm::mat4 &lightSpace);
    void drawMinimap();
    void drawImGui();
    void update(float dt);

private:
// General settings
    GLFWwindow *window;
    int windowWidth;
    int windowHeight;
    bool minimized = false;

    bool animationsEnabled = true;
    bool lightEnabled = true;

// Framebuffers
    std::vector<Texture> shadowMapTextureBuffers;
    std::vector<Framebuffer> shadowMapFrameBuffers;

    std::vector<Cubemap> shadowPointMapTextureBuffers;
    std::vector<Framebuffer> shadowPointMapFrameBuffers;

    std::unique_ptr<Texture> minimapTextureBuffer;
    std::unique_ptr<Renderbuffer> minimapDepthBuffer;
    std::unique_ptr<Framebuffer> minimapFrameBuffer;

    std::unique_ptr<Texture> screenTextureBuffer;
    std::unique_ptr<Renderbuffer> screenDepthBuffer;
    std::unique_ptr<Framebuffer> screenFrameBuffer;

// Shaders
    std::unique_ptr<ShaderProgram> skyBoxShader;
    std::unique_ptr<ShaderProgram> depthDirectShader;
    std::unique_ptr<ShaderProgram> depthPointShader;
    std::unique_ptr<ShaderProgram> lightShader;
    std::unique_ptr<ShaderProgram> noLightShader;
    std::unique_ptr<ShaderProgram> textureShader;

// Lights
    std::vector<DirectionalLight> directionalLights = {
        { glm::vec3(-1, -1, -1), glm::vec3(0.2), glm::vec3(0.4), glm::vec3(1) },
        // { glm::vec3(-1, -1, -1), glm::vec3(0.1, 0.2, 0), glm::vec3(0.1, 0.3, 0.1), glm::vec3(0.25, 0.4, 0.25) },
    };

    std::vector<PointLight> pointLights = {
        // { glm::vec3(5, -1, -1), glm::vec3(0.2, 0.2, 0), glm::vec3(1, 1, 0), glm::vec3(1, 1, 0), 1, 0.35, 0.44 },
        // { glm::vec3(10, 10, 0), glm::vec3(0.2, 0, 0), glm::vec3(1, 0, 0), glm::vec3(1, 0, 0), 1, 0.35, 0.44 },
        // { glm::vec3(-10, -10, 0), glm::vec3(0, 0, 0.2), glm::vec3(0, 0, 1), glm::vec3(0, 0, 1), 1, 0.35, 0.44 },
    };

    bool blinnPhongEnabled = false;

    Camera camera;

// Scene objects
    std::unique_ptr<Mesh> minimap;
    Mesh *boxMesh;

    std::list<Texture> textures;
    std::list<Material> materials;
    std::list<Mesh> meshes;
    std::list<std::unique_ptr<SceneObject>> sceneObjects;
    SceneObject *rootObject;

// Animations
    std::vector<std::function<void(float)>> animations;

// Sky boxes
    std::vector<SkyBox> skyBoxes;
    size_t chosenSkyBoxIdx = 0;
};
