#if defined (__APPLE__)
#define GLFW_INCLUDE_GLCOREARB
#define GL_SILENCE_DEPRECATION
#else
#define GLEW_STATIC
#include <GL/glew.h>
#endif

#include <GLFW/glfw3.h>

#include <glm/glm.hpp> 
#include <glm/gtc/matrix_transform.hpp> 
#include <glm/gtc/matrix_inverse.hpp> 
#include <glm/gtc/type_ptr.hpp> 

#include "Window.h"
#include "stb_image.h"
#include "Shader.hpp"
#include "Camera.hpp"
#include "Model3D.hpp"
#include "SkyBox.hpp"

#include <iostream>

bool firstMouse = true;
float lastX = 400, lastY = 300;
float yaw = -90.0f;
float pitch = 0.0f;

gps::Window myWindow;
bool wireframeView = false;

gps::SkyBox mySkyBox;
gps::Shader skyboxShader;

GLfloat vertexData[] = {
    3.0f, 0.4f,  0.0f,    1.0f, 0.0f, 0.0f,   30.0f,  30.0f,
    -4.2f, 0.4f,  0.0f,    0.0f, 1.0f, 0.0f,   0.0f, 30.0f,
    3.0f, -5.0f, 0.0f,    0.0f, 0.0f, 1.0f,   30.0f, 0.0f,
    -4.2f, -5.0f, 0.0f,    1.0f, 1.0f, 0.0f,   0.0f,  0.0f
};
GLfloat vertexData1[] = {
    5.0f, 5.0f,  0.0f,    1.0f, 0.0f, 0.0f,   1.0f,  1.0f,
    -5.0f, 5.0f,  0.0f,    0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
    5.0f, -5.0f, 0.0f,    0.0f, 0.0f, 1.0f,   1.0f, 0.0f,
    -5.0f, -5.0f, 0.0f,    1.0f, 1.0f, 0.0f,   0.0f,  0.0f
};

unsigned int vertexIndices[] = {
    0, 1, 2,
    1, 3, 2
};

GLuint verticesVBO;
GLuint verticesEBO;
GLuint objectVAO;
GLuint texture;

GLuint wallVAO;
GLuint wallVBO;
GLuint wallEBO;

glm::mat4 model;
glm::mat4 view;
glm::mat4 projection;
glm::mat3 normalMatrix;

glm::vec3 lightDir;
glm::vec3 lightColor;
glm::vec3 tableLightPos;
glm::vec3 tableLightColor;

GLuint shadowMapFBO;
GLuint depthMapTexture;
const unsigned int SHADOW_WIDTH = 2048;
const unsigned int SHADOW_HEIGHT = 2048;

GLuint spotShadowFBO;
GLuint spotDepthTexture;

gps::Shader depthMapShader;

GLint modelLoc;
GLint viewLoc;
GLint projectionLoc;
GLint normalMatrixLoc;
GLint lightDirLoc;
GLint lightColorLoc;

glm::vec3 globalSpotLightPos = glm::vec3(0.001156f, 2.29522f, -2.78667f);
glm::vec3 globalSpotLightDir = glm::vec3(0.0f, -1.0f, 0.0f);
glm::vec3 globalSpotLightColor = glm::vec3(15.0f, 15.0f, 15.0f);

float globalSpotInnerAngle = 30.0f;
float globalSpotOuterAngle = 45.0f;

glm::vec3 globalSpotLightPos2 = glm::vec3(2.78478f, 2.28522f, 2.6014f);
glm::vec3 globalSpotLightDir2 = glm::vec3(0.0f, -1.0f, 0.0f);
glm::vec3 globalSpotLightColor2 = glm::vec3(15.0f, 15.0f, 15.0f);
float globalSpotInnerAngle2 = 32.0f;
float globalSpotOuterAngle2 = 47.0f;

GLuint spotShadowFBO2;
GLuint spotDepthTexture2;

gps::Camera myCamera(
    glm::vec3(0.0f, 0.0f, 3.0f),
    glm::vec3(0.0f, 0.0f, -10.0f),
    glm::vec3(0.0f, 1.0f, 0.0f));

