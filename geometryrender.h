/*
 *  Workshop 1
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */
#pragma once

#include "openglwindow.h"
#include "tiny_obj_loader.h"
#include <cmath>
#include <string>
#include "glm/glm.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

typedef float Mat4x4[16];

class GeometryRender : public OpenGLWindow
{
public:
    template<typename... ARGS>
    GeometryRender(ARGS&&... args) : OpenGLWindow{ std::forward<ARGS>(args)... }
    {}

    void initialize();
    virtual void display() override;
    void printMatrix(Mat4x4 matrix);
    void passReader(tinyobj::ObjReader& objReaderInput);
    void switchFile(std::string newFile);
    void resetMatrix(Mat4x4& matrix);

private:
    Mat4x4 matModel = { 1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};
    Mat4x4 tempMat = { 1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};
    Mat4x4 transMat = { 1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};
    Mat4x4 rotMat = {   1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};
    Mat4x4 tempRotMat = {1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};
    Mat4x4 scalMat = {  1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0};              
    Mat4x4 projectionMat = {  1.0, 0.0, 0.0, 0.0,
                        0.0, 1.0, 0.0, 0.0,
                        0.0, 0.0, 1.0, 0.0,
                        0.0, 0.0, 0.0, 1.0}; 
    // Mat4x4 viewMat = {  1.0, 0.0, 0.0, 0.0,
    //                     0.0, 1.0, 0.0, 0.0,
    //                     0.0, 0.0, 1.0, 0.0,
    //                     0.0, 0.0, 0.0, 1.0}; 

    glm::mat4 viewMat = glm::mat4(1.0f);

    GLuint program;
    tinyobj::ObjReader reader;

    // camera variables
    glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 2.0f);
    glm::vec3 pRef = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 vUp = glm::vec3(0.0f, 1.0f, 0.0f);
    float theta = 90.0f;  // Horizontal rotation angle (around Y-axis)
    float phi = 90.0f;   // Vertical rotation angle (around X-axis)
    float radius = 2.0f;
    // Vec3 pRef;
    // Vec3 vUp;

    // OpenGL buffers
    GLuint vao;
    GLuint vBuffer;
    GLuint iBuffer;

    // OpenGL attribute locations
    GLuint locVertices;

    // Geometry data
    std::vector<Vec3> vertices;
    std::vector<unsigned int> indices;

    void debugShader(void) const;

    void loadGeometry(void);

    void updateMatrix(float x, float y, float angleX, float angleY, float scalar);

    void multiplyMatrices(Mat4x4 mat1, Mat4x4 mat2, Mat4x4& result);

    void normalize();

    void updateViewMat(float x, float y, float z, float changeXRot, float changeYRot);

    void calcProjectionMatrix(float fov, float farPlane);
};
