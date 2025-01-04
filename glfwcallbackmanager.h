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

    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods)
    {
        ImGuiIO& io = ImGui::GetIO();
        io.AddMouseButtonEvent(button, action == GLFW_PRESS);
        
        app->mouseButtonCallback(window, button, action, mods);
    }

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
                app->translateCamera("Q");
            }
            else if (key == GLFW_KEY_E) {
                app->translateCamera("E");
            }
            else if (key == GLFW_KEY_W) {
                app->translateCamera("W");
            }
            else if (key == GLFW_KEY_A) {
                app->translateCamera("A");
            }
            else if (key == GLFW_KEY_S) {
                app->translateCamera("S");
            }
            else if (key == GLFW_KEY_D) {
                app->translateCamera("D");
            }
            else if (key == GLFW_KEY_ESCAPE) {
                glfwSetWindowShouldClose(window, GL_TRUE);
            }
        }
    }

    static void mouse_callback(GLFWwindow* window, double xpos, double ypos) {

        ImGuiIO& io = ImGui::GetIO();
        io.AddMousePosEvent((float)xpos, (float)ypos);

        app->mouse_callback(window, xpos, ypos);
    }

public:
    static void initCallbacks(OpenGLWindow* glfwapp)
    {
        app = glfwapp;
        
        glfwSetErrorCallback(errorCallback);
        glfwSetFramebufferSizeCallback(app->window() , resizeCallback);
        glfwSetKeyCallback(app->window(), keyCallback);
        glfwSetMouseButtonCallback(app->window(), mouseButtonCallback);
        glfwSetCursorPosCallback(app->window(), mouse_callback);  
    }
};
