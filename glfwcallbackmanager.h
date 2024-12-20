/*
 *  Workshop 1
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */
#include "openglwindow.h"
#include "geometryrender.h"

// Class for bridging between the C callback functions in glfw and C++ object
class glfwCallbackManager
{
    static bool isMousePressed;
    static float lastX;
    static float lastY;
    static float yaw;
    static float pitch;
    static bool firstMouse;
    
    static OpenGLWindow* app;

    static void errorCallback(int error, const char* description)
    {
        if(app) 
            app->errorCallback(error,description);
    }
    
    static void resizeCallback(GLFWwindow* window, int width, int height)
    {
        if(app) 
            app->resizeCallback(window,width,height);
    }

    // static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
    // {
    //     if (button == GLFW_MOUSE_BUTTON_LEFT)
    //     {
    //         if (action == GLFW_PRESS)
    //         {
    //             isMousePressed = true;
    //         }
    //         else if (action == GLFW_RELEASE)
    //         {
    //             isMousePressed = false;
    //         }
    //     }
    // }

    // // Mouse Position Callback
    // static void mouseCallback(GLFWwindow* window, double xpos, double ypos)
    // {
    //     if (firstMouse)
    //     {
    //         lastX = xpos;
    //         lastY = ypos;
    //         firstMouse = false;
    //     }

    //     if (isMousePressed)  // Only rotate when the mouse button is pressed
    //     {
    //         float xoffset = xpos - lastX;
    //         float yoffset = lastY - ypos; // Inverted since y-coordinates range from bottom to top
    //         lastX = xpos;
    //         lastY = ypos;

    //         float sensitivity = 0.1f;  // Sensitivity of the mouse movement
    //         xoffset *= sensitivity;
    //         yoffset *= sensitivity;

    //         yaw -= xoffset;
    //         pitch += yoffset;

    //         // Constrain pitch to prevent flipping
    //         if (pitch > 89.0f) pitch = 89.0f;
    //         if (pitch < -89.0f) pitch = -89.0f;

    //         // Update the camera's view matrix based on the yaw and pitch
    //         app->updateViewMat(0.0f, 0.0f, 0.0f, pitch, yaw);
    //     }
    // }

    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
    {
        if (action == GLFW_PRESS || action == GLFW_REPEAT) {
            if (key == GLFW_KEY_L) {
                app->updateMatrix(0.1f, 0.0f, 0.0f, 0.0f, 1.0f);  // move x right
            }
            else if (key == GLFW_KEY_J) {
                app->updateMatrix(-0.1f, 0.0f, 0.0f, 0.0f, 1.0f);  // move x left
            }
            else if (key == GLFW_KEY_I) {
                app->updateMatrix(0.0f, 0.1f, 0.0f, 0.0f, 1.0f);  // move y up
            }
            else if (key == GLFW_KEY_K) {
                app->updateMatrix(0.0f, -0.1f, 0.0f, 0.0f, 1.0f);  // move y down
            }
            else if (key == GLFW_KEY_KP_SUBTRACT) {
                app->updateMatrix(0.0f, 0.0f, 0.0f, 0.0f, 0.909f);
            }
            else if (key == GLFW_KEY_KP_ADD) {
                app->updateMatrix(0.0f, 0.0f, 0.0f, 0.0f, 1.1f);
            }
            else if (key == GLFW_KEY_UP) {
                app->updateMatrix(0.0f, 0.0f, 10.0f, 0.0f, 1.0f);
            }
            else if (key == GLFW_KEY_DOWN) {
                app->updateMatrix(0.0f, 0.0f, -10.0f, 0.0f, 1.0f);
            }
            else if (key == GLFW_KEY_LEFT) {
                app->updateMatrix(0.0f, 0.0f, 0.0f, 10.0f, 1.0f);
            }
            else if (key == GLFW_KEY_RIGHT) {
                app->updateMatrix(0.0f, 0.0f, 0.0f, -10.0f, 1.0f);
            }
            else if (key == GLFW_KEY_Q) {
                app->updateViewMat(0.0, -1.0, 0.0, 0.0, 0.0);
            }
            else if (key == GLFW_KEY_E) {
                app->updateViewMat(0.0, 1.0, 0.0, 0.0, 0.0);
            }
            else if (key == GLFW_KEY_W) {
                app->updateViewMat(0.0, 0.0, -0.1, 0.0, 0.0);
            }
            else if (key == GLFW_KEY_A) {
                app->updateViewMat(-1.0, 0.0, 0.0, 0.0, 0.0);
            }
            else if (key == GLFW_KEY_S) {
                app->updateViewMat(0.0, 0.0, 0.1, 0.0, 0.0);
            }
            else if (key == GLFW_KEY_D) {
                app->updateViewMat(1.0, 0.0, 0.0, 0.0, 0.0);
            }
        }
    }

public:
    static void initCallbacks(OpenGLWindow* glfwapp)
    {
        app = glfwapp;
        
        glfwSetErrorCallback(errorCallback);
        glfwSetFramebufferSizeCallback(app->window() , resizeCallback);
        glfwSetKeyCallback(app->window(), keyCallback);
        // glfwSetMouseButtonCallback(app->window(), mouseButtonCallback);
        // glfwSetCursorPosCallback(app->window(), mouseCallback);
    }
};

bool glfwCallbackManager::isMousePressed = false;
float glfwCallbackManager::lastX = 0.0f;
float glfwCallbackManager::lastY = 0.0f;
float glfwCallbackManager::yaw = 0.0f;
float glfwCallbackManager::pitch = 0.0f;
bool glfwCallbackManager::firstMouse = true;