GLfloat cameraSpeed = 0.05f;
float roomAngle = 0.0f;
float tableAngle = 0.0f;

GLboolean pressedKeys[1024];

gps::Model3D teapot;
gps::Model3D table;
gps::Model3D chair;

gps::Model3D lamp;
gps::Model3D couch;
gps::Model3D bed;
gps::Model3D desk;
gps::Model3D bookShelf;
gps::Model3D shelf;

gps::Model3D fence;
gps::Model3D door1;

gps::Model3D pavement;
gps::Model3D scene;
gps::Model3D house;
gps::Model3D floor1;
gps::Model3D gazon1;
gps::Model3D gazon2;
gps::Model3D separator;
gps::Model3D separator2;
gps::Model3D spotlight;
gps::Model3D roof;
gps::Model3D lampaSufr;
gps::Model3D bed1;
gps::Model3D bowl;
gps::Model3D chair1;
gps::Model3D chair2;
gps::Model3D chair3;
gps::Model3D door2;
gps::Model3D door4;
gps::Model3D door3;
gps::Model3D grass;
gps::Model3D lamp2;
gps::Model3D bed2;

GLuint wallTexture;
GLuint lampTexture;
GLuint couchTexture;
GLuint bedTexture;
GLuint deskTexture;
GLuint sheflTexture;
GLuint bookShelfTexture;
GLuint houseWallTexture;
GLuint dirtTexture;
GLuint pavementTexture;
GLuint doorTexture;
GLuint fenceTexture;

GLfloat angle;

gps::Shader myBasicShader;
gps::Shader myFloorShader;
gps::Shader WallShader;
gps::Shader rainShader;

float windSpeed = 0.00f;

GLuint rainVAO, rainVBO;
struct Raindrop {
    glm::vec3 position;
};
bool rainEnabled = false;

std::vector<Raindrop> raindrops;

float rainMinX = 10.0f;
float rainMaxX = 6.0f;
float rainMinZ = 5.0f;
float rainMaxZ = -5.0f;
float rainHeight = 10.0f;

void initSkybox() {
    std::vector<const GLchar*> faces;
    faces.push_back("skybox/nx.png");
    faces.push_back("skybox/px.png");
    faces.push_back("skybox/py.png");
    faces.push_back("skybox/ny.png");
    faces.push_back("skybox/nz.png");
    faces.push_back("skybox/pz.png");
    mySkyBox.Load(faces);
}

