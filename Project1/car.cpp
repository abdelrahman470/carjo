#include "car.h"
#include "renderer.h"

// ==================== CALLBACKS =======================================================
void framebuffer_size_callback(GLFWwindow* w, int width, int height) {
    glViewport(0, 0, width, height);
}

void key_callback(GLFWwindow* w, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(w, true);
    if (key == GLFW_KEY_C && action == GLFW_PRESS)
        camMode = (camMode + 1) % 2;
    if (key == GLFW_KEY_T && action == GLFW_PRESS) {
        isNight = !isNight;
        dayTime = isNight ? 0.0f : 0.5f;
    }
}

void processKeys(GLFWwindow* w) {
    keyUp = glfwGetKey(w, GLFW_KEY_UP) == GLFW_PRESS || glfwGetKey(w, GLFW_KEY_W) == GLFW_PRESS;
    keyDown = glfwGetKey(w, GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey(w, GLFW_KEY_S) == GLFW_PRESS;
    keyLeft = glfwGetKey(w, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(w, GLFW_KEY_A) == GLFW_PRESS;
    keyRight = glfwGetKey(w, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(w, GLFW_KEY_D) == GLFW_PRESS;
    keySpace = glfwGetKey(w, GLFW_KEY_SPACE) == GLFW_PRESS;
}

void mouse_button_callback(GLFWwindow* w, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        mouseDown = (action == GLFW_PRESS);
        firstMouse = true;
    }
}

void cursor_pos_callback(GLFWwindow* w, double xpos, double ypos) {
    if (!mouseDown) return;
    if (firstMouse) { lastMouseX = (float)xpos; firstMouse = false; return; }
    float dx = ((float)xpos - lastMouseX) * 0.4f;
    lastMouseX = (float)xpos;
    camYawOff += dx;
    if (camYawOff > 360.0f) camYawOff -= 360.0f;
    if (camYawOff < -360.0f) camYawOff += 360.0f;
}

void scroll_callback(GLFWwindow* w, double xoffset, double yoffset) {
    camDist -= (float)yoffset * 0.8f;
    camDist = glm::clamp(camDist, 3.0f, 25.0f);
}

// ==================== CAR DRAW ========================================================
void drawCar(float yaw, glm::vec3 pos, float wRot, float steer,
    unsigned int bodyTex, unsigned int wTex)
{
    glm::mat4 base = glm::translate(glm::mat4(1.0f), pos);
    base = glm::rotate(base, glm::radians(yaw), glm::vec3(0, 1, 0));

    // Chassis
    setColor(0.12f, 0.12f, 0.12f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.22f, 0)),
        glm::vec3(2.0f, 0.18f, 4.2f)));
    boxMesh.draw();

    // Body
    setTex(bodyTex);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.62f, 0.1f)),
        glm::vec3(1.9f, 0.52f, 3.6f)));
    boxMesh.draw();

    // Hood
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.75f, -1.3f)),
        glm::vec3(1.9f, 0.28f, 1.2f)));
    boxMesh.draw();

    // Trunk
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.75f, 1.5f)),
        glm::vec3(1.9f, 0.28f, 0.8f)));
    boxMesh.draw();

    // Cabin
    setColor(0.18f, 0.45f, 0.75f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.22f, 0.25f)),
        glm::vec3(1.72f, 0.62f, 1.9f)));
    boxMesh.draw();

    // Windows
    setColor(0.4f, 0.65f, 0.9f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0.87f, 1.25f, 0.25f)),
        glm::vec3(0.06f, 0.42f, 1.5f)));
    boxMesh.draw();
    setModel(glm::scale(glm::translate(base, glm::vec3(-0.87f, 1.25f, 0.25f)),
        glm::vec3(0.06f, 0.42f, 1.5f)));
    boxMesh.draw();

    // Bumpers
    setColor(0.1f, 0.1f, 0.1f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.38f, -2.12f)),
        glm::vec3(1.9f, 0.3f, 0.18f)));
    boxMesh.draw();
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.38f, 2.12f)),
        glm::vec3(1.9f, 0.3f, 0.18f)));
    boxMesh.draw();

    // Grille
    setColor(0.08f, 0.08f, 0.08f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.62f, -2.05f)),
        glm::vec3(1.3f, 0.28f, 0.1f)));
    boxMesh.draw();

    // Headlights
    setColor(1.0f, 0.98f, 0.75f);
    for (float sx : {-0.68f, 0.68f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.65f, -2.06f)),
            glm::vec3(0.38f, 0.22f, 0.08f)));
        boxMesh.draw();
    }

    // Taillights
    setColor(0.95f, 0.08f, 0.08f);
    for (float sx : {-0.68f, 0.68f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.65f, 2.06f)),
            glm::vec3(0.38f, 0.22f, 0.08f)));
        boxMesh.draw();
    }

    // Mirrors
    setColor(0.1f, 0.1f, 0.1f);
    for (float sx : {-1.05f, 1.05f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 1.1f, -0.5f)),
            glm::vec3(0.12f, 0.15f, 0.35f)));
        boxMesh.draw();
    }

    // Wheels
    struct WP { float x, z; bool front; };
    WP wps[4] = {
        {-1.02f,-1.35f,true}, { 1.02f,-1.35f,true},
        {-1.02f, 1.35f,false},{ 1.02f, 1.35f,false}
    };
    for (auto& wp : wps) {
        glm::mat4 wb = glm::translate(base, glm::vec3(wp.x, 0.38f, wp.z));
        if (wp.front)
            wb = glm::rotate(wb, glm::radians(steer), glm::vec3(0, 1, 0));
        glm::mat4 wm = glm::rotate(wb, glm::radians(wRot), glm::vec3(1, 0, 0));
        wm = glm::rotate(wm, glm::radians(90.0f), glm::vec3(0, 0, 1));

        setColor(0.08f, 0.08f, 0.08f);
        setModel(wm); wheelMesh.draw();

        setColor(0.7f, 0.7f, 0.75f);
        glm::mat4 hub = glm::rotate(wb, glm::radians(wRot), glm::vec3(1, 0, 0));
        hub = glm::rotate(hub, glm::radians(90.0f), glm::vec3(0, 0, 1));
        hub = glm::scale(hub, glm::vec3(0.5f, 0.3f, 0.5f));
        setModel(hub); wheelMesh.draw();
    }
}

