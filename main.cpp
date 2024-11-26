/*
 *  Workshop 1
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */

#include "geometryrender.h"
#include "glfwcallbackmanager.h"
#include "tiny_obj_loader.h"
#include <iostream>
#include <vector>
#include <string>

OpenGLWindow* glfwCallbackManager::app = nullptr;

int main(int argc, char **argv)
{
    std::string obj;
    std::cin >> obj;
    std::string obj_file = "objFiles/" + obj + ".obj";

    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(obj_file)) {
        if (!reader.Error().empty()) {
            std::cerr << "Error: " << reader.Error() << std::endl;
        }
        return EXIT_FAILURE;
    }

    GeometryRender app("Workshop 1", 1024, 768);
    glfwCallbackManager::initCallbacks(&app);
    
    app.passReader(reader);
    app.initialize();

    app.start();

    // bool running = true;
    // while (running) {
    //     std::cout << "ttteeeessstt" << std::endl;
    //     std::cin >> obj;
    //     std::string obj_file = "objFiles/" + obj + ".obj";
    //     std::cout << "ttteeeessstt" << std::endl;

    //     if (!reader.ParseFromFile(obj_file)) {
    //         if (!reader.Error().empty()) {
    //             std::cerr << "Error: " << reader.Error() << std::endl;
    //         }
    //         return EXIT_FAILURE;
    //     }
    //     app.initialize();
    //     app.start();
    // }
}