void initSpotShadowMap() {
    glGenFramebuffers(1, &spotShadowFBO);

    glGenTextures(1, &spotDepthTexture);
    glBindTexture(GL_TEXTURE_2D, spotDepthTexture);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
        SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, spotShadowFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, spotDepthTexture, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void initSpotShadowMap2() {
    glGenFramebuffers(1, &spotShadowFBO2);

    glGenTextures(1, &spotDepthTexture2);
    glBindTexture(GL_TEXTURE_2D, spotDepthTexture2);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
        SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, spotShadowFBO2);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, spotDepthTexture2, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void initRainVAO() {
    GLfloat lineVertices[] = {
        0.0f, 0.0f, 0.0f,
        0.0f, -1.0f, 0.0f
    };

    glGenVertexArrays(1, &rainVAO);
    glBindVertexArray(rainVAO);

    glGenBuffers(1, &rainVBO);
    glBindBuffer(GL_ARRAY_BUFFER, rainVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(lineVertices), lineVertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (GLvoid*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void renderRain(gps::Shader shader) {
    shader.useShaderProgram();

    for (auto& r : raindrops) {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, r.position);


        float angle = glm::degrees(atan2(windSpeed, 0.1f));
        model = glm::rotate(model, glm::radians(-angle), glm::vec3(1.0f, 0.0f, 0.0f));

        model = glm::scale(model, glm::vec3(0.02f, 0.5f, 0.02f));

        glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        glBindVertexArray(rainVAO);
        glDrawArrays(GL_LINES, 0, 2);
        glBindVertexArray(0);
    }
}

GLuint ReadTextureFromFile(const char* file_name) {

    int x, y, n;
    int force_channels = 4;
    unsigned char* image_data = stbi_load(file_name, &x, &y, &n, force_channels);

    if (!image_data) {
        fprintf(stderr, "ERROR: could not load %s\n", file_name);
        return false;
    }

    if ((x & (x - 1)) != 0 || (y & (y - 1)) != 0) {
        fprintf(
            stderr, "WARNING: texture %s is not power-of-2 dimensions\n", file_name
        );
    }

    int width_in_bytes = x * 4;
    unsigned char* top = NULL;
    unsigned char* bottom = NULL;
    unsigned char temp = 0;
    int half_height = y / 2;

    for (int row = 0; row < half_height; row++) {

        top = image_data + row * width_in_bytes;
        bottom = image_data + (y - row - 1) * width_in_bytes;

        for (int col = 0; col < width_in_bytes; col++) {

            temp = *top;
            *top = *bottom;
            *bottom = temp;
            top++;
            bottom++;
        }
    }

    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_SRGB,
        x,
        y,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        image_data
    );
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);

    return textureID;
}

GLenum glCheckError_(const char* file, int line)
{
    GLenum errorCode;
    while ((errorCode = glGetError()) != GL_NO_ERROR) {
        std::string error;
        switch (errorCode) {
        case GL_INVALID_ENUM:
            error = "INVALID_ENUM";
            break;
        case GL_INVALID_VALUE:
            error = "INVALID_VALUE";
            break;
        case GL_INVALID_OPERATION:
            error = "INVALID_OPERATION";
            break;
        case GL_OUT_OF_MEMORY:
            error = "OUT_OF_MEMORY";
            break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:
            error = "INVALID_FRAMEBUFFER_OPERATION";
            break;
        }
        std::cout << error << " | " << file << " (" << line << ")" << std::endl;
    }
    return errorCode;
}
#define glCheckError() glCheckError_(__FILE__, __LINE__)

void windowResizeCallback(GLFWwindow* window, int width, int height) {
    fprintf(stdout, "Window resized! New width: %d , and height: %d\n", width, height);

    glViewport(0, 0, width, height);

    if (height != 0) {
        projection = glm::perspective(glm::radians(45.0f), (float)width / (float)height, 0.1f, 20.0f);

        GLint projectionLoc = glGetUniformLocation(myBasicShader.shaderProgram, "projection");
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
    }
}

void keyboardCallback(GLFWwindow* window, int key, int scancode, int action, int mode) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
    if (key == GLFW_KEY_M && action == GLFW_PRESS) {
        wireframeView = !wireframeView;

        if (wireframeView) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        }
        else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        }
    }

    if (key >= 0 && key < 1024) {
        if (action == GLFW_PRESS) {
            pressedKeys[key] = true;
        }
        else if (action == GLFW_RELEASE) {
            pressedKeys[key] = false;
        }
    }
    if (key == GLFW_KEY_R && action == GLFW_PRESS) {
        rainEnabled = !rainEnabled;
    }

    if (key == GLFW_KEY_2 && action == GLFW_PRESS) {
        windSpeed += 0.02f;
        std::cout << "Wind Speed: " << windSpeed << std::endl;
    }

    if (key == GLFW_KEY_1 && action == GLFW_PRESS) {
        windSpeed -= 0.02f;
        std::cout << "Wind Speed: " << windSpeed << std::endl;
    }
}

void loadTriangleData() {
    glGenVertexArrays(1, &objectVAO);
    glBindVertexArray(objectVAO);

    glGenBuffers(1, &verticesVBO);
    glBindBuffer(GL_ARRAY_BUFFER, verticesVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertexData), vertexData, GL_STATIC_DRAW);

    glGenBuffers(1, &verticesEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, verticesEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(vertexIndices), vertexIndices, GL_STATIC_DRAW);

    GLsizei stride = 8 * sizeof(GLfloat);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(6 * sizeof(GLfloat)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

bool mousePressed = false;

void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mousePressed = true;
        }
        else if (action == GLFW_RELEASE) {
            mousePressed = false;
            firstMouse = true;
        }
    }
}

