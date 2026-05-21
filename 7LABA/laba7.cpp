#define GLEW_DLL
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Model.h"

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

glm::vec3 cameraPos = glm::vec3(0.0f, 4.0f, 12.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, -0.2f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float yaw = -90.0f, pitch = 0.0f, lastX = 400, lastY = 300;
bool firstMouse = true;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float movePortal = 0.0f;
float moveTable = 0.0f;
float moveSpindle = 0.0f;

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    //управление камерой (wasd)
    float cameraSpeed = 5.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos += cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= cameraSpeed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * cameraSpeed;
    float moveSpeed = 2.0f * deltaTime;
    //управление порталом (стрелочки вверх вниз)
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)   movePortal += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) movePortal -= moveSpeed;
    if (movePortal > 3.0f) movePortal = 3.0f;
    if (movePortal < -3.0f) movePortal = -3.0f;
    //управление столиком (стрелки вправо влево)
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  moveTable += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) moveTable -= moveSpeed;
    if (moveTable > 2.0f) moveTable = 2.0f;
    if (moveTable < -2.0f) moveTable = -2.0f;
    //управление шпинделем (z/x)
    if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS) moveSpindle += moveSpeed;
    if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) moveSpindle -= moveSpeed;
    if (moveSpindle > 1.0f) moveSpindle = 1.0f;
    if (moveSpindle < -0.5f) moveSpindle = -0.5f;
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) { lastX = (float)xpos; lastY = (float)ypos; firstMouse = false; }
    float xoff = (float)xpos - lastX; float yoff = lastY - (float)ypos;
    lastX = (float)xpos; lastY = (float)ypos;
    yaw += xoff * 0.1f; pitch += yoff * 0.1f;
    if (pitch > 89.0f) pitch = 89.0f; if (pitch < -89.0f) pitch = -89.0f;
    glm::vec3 f;
    f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    f.y = sin(glm::radians(pitch));
    f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    cameraFront = glm::normalize(f);
}

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Lab 7 - CNC Router", NULL, NULL);
    glfwMakeContextCurrent(window);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glewInit();
    glEnable(GL_DEPTH_TEST);

    Shader ourShader("vertex_shader.glsl", "fragment_shader.glsl");

    Model stanina("stanina.obj");
    Model portal("portal.obj");
    Model table("table.obj");
    Model spindle("spindle.obj");

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        ourShader.use();

        ourShader.setVec3("lightPos", glm::vec3(1.2f, 5.0f, 2.0f));
        ourShader.setVec3("viewPos", cameraPos);
        ourShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f));
        ourShader.setVec3("objectColor", glm::vec3(0.6f, 0.6f, 0.6f));

        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        glm::mat4 mStanina = glm::mat4(1.0f);
        ourShader.setMat4("model", mStanina);
        stanina.Draw(ourShader);

        glm::mat4 mPortal = glm::translate(mStanina, glm::vec3(0.0f, 0.0f, movePortal));
        ourShader.setMat4("model", mPortal);
        portal.Draw(ourShader);

        glm::mat4 mTable = glm::translate(mPortal, glm::vec3(moveTable, 0.0f, 0.0f));
        ourShader.setMat4("model", mTable);
        table.Draw(ourShader);

        glm::mat4 mSpindle = glm::translate(mTable, glm::vec3(0.0f, moveSpindle, 0.0f));
        ourShader.setMat4("model", mSpindle);
        spindle.Draw(ourShader);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    glfwTerminate();
    return 0;
}