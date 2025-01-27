/*
 *  Workshop 1
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */
#pragma once

#include "imgui.h"
#include "ImGuiFileDialog.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include "3dstudio.h"

const float pi_f = 3.1415926f;

class OpenGLWindow
{
public:
    OpenGLWindow(std::string title, int width, int height);
    ~OpenGLWindow();

    GLFWwindow* window() const;
    virtual void errorCallback(int error, const char* desc);
    virtual void resizeCallback(GLFWwindow* window, int width, int height);
    virtual void updateMatrix(float x, float y, float angleX, float angleY, float scalar) = 0;
    virtual void switchFile(std::string newFile) = 0;
    virtual void updateCamera(glm::vec3 direction) = 0;
    virtual void translateCamera(std::string charInput) = 0;
    virtual void calcProjectionMatrix() = 0;
    virtual void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    virtual void mouse_callback(GLFWwindow* window, double xpos, double ypos);
    virtual void resetCamera() = 0;
    virtual void loadTexture(std::string textureFilepath) = 0;
    void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    void mouseCallback(GLFWwindow* window, double xpos, double ypos);

    void start();
    virtual void initialize() = 0;
    virtual void display() = 0;
    void displayNow();

    GLuint program;

    //float lightPos[3] = {0.0f, 0.0f, 0.0f};
    float lightColor[3] = {1.0f, 1.0f, 1.0f};
    float ambientColor[3] = {0.2f, 0.2f, 0.2f};

    float materialAmbient[3] = {.5f, .5f, .5f};
    float materialDiffuse[3] = {.5f, .5f, .5f};
    float materialSpecular[3] = {.5f, .5f, .5f};
    float materialShininess = 1.0f;

    glm::vec3 lightPosition = glm::vec3(0.0f, 0.0f, 0.0f);
    bool useTexture = 0;

protected:
    bool checkOpenGLError() const;
    int width() const;
    int height() const;
    int proj_current_idx = 0;

    std::string readShaderSource(const std::string shaderFile) const;
    GLuint initProgram(const std::string vShaderFile, const std::string fShaderFile) const;

    void reshape(const int width, const int height) const;

    float fov = 60.0f;
    float far = 500.0f;
    float top = 1.0f;
    float obliqueScale = 0.0f;
    float obliqueAngleRad = pi_f/4.0f;

    

    std::string textureFileName;
    std::string textureFilePath;
    bool textureShow = false;

private:
    void DrawGui();
    GLFWwindow* glfwWindow;
    int windowWidth = 0;
    int windowHeight = 0;

    std::string objFileName;
    std::string objFilePath;

    bool isMousePressed = false;
    bool firstMouseLoop = true;
    float lastX = 0.0f;
    float lastY = 0.0f;
    float yaw = 0.0f;
    float pitch = 0.0f;
};