void mouseCallback(GLFWwindow* window, double xpos, double ypos) {
    if (!mousePressed) return;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = -(xpos - lastX);
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    float sensitivity = 0.1f;
    xoffset *= sensitivity;
    yoffset *= sensitivity;

    yaw += xoffset;
    pitch += yoffset;

    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    myCamera.rotate(pitch, yaw);

    view = myCamera.getViewMatrix();
    myBasicShader.useShaderProgram();
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

void processMovement() {
    if (pressedKeys[GLFW_KEY_W]) {
        myCamera.move(gps::MOVE_FORWARD, cameraSpeed);
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_S]) {
        myCamera.move(gps::MOVE_BACKWARD, cameraSpeed);
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_A]) {
        myCamera.move(gps::MOVE_LEFT, cameraSpeed);
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_D]) {
        myCamera.move(gps::MOVE_RIGHT, cameraSpeed);
        view = myCamera.getViewMatrix();
        myBasicShader.useShaderProgram();
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_Q]) {
        angle -= 1.0f;
        roomAngle -= 1.0f;
        model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }

    if (pressedKeys[GLFW_KEY_E]) {
        angle += 1.0f;
        roomAngle += 1.0f;
        model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0, 1, 0));
        normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    }
    if (pressedKeys[GLFW_KEY_T] && pressedKeys[GLFW_KEY_UP]) {
        tableAngle += 1.0f;

    }
    if (pressedKeys[GLFW_KEY_T] && pressedKeys[GLFW_KEY_DOWN]) {
        tableAngle -= 1.0f;

    }
}

void initOpenGLWindow() {
    myWindow.Create(1024, 768, "OpenGL Project Core");
}

void setWindowCallbacks() {
    glfwSetMouseButtonCallback(myWindow.getWindow(), mouseButtonCallback);

    glfwSetWindowSizeCallback(myWindow.getWindow(), windowResizeCallback);
    glfwSetKeyCallback(myWindow.getWindow(), keyboardCallback);
    glfwSetCursorPosCallback(myWindow.getWindow(), mouseCallback);
}

void initOpenGLState() {
    glClearColor(0.7f, 0.7f, 0.7f, 1.0f);
    glViewport(0, 0, myWindow.getWindowDimensions().width, myWindow.getWindowDimensions().height);
    glEnable(GL_FRAMEBUFFER_SRGB);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
}

void initModels() {
    house.LoadModel("finalObj/houseMerged.obj");
    fence.LoadModel("finalObj/fence.obj");
    door1.LoadModel("finalObj/Door1.obj");
    table.LoadModel("finalObj/Table.obj");
    pavement.LoadModel("finalObj/pavement.obj");
    floor1.LoadModel("finalObj/floor.obj");
    desk.LoadModel("finalObj/desk.obj");
    gazon2.LoadModel("finalObj/gazon2.obj");
    gazon1.LoadModel("finalObj/gazon1.obj");
    separator.LoadModel("finalObj/separator.obj");
    separator2.LoadModel("finalObj/separator2.obj");
    spotlight.LoadModel("finalObj/spotlight2dr.obj");
    lampaSufr.LoadModel("finalObj/lampaSufr.obj");
    bed1.LoadModel("finalObj/bed1.obj");
    couch.LoadModel("finalObj/couch.obj");
    bowl.LoadModel("finalObj/bowl.obj");
    chair1.LoadModel("finalObj/chair1.obj");
    chair2.LoadModel("finalObj/chair2.obj");
    chair3.LoadModel("finalObj/chair3.obj");
    door2.LoadModel("finalObj/Door2.obj");
    door3.LoadModel("finalObj/Door3.obj");
    door4.LoadModel("finalObj/Door4.obj");
    lamp2.LoadModel("finalObj/lamp2.obj");
    bed2.LoadModel("finalObj/bed2.obj");
}

