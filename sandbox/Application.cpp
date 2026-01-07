#include "Application.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "square.hpp"
#include "box.hpp"

#include <iostream>
#include <chrono>

#define _USE_MATH_DEFINES
#include <math.h>

#include "MeshSceneObject.hpp"

#define FAR_PLANE 200.f

static float randomFloat(float min = -1.0f, float max = 1.0f)
{
    const float range = max - min;
    return ((float)rand()/(float)(RAND_MAX)) * range + min;
}

Application::Application(int windowWidth_, int windowHeight_, GLFWwindow *window_)
    : windowWidth(windowWidth_), windowHeight(windowHeight_), window(window_)
{
    initFrameBuffers();
    initShaders();
    initSceneObjects();

    camera.moveZ(-10);
}

void Application::run()
{
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    std::chrono::steady_clock::time_point beginSeconds = std::chrono::steady_clock::now();
    int frameCounter = 0;

    while (!glfwWindowShouldClose(window)) {
        frameCounter++;

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (!minimized) {
            drawScene();
            drawImGui();
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();

        std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
        auto seconds = std::chrono::duration_cast<std::chrono::seconds>(end - begin).count();

        if (animationsEnabled) {
            float seconds = std::chrono::duration_cast<std::chrono::milliseconds>(end - begin).count() / 1000.f;
            update(seconds);
        }

        if (seconds) {
            std::cout << "FPS: " << frameCounter << std::endl;
            beginSeconds = end;
            frameCounter = 0;
        }

        begin = end;
    }
}

void Application::resizeWindow(int width, int height)
{
    windowWidth = width;
    windowHeight = height;

    minimized = !(width && height);

    if (!minimized)
        initScreenBuffer();
}

void Application::keyboard(int key, int scancode, int action, int mods)
{
    // if (action != GLFW_PRESS)
    //     return;

    switch (key) {
        case GLFW_KEY_ESCAPE:
        case GLFW_KEY_X:
            glfwSetWindowShouldClose(window, GLFW_TRUE);
            break;
        case GLFW_KEY_KP_ADD:
            camera.moveZ(0.2);
            break;
        case GLFW_KEY_KP_SUBTRACT:
            camera.moveZ(-0.2);
            break;
        case GLFW_KEY_A:
            camera.rotateY(-0.1);
            break;
        case GLFW_KEY_D:
            camera.rotateY(0.1);
            break;
        case GLFW_KEY_W:
            camera.rotateX(-0.1);
            break;
        case GLFW_KEY_S:
            camera.rotateX(0.1);
            break;
        // case GLFW_KEY_P:
        //     if (action != GLFW_PRESS)
        //         chosenPostEffect = (chosenPostEffect + 1) % postEffects.size();
        //     break;
    }
}

void Application::initFrameBuffers()
{
    for (int i = 0; i < directionalLights.size(); i++) {
        shadowMapTextureBuffers.push_back(
            Texture::createDepthBuffer(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE)
        );
        shadowMapFrameBuffers.emplace_back(shadowMapTextureBuffers[i]);
    }

    for (int i = 0; i < pointLights.size(); i++) {
        shadowPointMapTextureBuffers.push_back(
            Cubemap::createDepthBuffer(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE)
        );
        shadowPointMapFrameBuffers.emplace_back(shadowPointMapTextureBuffers[i]);
    }

    minimapTextureBuffer = std::make_unique<Texture>(
        Texture::createColorBuffer(MINIMAP_SIZE, MINIMAP_SIZE)
    );
    minimapDepthBuffer = std::make_unique<Renderbuffer>(
        Renderbuffer::createDepthBuffer(MINIMAP_SIZE, MINIMAP_SIZE)
    );
    minimapFrameBuffer = std::make_unique<Framebuffer>(*minimapTextureBuffer,
                                                       *minimapDepthBuffer);

    initScreenBuffer();
}

void Application::initScreenBuffer()
{
    screenFrameBuffer.reset();
    screenDepthBuffer.reset();
    screenTextureBuffer.reset();

    screenTextureBuffer = std::make_unique<Texture>(
        Texture::createColorBuffer(windowWidth, windowHeight)
    );
    screenDepthBuffer = std::make_unique<Renderbuffer>(
        Renderbuffer::createDepthBuffer(windowWidth, windowHeight)
    );
    screenFrameBuffer = std::make_unique<Framebuffer>(*screenTextureBuffer,
                                                      *screenDepthBuffer);
}

void Application::initShaders()
{
    const std::string dir = "..\\opengl_lib\\shaders\\";

    skyBoxShader = std::make_unique<ShaderProgram>(dir + "skybox.vs",
                                                   dir + "skybox.fs");
    depthDirectShader = std::make_unique<ShaderProgram>(dir + "depth.vs",
                                                        dir + "depth.fs");
    depthPointShader = std::make_unique<ShaderProgram>(dir + "depth_point.vs",
                                                       dir + "depth_point.gs",
                                                       dir + "depth_point.fs");
    lightShader = std::make_unique<ShaderProgram>(dir + "pos_normal_tex.vs",
                                                  dir + "phong.fs");
    noLightShader = std::make_unique<ShaderProgram>(dir + "pos_normal_tex.vs",
                                                    dir + "no_light.fs");
    textureShader = std::make_unique<ShaderProgram>(dir + "pos_tex.vs",
                                                    dir + "static_tex.fs");
}

void Application::initSceneObjects()
{
    minimap = std::make_unique<Mesh>(squarePos, squareUV);

    sceneObjects.push_back(std::make_unique<SceneObject>());
    rootObject = sceneObjects.back().get();

    textures.emplace_back(Texture::loadTextureFromFile("texture/container.png"));
    Texture &boxTexture = textures.back();
    textures.emplace_back(Texture::loadTextureFromFile("texture/container_specular.png"));
    Texture &boxSpecular = textures.back();
    materials.emplace_back(Material::makeTextureMaterial(&boxTexture, &boxSpecular, 32));
    Material &boxMaterial = materials.back();
    meshes.emplace_back(boxVertices, sizeof(boxVertices) / sizeof(float));
    boxMesh = &meshes.back();

    {
        sceneObjects.push_back(std::make_unique<MeshSceneObject>(*boxMesh, boxMaterial));
        sceneObjects.back()->scale(glm::vec3(6));
        rootObject->addChild(sceneObjects.back().get());
    }
    for (int i = 0; i < 60; i++) {
        sceneObjects.push_back(std::make_unique<MeshSceneObject>(*boxMesh, boxMaterial));
        sceneObjects.back()->translate(glm::vec3(randomFloat(-100, 100),
                                                 randomFloat(-10, 10),
                                                 randomFloat(-100, 100)));
        sceneObjects.back()->rotateY(randomFloat(0, M_PI));
        sceneObjects.back()->scale(glm::vec3(randomFloat(4, 8)));
        rootObject->addChild(sceneObjects.back().get());
    }

    textures.emplace_back(Texture::loadTextureFromFile("texture/koliber.jpg"));
    Texture &birdTexture = textures.back();
    materials.emplace_back(Material::makeTextureMaterial(&birdTexture, 1));
    Material birdMaterial = materials.back();
    meshes.emplace_back("model/koliber.obj");
    Mesh &boxMesh = meshes.back();

    glm::vec3 grassGreen(51.f / 256, 153.f / 256, 51.f / 256);
    materials.emplace_back(Material::makeColorMaterial(
        grassGreen, grassGreen, grassGreen, 1
    ));
    meshes.emplace_back("model/ground-large.obj");
    sceneObjects.push_back(std::make_unique<MeshSceneObject>(meshes.back(), materials.back()));
    sceneObjects.back()->translateY(-10);
    rootObject->addChild(sceneObjects.back().get());

    {
        sceneObjects.push_back(std::make_unique<SceneObject>());
        auto rotationCenter = sceneObjects.back().get();
        rootObject->addChild(rotationCenter);

        textures.emplace_back(Texture::loadTextureFromFile("texture/RGB.jpeg"));
        Texture &planeTexture = textures.back();
        materials.emplace_back(Material::makeTextureMaterial(&planeTexture, 1));
        Material &planeMaterial = materials.back();
        meshes.emplace_back("model/plane.obj");
        Mesh &planeMesh = meshes.back();
        sceneObjects.push_back(std::make_unique<MeshSceneObject>(planeMesh, planeMaterial));
        sceneObjects.back()->scale(glm::vec3(100));
        rotationCenter->addChild(sceneObjects.back().get());
        SceneObject &planeObject = *sceneObjects.back();

        meshes.emplace_back("model/propeller.obj");
        Mesh &propellerMesh = meshes.back();
        sceneObjects.push_back(std::make_unique<MeshSceneObject>(propellerMesh, planeMaterial));
        SceneObject *propeller = sceneObjects.back().get();
        planeObject.addChild(propeller);

        planeObject.scale(glm::vec3(0.7));
        planeObject.translateX(40);
        planeObject.translateY(20);

        animations.push_back([=](float dt){
            rotationCenter->rotateY(-dt);
        });
        animations.push_back([=](float dt){
            propeller->rotateZ(dt * 10);
        });
    }

    const int MAX_SKYBOX_ID = 2; // 5
    for (int i = 1; i <= MAX_SKYBOX_ID; i++)
        skyBoxes.emplace_back(loadSkyBox("skybox\\skybox" + std::to_string(i)));
}

void Application::drawScene()
{
    auto lightProjection = glm::ortho(-100.f, 100.f, -100.f, 100.f, 2.f, 400.0f);
    auto lightPos = -directionalLights[0].direction * 100.f;
    auto lightView = glm::lookAt(lightPos, glm::vec3(0), glm::vec3(0.f, 1.f, 0.f));

    auto lightSpace = lightProjection * lightView;

    glViewport(0, 0, SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
    for (auto &shadowMapFrameBuffer: shadowMapFrameBuffers) {
        shadowMapFrameBuffer.bind();
        glClear(GL_DEPTH_BUFFER_BIT);
        depthDirectShader->use();
        // glCullFace(GL_FRONT);
        drawSceneObjects(*depthDirectShader, lightProjection, lightView,
                         glm::vec3(1), lightSpace);
        glCullFace(GL_BACK);
    }

    int i = 0;
    for (auto &shadowPointMapFrameBuffer: shadowPointMapFrameBuffers) {
        shadowPointMapFrameBuffer.bind();
        glClear(GL_DEPTH_BUFFER_BIT);
        depthPointShader->use();
        depthPointShader->setUniform3f("lightPos", pointLights[i].position);

        float aspect = (float)SHADOW_MAP_SIZE / (float)SHADOW_MAP_SIZE;
        float near = 1.0f;
        float far = FAR_PLANE;
        glm::mat4 shadowProj = glm::perspective(glm::radians(90.0f), aspect, near, far);
        const auto &lightPos = pointLights[i].position;

        std::vector<glm::mat4> shadowTransforms;
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3( 1.0, 0.0, 0.0), glm::vec3(0.0,-1.0, 0.0)));
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3(-1.0, 0.0, 0.0), glm::vec3(0.0,-1.0, 0.0)));
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3( 0.0, 1.0, 0.0), glm::vec3(0.0, 0.0, 1.0)));
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3( 0.0,-1.0, 0.0), glm::vec3(0.0, 0.0,-1.0)));
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3( 0.0, 0.0, 1.0), glm::vec3(0.0,-1.0, 0.0)));
        shadowTransforms.push_back(shadowProj *
            glm::lookAt(lightPos, lightPos + glm::vec3( 0.0, 0.0,-1.0), glm::vec3(0.0,-1.0, 0.0)));

        for (unsigned i = 0; i < 6; i++)
            depthPointShader->setUniformMatrix4fv("shadowMatrices[" + std::to_string(i) + "]", shadowTransforms[i]);

        drawSceneObjects(*depthPointShader, lightProjection, lightView,
                         glm::vec3(1), lightSpace);

        i++;
    }

    glViewport(0, 0, MINIMAP_SIZE, MINIMAP_SIZE);
    minimapFrameBuffer->bind();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    {
        glm::vec3 center = camera.getCameraPosition();
        center.y += 20;

        glm::mat4 projection = glm::perspective(glm::radians(70.0f),
                                                1.f, 0.1f, 200.0f);
        glm::mat4 view = glm::lookAt(center, center - glm::vec3(0, 10, 0), glm::vec3(0, 0, 1));
    
        ShaderProgram &sh = lightEnabled ? *lightShader : *noLightShader;
        sh.use();
        drawSceneObjects(sh, projection, view, center, lightSpace);
    }

    glViewport(0, 0, windowWidth, windowHeight);
    minimapFrameBuffer->unbind();
    // screenFrameBuffer->bind();
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    {
        glm::mat4 projection = glm::perspective(glm::radians(70.0f),
                                                windowWidth/(float)windowHeight,
                                                0.1f, 200.0f);
        glm::mat4 view = camera.getViewMatrix();

        drawSkyBox(projection, view);
        drawPointLights(projection, view);

        ShaderProgram &sh = lightEnabled ? *lightShader : *noLightShader;
        sh.use();
        drawSceneObjects(sh, projection, view, camera.getCameraPosition(), lightSpace);

        drawMinimap();
    }

    // screenFrameBuffer->unbind();
    // glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // {
    //     ShaderProgram *program = postEffects[chosenPostEffect];

    //     program->use();

    //     glm::mat4 model = glm::mat4(1);
    //     model = glm::translate(model, glm::vec3(-1, -1, 0));
    //     model = glm::scale(model, glm::vec3(2, 2, 1));
    //     program->setUniformMatrix4fv("mvp", model);

    //     glActiveTexture(GL_TEXTURE5);
    //     screenTextureBuffer->bind();
    //     program->setUniform1i("tex", 5);
    //     minimap->draw();

    //     program->unUse();
    // }
}

