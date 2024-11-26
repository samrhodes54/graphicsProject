/*
 *  Workshop 1
 *  Computer Graphics course
 *  Dept Computing Science, Umea University
 *  Stefan Johansson, stefanj@cs.umu.se
 */

#include "geometryrender.h"

using namespace std;

// Initialize OpenGL
void GeometryRender::initialize()
{
    // Enable depth test
    glEnable(GL_DEPTH_TEST);

    // Create and initialize a program object with shaders
    program = initProgram("vshader.glsl", "fshader.glsl");
    // Installs the program object as part of current rendering state
    glUseProgram(program);

    // Creat a vertex array object
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Create vertex buffer in the shared display list space and
    // bind it as VertexBuffer (GL_ARRAY_BUFFER)
    glGenBuffers( 1, &vBuffer);
    glBindBuffer( GL_ARRAY_BUFFER, vBuffer);

    /* Create buffer in the shared display list space and 
       bind it as GL_ELEMENT_ARRAY_BUFFER */
    glGenBuffers(1, &iBuffer);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, iBuffer);

    // Get locations of the attributes in the shader
    locVertices = glGetAttribLocation( program, "vPosition");

    glBindVertexArray(0);

    GLuint locModel;
    locModel = glGetUniformLocation(program,"M");
    glUniformMatrix4fv(locModel, 1, GL_TRUE, matModel);

    glUseProgram(0);

    loadGeometry();

}

void GeometryRender::loadGeometry(void)
{
    vertices.clear();
    indices.clear();
    // Define vertices in array
    const auto& attrib = reader.GetAttrib();
    const auto& shapes = reader.GetShapes();

    for (size_t i = 0; i < attrib.vertices.size(); i+=3) {
        vertices.push_back(Vec3(attrib.vertices[i], attrib.vertices[i + 1], attrib.vertices[i + 2]));
        // std::cout << "Vertex: " 
        //       << attrib.vertices[i] << ", " 
        //       << attrib.vertices[i + 1] << ", " 
        //       << attrib.vertices[i + 2] << std::endl;

    }

    for (const auto& shape : shapes) {
        for (const auto& index : shape.mesh.indices) {
            indices.push_back(index.vertex_index);
            //std::cout << "Index: " << index.vertex_index << std::endl;
        }
    }

    normalize();


    glUseProgram(program);
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vBuffer);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vec3), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, iBuffer);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    // Set the pointers of locVertices to the right places
    glVertexAttribPointer(locVertices, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    glEnableVertexAttribArray(locVertices);

    size_t vSize = vertices.size()*sizeof(Vec3);
    size_t iSize = indices.size()*sizeof(unsigned int);
    glBufferData( GL_ARRAY_BUFFER, vSize, vertices.data(), GL_STATIC_DRAW );
    glBufferData( GL_ELEMENT_ARRAY_BUFFER, iSize, indices.data(), GL_STATIC_DRAW );


    glBindVertexArray(0);
    glUseProgram(0);
}

// Check if any error has been reported from the shader
void GeometryRender::debugShader(void) const
{
    GLint  logSize;
    glGetProgramiv( program, GL_INFO_LOG_LENGTH, &logSize );
    if (logSize > 0) {
        std::cerr << "Failure in shader "  << std::endl;
        char logMsg[logSize+1];
        glGetProgramInfoLog( program, logSize, nullptr, &(logMsg[0]) );
        std::cerr << "Shader info log: " << logMsg << std::endl;
    }

}

// Render object
void GeometryRender::display()
{
    glUseProgram(program);
    glBindVertexArray(vao);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Call OpenGL to draw the triangle
    glDrawElements(GL_TRIANGLES, static_cast<int>(indices.size()), GL_UNSIGNED_INT, BUFFER_OFFSET(0));
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Not to be called in release...
    debugShader();

    glBindVertexArray(0);
    glUseProgram(0);

}

