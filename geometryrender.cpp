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

    locModel = glGetUniformLocation(program,"P");
    glUniformMatrix4fv(locModel, 1, GL_TRUE, glm::value_ptr(projectionMat));

    locModel = glGetUniformLocation(program,"V");
    glUniformMatrix4fv(locModel, 1, GL_TRUE, glm::value_ptr(viewMat));

    // View Matrix
    // GLuint locView;
    // locView = glGetUniformLocation(program,"V");
    // viewMat = glm::lookAt(cameraPosition, cameraPosition + pRef, vUp);
    // viewMat = glm::transpose(viewMat);
    // glUniformMatrix4fv(locView, 1, GL_TRUE, glm::value_ptr(viewMat));


    // // Projection Matrix
    // GLuint locProjection;
    // locProjection = glGetUniformLocation(program,"P");
    // glUniformMatrix4fv(locProjection, 1, GL_TRUE, projectionMat);
    
    //print the view matrix
    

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

    updateViewMat(0.0, 0.0, 0.0);
    calcProjectionMatrix();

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
void GeometryRender::debugShader(void) const {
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
void GeometryRender::display() {
    glUseProgram(program);
    glBindVertexArray(vao);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // GLuint locModel = glGetUniformLocation(program, "M");
    // glUniformMatrix4fv(locModel, 1, GL_TRUE, matModel);

    // std::cout << "Camera Position: " << glm::to_string(cameraPosition) << std::endl;
    // std::cout << "Target Position: " << glm::to_string(cameraPosition + pRef) << std::endl;
    // std::cout << "Up Vector: " << glm::to_string(vUp) << std::endl;

    GLuint locView = glGetUniformLocation(program, "V");
    glUniformMatrix4fv(locView, 1, GL_TRUE, glm::value_ptr(glm::transpose(glm::lookAt(
        cameraPosition, // Camera position
        cameraPosition + pRef, // Target position
        vUp   // Up vector
    ))));

    // Call OpenGL to draw the triangle
    glDrawElements(GL_TRIANGLES, static_cast<int>(indices.size()), GL_UNSIGNED_INT, BUFFER_OFFSET(0));
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

    // Not to be called in release...
    debugShader();

    glBindVertexArray(0);
    glUseProgram(0);

}

void GeometryRender::updateMatrix(float x, float y, float angleX, float angleY, float scalar) {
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

void GeometryRender::multiplyMatrices(Mat4x4 mat1, Mat4x4 mat2, Mat4x4& result) {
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

void GeometryRender::switchFile(std::string newFile) {
    
    std::string obj_file = "objFiles/" + newFile;

    reader = tinyobj::ObjReader();  
    if (!reader.ParseFromFile(obj_file)) {
        if (!reader.Error().empty()) {
            std::cerr << "Error: " << reader.Error() << std::endl;
        }
        return;
    }

    resetMatrix(matModel);
    resetMatrix(tempMat);
    resetMatrix(transMat);
    resetMatrix(rotMat);
    resetMatrix(tempRotMat);
    resetMatrix(scalMat);


    loadGeometry();
    updateMatrix(0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    display();
}

void GeometryRender::normalize() {
    
    float xMin = vertices[0].values[0];
    float xMax = vertices[0].values[0];
    float yMin = vertices[0].values[1];
    float yMax = vertices[0].values[1];
    float zMin = vertices[0].values[2];
    float zMax = vertices[0].values[2];

    for (size_t i = 0; i < vertices.size(); i++) {
        if (vertices[i].values[0] < xMin)
            xMin = vertices[i].values[0];
        if (vertices[i].values[0] > xMax)
            xMax = vertices[i].values[0];
        if (vertices[i].values[1] < yMin)
            yMin = vertices[i].values[1];
        if (vertices[i].values[1] > yMax)
            yMax = vertices[i].values[1];
        if (vertices[i].values[2] < zMin)
            zMin = vertices[i].values[2];
        if (vertices[i].values[2] > zMax)
            zMax = vertices[i].values[2];
    }

    // std::cout << xMin << std::endl;
    // std::cout << xMax << std::endl;
    // std::cout << yMax << std::endl;
    // std::cout << yMin << std::endl;
    // std::cout << zMax << std::endl;
    // std::cout << zMin << std::endl;

    float xCenter = (xMin + xMax) / 2;
    float yCenter = (yMin + yMax) / 2;
    float zCenter = (zMin + zMax) / 2;
    
    for (size_t i = 0; i < vertices.size(); i++) {
        vertices[i].values[0] -= xCenter;
        vertices[i].values[1] -= yCenter;
        vertices[i].values[2] -= zCenter;
    }

    float xRange = xMax - xMin;
    float yRange = yMax - yMin;
    float zRange = zMax - zMin;

    float max = xRange;
    
    if (yRange > max)
        max = yRange;
    if (zRange > max)
        max = zRange;

    for (size_t i = 0; i < vertices.size(); ++i) {
        vertices[i].values[0] /= max;
        vertices[i].values[1] /= max;
        vertices[i].values[2] /= max;
    }
}

void GeometryRender::resetMatrix(Mat4x4& matrix) {
    matrix[0] = 1.0; matrix[1] = 0.0; matrix[2] = 0.0; matrix[3] = 0.0;
    matrix[4] = 0.0; matrix[5] = 1.0; matrix[6] = 0.0; matrix[7] = 0.0;
    matrix[8] = 0.0; matrix[9] = 0.0; matrix[10] = 1.0; matrix[11] = 0.0;
    matrix[12] = 0.0; matrix[13] = 0.0; matrix[14] = 0.0; matrix[15] = 1.0;
}

void GeometryRender::updateViewMat(float changeX, float changeY, float changeZ) {
    glUseProgram(program);

    glm::vec3 forward = glm::normalize(pRef - cameraPosition);
    // app->updateViewMat(forward.x * movementSpeed, forward.y * movementSpeed, forward.z * movementSpeed);

    cameraPosition.x += forward.x * 0.05f;
    cameraPosition.y += changeY;
    cameraPosition.z += changeZ;
    pRef.x += changeX;
    pRef.y += changeY;
    pRef.z += changeZ;
    
    glm::mat4 viewMat = glm::lookAt(cameraPosition, pRef, vUp);
    // viewMat = glm::transpose(viewMat);

   
    // // Pass the view matrix to the shader
    GLuint locModel = glGetUniformLocation(program, "V");
    glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(viewMat));

    glUseProgram(0);
}

void GeometryRender::calcProjectionMatrix() {
    glUseProgram(program);

    // Calculate aspect ratio
    float aspectRatio = width()/height();
    float nearPlane = 0.1f;   // Near clipping plane

    if (proj_current_idx != currentProjection) {
        resetCamera();
        currentProjection = proj_current_idx;
    }


    if (proj_current_idx == 0) {
        // Create the projection matrix using glm::perspective
        projectionMat = glm::perspective(glm::radians(fov), aspectRatio, nearPlane, farplane);
    }

    else {
        projectionMat = glm::ortho(-1.0f, 1.0f, -top, top, -farplane, farplane);

        float shearValue = obliqueScale * (1.0f/tan(obliqueAngleRad));
        glm::mat4 shearMatrix = glm::mat4(1.0f);

        shearMatrix[2][0] = shearValue;
        shearMatrix[2][1] = shearValue;

        projectionMat = projectionMat * shearMatrix;
    }

    // Pass the projection matrix to the shader
    GLuint locProjection = glGetUniformLocation(program, "P");
    glUniformMatrix4fv(locProjection, 1, GL_FALSE, glm::value_ptr(projectionMat));
    
    glUseProgram(0);
}

void GeometryRender::updateCamera(glm::vec3 direction) {
    pRef = direction;
    // glUseProgram(program);

    //Ref = direction;

    // glm::mat4 viewMat = glm::lookAt(cameraPosition, pRef, vUp);
    // viewMat = glm::transpose(viewMat);
   
    // // Pass the view matrix to the shader
    // GLuint locModel = glGetUniformLocation(program, "V");
    // glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(viewMat));

    // glUseProgram(0);
}

void GeometryRender::translateCamera(std::string charInput) {
    float camSpeed = 0.03f;
    if (charInput == "W") {
    //     std::cout << "w pressed" << std::endl;
    //     std::cout << cameraPosition.z << std::endl;
    //     std::cout << pRef.x << std::endl;
    //     std::cout << pRef.y << std::endl;
    //     std::cout << pRef.z << std::endl;
        cameraPosition += camSpeed * pRef;
    //     std::cout << cameraPosition.z << std::endl;
    //     std::cout << std::endl;
    //     std::cout << pRef.x << std::endl;
    //     std::cout << pRef.y << std::endl;
    //     std::cout << pRef.z << std::endl;
    }
    else if (charInput == "S") {
        cameraPosition -= camSpeed * pRef;
    }
    else if (charInput == "A"){
        // move camera left
        cameraPosition -= camSpeed * glm::normalize(glm::cross(pRef, vUp));
    }
    else if (charInput == "D"){
        // move camera left
        cameraPosition += camSpeed * glm::normalize(glm::cross(pRef, vUp));
    }    
    else if (charInput == "Q"){
        // move camera up
        cameraPosition += camSpeed * vUp;
    } else if (charInput == "E"){
        // move camera down
        cameraPosition -= camSpeed * vUp;
    }

}


void GeometryRender::resetCamera() {
    cameraPosition = glm::vec3(0.0f, 0.0f, 2.0f);
    pRef = glm::vec3(0.0f, 0.0f, -1.0f);
    vUp = glm::vec3(0.0f, 1.0f, 0.0f);

}