// ==================== CAR UPDATE ======================================================
void updateCar(float dt) {
    if (keyUp) {
        carSpeed += CAR_ACCEL * dt;
        if (carSpeed > MAX_SPEED) carSpeed = MAX_SPEED;
    }
    else if (keyDown) {
        carSpeed -= CAR_BRAKE_F * dt;
        if (carSpeed < -MAX_SPEED * 0.5f) carSpeed = -MAX_SPEED * 0.5f;
    }
    else {
        if (carSpeed > 0) { carSpeed -= FRICTION * dt; if (carSpeed < 0) carSpeed = 0; }
        if (carSpeed < 0) { carSpeed += FRICTION * dt; if (carSpeed > 0) carSpeed = 0; }
    }

    if (keySpace) {
        if (carSpeed > 0) { carSpeed -= 55.0f * dt; if (carSpeed < 0) carSpeed = 0; }
        if (carSpeed < 0) { carSpeed += 55.0f * dt; if (carSpeed > 0) carSpeed = 0; }
    }

    float turnFactor = carSpeed / MAX_SPEED;
    if (fabsf(turnFactor) > 0.05f) {
        if (keyRight) carYaw -= TURN_SPD * turnFactor * dt;
        if (keyLeft)  carYaw += TURN_SPD * turnFactor * dt;
    }

    float targetSteer = 0.0f;
    if (keyLeft && fabsf(turnFactor) > 0.05f) targetSteer = 30.0f;
    if (keyRight && fabsf(turnFactor) > 0.05f) targetSteer = -30.0f;
    steerAngle += (targetSteer - steerAngle) * 8.0f * dt;

    float rad = glm::radians(carYaw);
    carPos += glm::vec3(-sinf(rad), 0, -cosf(rad)) * carSpeed * dt;

    wheelAngle += carSpeed * dt * 60.0f;

    float treeX[2] = { -20.0f, 20.0f };
    float baseZ2 = floorf(carPos.z / TREE_SPACING) * TREE_SPACING;
    for (int i = -2; i < TREE_COUNT; i++) {
        float tz = baseZ2 + i * TREE_SPACING;

        for (int s = 0; s < 2; s++) {
            float dx = carPos.x - treeX[s];
            float dz = carPos.z - tz;
            float dist = sqrtf(dx * dx + dz * dz);

            if (dist < 3.3f) {
                float nx = dx / dist, nz = dz / dist;
                carPos.x = treeX[s] + nx * 3.4f;
                carPos.z = tz + nz * 3.4f;
                carSpeed *= -0.03f;
            }
        }
    }

    const float BORDER = 20.0f;
    if (carPos.x > BORDER) { carPos.x = BORDER; carSpeed *= -0.03f; }
    if (carPos.x < -BORDER) { carPos.x = -BORDER; carSpeed *= -0.03f; }
}