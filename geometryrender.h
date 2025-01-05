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
#include <glm/gtx/string_cast.hpp>
#include <glm/gtc/matrix_transform.hpp>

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

    glm::mat4 viewMat = glm::mat4(1.0f);
    glm::mat4 projectionMat = glm::mat4(1.0f);

    int currentProjection = 0;

    GLuint program;
    tinyobj::ObjReader reader;

    // camera variables
    glm::vec3 cameraPosition = glm::vec3(0.0f, 0.0f, 2.0f);
    glm::vec3 pRef = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 vUp = glm::vec3(0.0f, 1.0f, 0.0f);
    float yaw = -90.0f;
    float pitch = 0.0f;

    // light variables
    glm::vec3 lightPosition = glm::vec3(10.0f, 5.0f, 0.0f);

    // OpenGL buffers
    GLuint vao;
    GLuint vBuffer;
    GLuint iBuffer;
    GLuint nBuffer;

    // OpenGL attribute locations
    GLuint locVertices;
    GLuint locNormals;

    // Geometry data
    std::vector<Vec3> vertices;
    std::vector<unsigned int> indices;
    std::vector<Vec3> normals;

    void debugShader(void) const;

    void loadGeometry(void);

    void updateMatrix(float x, float y, float angleX, float angleY, float scalar);

    void multiplyMatrices(Mat4x4 mat1, Mat4x4 mat2, Mat4x4& result);

    void normalize();

    void updateCamera(glm::vec3 direction);

    void calcProjectionMatrix();

    void translateCamera(std::string charInput);

    void resetCamera();

};