void initShaders() {
    myBasicShader.loadShader(
        "shaders/basic.vert",
        "shaders/basic.frag");

    rainShader.loadShader(
        "shaders/rain.vert",
        "shaders/rain.frag");

    skyboxShader.loadShader(
        "shaders/skyboxShader.vert",
        "shaders/skyboxShader.frag");
    skyboxShader.useShaderProgram();

    depthMapShader.loadShader
    ("shaders/depthMap.vert",
     "shaders/depthMap.frag");

}

void drawObjects(gps::Shader shader, bool depthPass) {
    shader.useShaderProgram();

    glm::mat4 modelMat = glm::rotate(glm::mat4(1.0f), glm::radians(roomAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    glUniformMatrix4fv(glGetUniformLocation(shader.shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(modelMat));

    if (!depthPass) {
        glm::mat3 normalMatrix = glm::mat3(glm::inverseTranspose(view * modelMat));
        glUniformMatrix3fv(glGetUniformLocation(shader.shaderProgram, "normalMatrix"), 1, GL_FALSE, glm::value_ptr(normalMatrix));
    }

    pavement.Draw(shader);
    table.Draw(shader);
    door1.Draw(shader);
    chair.Draw(shader);
    floor1.Draw(shader);
    desk.Draw(shader);
    gazon1.Draw(shader);
    gazon2.Draw(shader);
    separator.Draw(shader);
    separator2.Draw(shader);
    spotlight.Draw(shader);
    roof.Draw(shader);
    lampaSufr.Draw(shader);
    bed1.Draw(shader);
    couch.Draw(shader);
    bowl.Draw(shader);
    chair1.Draw(shader);
    chair2.Draw(shader);
    chair3.Draw(shader);
    lamp2.Draw(shader);
    bed2.Draw(shader);
    door2.Draw(shader);
    door3.Draw(shader);
    door4.Draw(shader);
    grass.Draw(shader);

    fence.Draw(shader);
    house.Draw(shader);
}

void initUniforms() {
    myBasicShader.useShaderProgram();

    model = glm::rotate(glm::mat4(1.0f), glm::radians(angle), glm::vec3(0.0f, 1.0f, 0.0f));
    modelLoc = glGetUniformLocation(myBasicShader.shaderProgram, "model");

    view = myCamera.getViewMatrix();
    viewLoc = glGetUniformLocation(myBasicShader.shaderProgram, "view");
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    normalMatrix = glm::mat3(glm::inverseTranspose(view * model));
    normalMatrixLoc = glGetUniformLocation(myBasicShader.shaderProgram, "normalMatrix");

    projection = glm::perspective(glm::radians(45.0f),
        (float)myWindow.getWindowDimensions().width / (float)myWindow.getWindowDimensions().height,
        0.1f, 20.0f);
    projectionLoc = glGetUniformLocation(myBasicShader.shaderProgram, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    lightDir = glm::vec3(2.0f, 2.0f, 2.0f);
    lightDirLoc = glGetUniformLocation(myBasicShader.shaderProgram, "lightDir");
    glUniform3fv(lightDirLoc, 1, glm::value_ptr(lightDir));

    lightColor = glm::vec3(3.0f, 3.0f, 3.0f);
    lightColorLoc = glGetUniformLocation(myBasicShader.shaderProgram, "lightColor");
    glUniform3fv(lightColorLoc, 1, glm::value_ptr(lightColor));

    glm::vec3 spotLightPos = glm::vec3(0.206211f, 2.0f, -2.84069f);
    glm::vec3 spotLightDir = glm::vec3(0.0f, -1.0f, 0.2f);

    glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightPos"), 1, glm::value_ptr(globalSpotLightPos));
    glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightDir"), 1, glm::value_ptr(globalSpotLightDir));
    glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightColor"), 1, glm::value_ptr(globalSpotLightColor));

    glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightCutoff"), glm::cos(glm::radians(30.0f)));
    glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightOuterCutoff"), glm::cos(glm::radians(45.0f)));

}

void renderModel(gps::Model3D& modelObj, gps::Shader& shader) {
    shader.useShaderProgram();

    glm::mat4 model = glm::mat4(1.0f);


    model = glm::rotate(model, glm::radians(roomAngle), glm::vec3(0.0f, 1.0f, 0.0f));

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(glm::mat3(glm::inverseTranspose(view * model))));

    modelObj.Draw(shader);
}

void renderModelWithText(gps::Model3D& modelObj, gps::Shader& shader, GLuint textureID) {
    shader.useShaderProgram();

    glm::mat4 model = glm::mat4(1.0f);

    model = glm::rotate(model, glm::radians(roomAngle), glm::vec3(0.0f, 1.0f, 0.0f));

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));


    glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(glm::mat3(glm::inverseTranspose(model))));


    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    glUniform1i(glGetUniformLocation(shader.shaderProgram, "diffuseTexture"), 0);

    modelObj.Draw(shader);
}


void renderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    mySkyBox.Draw(skyboxShader, view, projection);

    renderModel(pavement, myBasicShader);
    renderModel(table, myBasicShader);
    renderModel(door1, myBasicShader);
    renderModel(chair, myBasicShader);
    renderModel(floor1, myBasicShader);

    renderModel(desk, myBasicShader);
    renderModelWithText(fence, myBasicShader, fenceTexture);
    renderModel(house, myBasicShader);
    renderModel(gazon1, myBasicShader);
    renderModel(gazon2, myBasicShader);
    renderModel(separator, myBasicShader);
    renderModel(separator2, myBasicShader);
    renderModel(spotlight, myBasicShader);
    renderModel(roof, myBasicShader);
    renderModel(lampaSufr, myBasicShader);
    renderModel(bed1, myBasicShader);
    renderModel(couch, myBasicShader);
    renderModel(bowl, myBasicShader);
    renderModel(chair1, myBasicShader);
    renderModel(chair2, myBasicShader);
    renderModel(chair3, myBasicShader);
    renderModel(lamp2, myBasicShader);
    renderModel(bed2, myBasicShader);
    renderModel(door2, myBasicShader);
    renderModel(door3, myBasicShader);
    renderModel(door4, myBasicShader);
    renderModel(grass, myBasicShader);
}

void cleanup() {
    myWindow.Delete();

}

void updateRain() {
    for (auto& r : raindrops) {
        r.position.y -= 0.1f;

        r.position.x += windSpeed;

        bool hitGround = r.position.y < 0.0f;
        bool tooFarRight = r.position.x > (rainMaxX + 5.0f);
        bool tooFarLeft = r.position.x < (rainMinX - 5.0f);

        if (hitGround || tooFarRight || tooFarLeft) {
            r.position.y = rainHeight;

            float randomX = (rand() % 100) / 100.0f;
            float randomZ = (rand() % 100) / 100.0f;

            r.position.x = rainMinX + randomX * (rainMaxX - rainMinX);
            r.position.z = rainMinZ + randomZ * (rainMaxZ - rainMinZ);
        }
    }
}