void GeometryRender::updateMatrix(float x, float y, float angleX, float angleY, float scalar) 
{
    glUseProgram(program);

    // add the value to each of the translation spots
    transMat[3] += x;
    transMat[7] += y;

    scalMat[0] *= scalar;
    scalMat[5] *= scalar;
    scalMat[10] *= scalar;

    if (angleX != 0) {
        float radians = angleX * (M_PI / 180);

        Mat4x4 rodNewMat = {
            1, 0, 0, 0,
            0, cos(radians), -sin(radians), 0,
            0, sin(radians), cos(radians), 0,
            0, 0, 0, 1
        };

        Mat4x4 tempRotMat;
        multiplyMatrices(rotMat, rodNewMat, tempRotMat);

        for (int i = 0; i < 16; ++i) {
            rotMat[i] = tempRotMat[i];
        }
    }

    if (angleY != 0) {
        float radians = angleY * (M_PI / 180);

        Mat4x4 rotNewMat = {
            cos(radians), 0.0, -sin(radians), 0.0,
            0.0,          1.0, 0.0,          0.0,
            sin(radians), 0.0, cos(radians), 0.0,
            0.0,          0.0, 0.0,          1.0
        };

        Mat4x4 tempRotMat;
        multiplyMatrices(rotMat, rotNewMat, tempRotMat);

        for (int i = 0; i < 16; ++i) {
            rotMat[i] = tempRotMat[i];
        }
    }

    multiplyMatrices(transMat, scalMat, tempMat);  // Scale matrix first (if you want to scale)
    multiplyMatrices(tempMat, rotMat, matModel);

    GLuint locModel;
    locModel = glGetUniformLocation(program,"M");
    glUniformMatrix4fv(locModel, 1, GL_TRUE, matModel);
    glUseProgram(0);
    
}

void GeometryRender::multiplyMatrices(Mat4x4 mat1, Mat4x4 mat2, Mat4x4& result) 
{
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            result[i*4+j] = 0.0f;
        
            for (int k = 0; k < 4; k++) {
                result[i * 4 + j] += mat1[i * 4 + k] * mat2[k * 4 + j];
            }
        }
    }
}

void GeometryRender::printMatrix(Mat4x4 matrix) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            cout << matrix[i * 4 + j] << " ";
        }
        cout << endl;
    }
}

void GeometryRender::passReader(tinyobj::ObjReader& objReaderInput) {
    reader = objReaderInput;
    // const auto& attrib = reader.GetAttrib();
    // const auto& shapes = reader.GetShapes();
    // const auto& materials = reader.GetMaterials();

    // // Output the number of vertices and shapes
    // std::cout << "Number of vertices: " << attrib.vertices.size() / 3 << std::endl;
    // std::cout << "Number of shapes: " << shapes.size() << std::endl;
    // std::cout << "Number of materials: " << materials.size() << std::endl;

}

void GeometryRender::switchFile() {
    std::cout << "ENTER OBJ FILE" << std::endl;
    
    std::string newFile;
    std::cin >> newFile;
    std::string obj_file = "objFiles/" + newFile + ".obj";

    reader = tinyobj::ObjReader();  
    if (!reader.ParseFromFile(obj_file)) {
        if (!reader.Error().empty()) {
            std::cerr << "Error: " << reader.Error() << std::endl;
        }
        return;
    }

    loadGeometry();
    display();
}

void GeometryRender::normalize() {
    
    // float xMin = vertices[0].x;
    // float xMax = vertices[0].x;
    // float yMin = vertices[1].y;
    // float yMax = vertices[1].y;
    // float zMin = vertices[2].z;
    // float zMax = vertices[2].z;

    // for (size_t i = 0; i < vertices.size(); ++i) {
    //     if (vertices[i].x < xMin)
    //         xMin = vertices[i].x;
    //     if (vertices[i].x > xMax)
    //         xMax = vertices[i].x;
    //     if (vertices[i+1].y < yMin)
    //         yMin = vertices[i+1].y;
    //     if (vertices[i+1].y > yMax)
    //         yMax = vertices[i+1].y;
    //     if (vertices[i+2].z < zMin)
    //         zMin = vertices[i+2].z;
    //     if (vertices[i+2].z > zMax)
    //         zMax = vertices[i+2].z;
    // }

    // std::cout << xMin << std::endl;
    // std::cout << xMax << std::endl;
    // std::cout << yMax << std::endl;
    // std::cout << yMin << std::endl;
    // std::cout << zMax << std::endl;
    // std::cout << zMin << std::endl;

    //std::cout << vertices[0].x << std::endl;
}