void Application::drawSkyBox(const glm::mat4 &projection, const glm::mat4 &view)
{
    ShaderProgram &sh = *skyBoxShader;
    sh.use();

    glm::mat4 model = glm::scale(glm::mat4(1), glm::vec3(100.0));

    sh.setUniformMatrix4fv("projection", projection);
    sh.setUniformMatrix4fv("view", view);
    sh.setUniformMatrix4fv("model", model);

    skyBoxes[chosenSkyBoxIdx].draw(sh);
}

void Application::drawPointLights(const glm::mat4 &projection,
                                  const glm::mat4 &view)
{
    ShaderProgram &sh = *noLightShader;
    sh.use();

    for (size_t i = 0; i < pointLights.size(); i++) {
        glm::mat4 model = glm::mat4(1);
        model = glm::translate(model, pointLights[i].position);

        sh.setUniformMatrix4fv("projection", projection);
        sh.setUniformMatrix4fv("view", view);
        sh.setUniformMatrix4fv("model", model);

        const auto &color = pointLights[i].diffuse;
        Material lampMaterial = Material::makeColorMaterial(color, color,
                                                            color, 1);
        lampMaterial.setInShader(sh, "material");

        boxMesh->draw();
    }
}

void Application::drawSceneObjects(ShaderProgram &sh,
                                   const glm::mat4 &projection,
                                   const glm::mat4 &view,
                                   const glm::vec3 &viewPos,
                                   const glm::mat4 &lightSpace)
{
    int texActiveUnits = 2;

    sh.setUniformMatrix4fv("projection", projection);
    sh.setUniformMatrix4fv("view", view);
    sh.setUniformMatrix4fv("lightSpace", lightSpace);
    sh.setUniform1i("blinn_phong", blinnPhongEnabled);
    sh.setUniform3f("viewPos", viewPos);
    sh.setUniform1f("farPlane", FAR_PLANE);

    sh.setUniform1ui("dirLightsCount", directionalLights.size());
    for (size_t i = 0; i < directionalLights.size(); i++) {
        directionalLights[i].setInShader(sh, "dirLights[" + std::to_string(i) + "]");

        glActiveTexture(GL_TEXTURE0 + texActiveUnits);
        shadowMapTextureBuffers[i].bind();
        sh.setUniform1i("dirLights[" + std::to_string(i) + "].shadowMap",
                        texActiveUnits);
        texActiveUnits++;
    }

    sh.setUniform1ui("pointLightsCount", pointLights.size());
    for (size_t i = 0; i < pointLights.size(); i++) {
        pointLights[i].setInShader(sh, "pointLights[" + std::to_string(i) + "]");

        glActiveTexture(GL_TEXTURE0 + texActiveUnits);
        shadowPointMapTextureBuffers[i].bind();
        sh.setUniform1i("pointLights[" + std::to_string(i) + "].shadowMap",
                        texActiveUnits);
        texActiveUnits++;
    }

    rootObject->draw(sh);
}