void initShadowMap() {
    glGenFramebuffers(1, &shadowMapFBO);

    glGenTextures(1, &depthMapTexture);
    glBindTexture(GL_TEXTURE_2D, depthMapTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
        SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTexture, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void drawScene(gps::Shader& shader, bool depthPass) {
    shader.useShaderProgram();

    glm::mat4 baseModel = glm::rotate(glm::mat4(1.0f), glm::radians(roomAngle), glm::vec3(0.0f, 1.0f, 0.0f));

    GLint modelLoc = glGetUniformLocation(shader.shaderProgram, "model");
    GLint normalMatrixLoc = glGetUniformLocation(shader.shaderProgram, "normalMatrix");
    GLint isLightLoc = glGetUniformLocation(shader.shaderProgram, "isLightSource");

    auto drawObj = [&](gps::Model3D& obj, GLuint texID = 0, bool isLight = false) {
        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(baseModel));

        if (!depthPass && normalMatrixLoc >= 0) {
            glm::mat3 normalMatrix = glm::mat3(glm::inverseTranspose(view * baseModel));
            glUniformMatrix3fv(normalMatrixLoc, 1, GL_FALSE, glm::value_ptr(normalMatrix));
        }

        if (texID != 0) {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texID);
            glUniform1i(glGetUniformLocation(shader.shaderProgram, "diffuseTexture"), 0);
        }

        if (isLightLoc >= 0) {
            glUniform1i(isLightLoc, isLight ? 1 : 0);
        }

        obj.Draw(shader);
        };

    drawObj(pavement, pavementTexture);
    drawObj(table);
    drawObj(door1, doorTexture);
    drawObj(chair);
    drawObj(floor1, texture);
    drawObj(desk, deskTexture);
    drawObj(gazon1);
    drawObj(gazon2);
    drawObj(separator);
    drawObj(separator2);
    drawObj(fence, fenceTexture);
    drawObj(house, houseWallTexture);
    drawObj(bed1);
    drawObj(couch);
    drawObj(roof);
    drawObj(bowl);
    drawObj(chair1);
    drawObj(chair2);
    drawObj(chair3);
    drawObj(door2);
    drawObj(door3);
    drawObj(door4);
    drawObj(grass);
    drawObj(bed2);

    drawObj(lampaSufr, lampTexture, true);
    drawObj(lamp2, lampTexture, true);
}
int main(int argc, const char* argv[]) {

    try {
        initOpenGLWindow();
    }
    catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    loadTriangleData();

    //texture = ReadTextureFromFile("textures/floor.jpg");
    //wallTexture = ReadTextureFromFile("textures/wall_texture.jpg");
    //bedTexture = ReadTextureFromFile("models/bed/10236_Master_Bed_King_Size_v1_Diffuse.jpg");
    //deskTexture = ReadTextureFromFile("models/desk/10240_Office_Desk_v2_Diffuse.jpg");
    //houseWallTexture = ReadTextureFromFile("models/houseWall/wallTexture.jpg");
    //dirtTexture = ReadTextureFromFile("textures/soil.jpg");
    //pavementTexture = ReadTextureFromFile("textures/paving.jpg");
    //doorTexture = ReadTextureFromFile("textures/10057_wooden_door_v1_diffuse.jpg");
    fenceTexture = ReadTextureFromFile("textures/fence.jpg");
    //lampTexture = ReadTextureFromFile("models/lamp/11824_ceiling_fixture_v1_diffuse.jpg");

    initOpenGLState();
    initModels();

    initShaders();
    initUniforms();
    setWindowCallbacks();

    initRainVAO();
    initSkybox();

    initShadowMap();
    initSpotShadowMap();
    initSpotShadowMap2();

    for (int i = 0; i < 2000; i++) {
        float randomX = (rand() % 100) / 100.0f;
        float randomZ = (rand() % 100) / 100.0f;
        float randomYOffset = (rand() % 500) / 50.0f;
        raindrops.push_back({ glm::vec3(
            rainMinX + randomX * (rainMaxX - rainMinX),
            rainHeight - randomYOffset,
            rainMinZ + randomZ * (rainMaxZ - rainMinZ)
        ) });
    }

    glCheckError();

    while (!glfwWindowShouldClose(myWindow.getWindow())) {

        processMovement();

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, shadowMapFBO);
        glClear(GL_DEPTH_BUFFER_BIT);

        depthMapShader.useShaderProgram();

        glm::mat4 lightProjection = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 1.0f, 30.0f);
        glm::mat4 lightView = glm::lookAt(lightDir * 5.0f, glm::vec3(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        glm::mat4 lightSpaceMatrix = lightProjection * lightView;

        glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));

        drawScene(depthMapShader, true);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, spotShadowFBO);
        glClear(GL_DEPTH_BUFFER_BIT);

        depthMapShader.useShaderProgram();

        glm::mat4 spotProjection = glm::perspective(glm::radians(90.0f), (float)SHADOW_WIDTH / SHADOW_HEIGHT, 0.1f, 25.0f);

        glm::mat4 spotView = glm::lookAt(
            globalSpotLightPos,
            globalSpotLightPos + globalSpotLightDir,
            glm::vec3(1.0, 0.0, 0.0)
        );
        glm::mat4 spotLightSpaceMatrix = spotProjection * spotView;

        glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(spotLightSpaceMatrix));

        drawScene(depthMapShader, true);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        glViewport(0, 0, SHADOW_WIDTH, SHADOW_HEIGHT);
        glBindFramebuffer(GL_FRAMEBUFFER, spotShadowFBO2);
        glClear(GL_DEPTH_BUFFER_BIT);

        depthMapShader.useShaderProgram();

        glm::mat4 spotView2 = glm::lookAt(
            globalSpotLightPos2,
            globalSpotLightPos2 + globalSpotLightDir2,
            glm::vec3(1.0, 0.0, 0.0)
        );
        glm::mat4 spotLightSpaceMatrix2 = spotProjection * spotView2;

        glUniformMatrix4fv(glGetUniformLocation(depthMapShader.shaderProgram, "lightSpaceMatrix"), 1, GL_FALSE, glm::value_ptr(spotLightSpaceMatrix2));

        drawScene(depthMapShader, true);
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        int w, h;
        glfwGetFramebufferSize(myWindow.getWindow(), &w, &h);
        glViewport(0, 0, w, h);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        myBasicShader.useShaderProgram();

        glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "lightSpaceTrMatrix"), 1, GL_FALSE, glm::value_ptr(lightSpaceMatrix));
        glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightSpaceTrMatrix"), 1, GL_FALSE, glm::value_ptr(spotLightSpaceMatrix));
        glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightSpaceTrMatrix2"), 1, GL_FALSE, glm::value_ptr(spotLightSpaceMatrix2));

        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, depthMapTexture);
        glUniform1i(glGetUniformLocation(myBasicShader.shaderProgram, "shadowMap"), 1);

        glActiveTexture(GL_TEXTURE2);
        glBindTexture(GL_TEXTURE_2D, spotDepthTexture);
        glUniform1i(glGetUniformLocation(myBasicShader.shaderProgram, "spotShadowMap"), 2);

        glActiveTexture(GL_TEXTURE3);
        glBindTexture(GL_TEXTURE_2D, spotDepthTexture2);
        glUniform1i(glGetUniformLocation(myBasicShader.shaderProgram, "spotShadowMap2"), 3);

        view = myCamera.getViewMatrix();
        glUniformMatrix4fv(glGetUniformLocation(myBasicShader.shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));

        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightPos"), 1, glm::value_ptr(globalSpotLightPos));
        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightDir"), 1, glm::value_ptr(globalSpotLightDir));
        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightColor"), 1, glm::value_ptr(globalSpotLightColor));
        glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightCutoff"), glm::cos(glm::radians(globalSpotInnerAngle)));
        glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightOuterCutoff"), glm::cos(glm::radians(globalSpotOuterAngle)));

        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightPos2"), 1, glm::value_ptr(globalSpotLightPos2));
        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightDir2"), 1, glm::value_ptr(globalSpotLightDir2));
        glUniform3fv(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightColor2"), 1, glm::value_ptr(globalSpotLightColor2));
        glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightCutoff2"), glm::cos(glm::radians(globalSpotInnerAngle2)));
        glUniform1f(glGetUniformLocation(myBasicShader.shaderProgram, "spotLightOuterCutoff2"), glm::cos(glm::radians(globalSpotOuterAngle2)));

        drawScene(myBasicShader, false);

        mySkyBox.Draw(skyboxShader, view, projection);

        if (rainEnabled) {
            updateRain();
            renderRain(rainShader);
        }

        glfwPollEvents();
        glfwSwapBuffers(myWindow.getWindow());
        glCheckError();
    }

    cleanup();
    return EXIT_SUCCESS;
}