void Application::drawMinimap()
{
    textureShader->use();

    glm::mat4 model = glm::mat4(1);
    model = glm::scale(model, glm::vec3(1.f / windowWidth, 1.f / windowHeight, 1));
    model = glm::translate(model, glm::vec3(windowWidth - 400, -windowHeight, 0));
    model = glm::scale(model, glm::vec3(400, 400, 1));
    textureShader->setUniformMatrix4fv("model", model);

    glActiveTexture(GL_TEXTURE4);
    minimapTextureBuffer->bind();
    textureShader->setUniform1i("tex", 4);
    minimap->draw();

    textureShader->unUse();
}

void Application::drawImGui()
{
    using namespace std::literals::string_literals;

    ImGui::Begin("Scene Configuration");

    {
        ImGui::Checkbox("enable animations", &animationsEnabled);
        ImGui::Separator();
    }

    {
        ImGui::Checkbox("enable light", &lightEnabled);
        ImGui::Separator();
    }

    if (ImGui::TreeNode("SkyBox"))
    {
        for (int n = 0; n < skyBoxes.size(); n++)
        {
            char buf[32];
            sprintf(buf, "SkyBox %d", n + 1);
            if (ImGui::Selectable(buf, chosenSkyBoxIdx == n))
                chosenSkyBoxIdx = n;
        }
        ImGui::TreePop();
    }
    ImGui::Separator();

    {
        static int selectedLigthing = blinnPhongEnabled;

        ImGui::Text("Specular light model:");
        ImGui::RadioButton("Phong", &selectedLigthing, 0); ImGui::SameLine();
        ImGui::RadioButton("Blinn-Phong", &selectedLigthing, 1);

        blinnPhongEnabled = selectedLigthing;

        ImGui::Separator();
    }

    if (ImGui::CollapsingHeader("Directional Lights")) {
        for (size_t i = 0; i < directionalLights.size(); i++) {
            const std::string nodeName = "Directional Light "s + std::to_string(i);

            if (ImGui::TreeNode(nodeName.c_str())) {
                ImGui::Checkbox("enabled", &directionalLights[i].enabled);
                ImGui::SliderFloat3("direction", &directionalLights[i].direction.x, -1, 1);
                ImGui::ColorEdit3("ambient", &directionalLights[i].ambient.x);
                ImGui::ColorEdit3("diffuse", &directionalLights[i].diffuse.x);
                ImGui::ColorEdit3("specular", &directionalLights[i].specular.x);
                ImGui::TreePop();
            }
        }
    }

    if (ImGui::CollapsingHeader("Point Lights")) {
        for (size_t i = 0; i < pointLights.size(); i++) {
            const std::string nodeName = "Point Light "s + std::to_string(i);

            if (ImGui::TreeNode(nodeName.c_str())) {
                ImGui::Checkbox("enabled", &pointLights[i].enabled);
                ImGui::SliderFloat3("position", &pointLights[i].position.x, -100, 100);
                ImGui::ColorEdit3("ambient", &pointLights[i].ambient.x);
                ImGui::ColorEdit3("diffuse", &pointLights[i].diffuse.x);
                ImGui::ColorEdit3("specular", &pointLights[i].specular.x);
                ImGui::SliderFloat("constant", &pointLights[i].constant, 0, 2);
                ImGui::SliderFloat("linear", &pointLights[i].linear, 0, 2);
                ImGui::SliderFloat("quadratic", &pointLights[i].quadratic, 0, 2);
                ImGui::TreePop();
            }
        }
    }

    ImGui::End();
}

void Application::update(float dt)
{
    for (auto &animation: animations)
        animation(dt);
}
