#include "car.h"
#include "renderer.h"
#include "world.h"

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
        // Flip the target; updateCar() eases dayBlend toward it for a smooth sunset.
        dayTarget = (dayTarget < 0.5f) ? 1.0f : 0.0f;
    }
    if (key == GLFW_KEY_L && action == GLFW_PRESS)
        headlightsOn = !headlightsOn;   // manual headlight switch
    if (key == GLFW_KEY_R && action == GLFW_PRESS && gameState == 1)
        resetGame();   // restart after a crash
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
    // Body lean: nose dive/squat (pitch) and bank into turns (roll)
    base = glm::rotate(base, glm::radians(carPitch), glm::vec3(1, 0, 0));
    base = glm::rotate(base, glm::radians(carRoll), glm::vec3(0, 0, 1));

    // ---- Lower chassis slab ----
    setColor(0.07f, 0.07f, 0.08f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.30f, 0)),
        glm::vec3(2.10f, 0.34f, 4.5f)));
    boxMesh.draw();

    // ---- Side skirts ----
    setColor(0.05f, 0.05f, 0.06f);
    for (float sx : {-1.03f, 1.03f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.34f, 0.2f)),
            glm::vec3(0.12f, 0.20f, 3.1f)));
        boxMesh.draw();
    }

    // ---- Main body (glossy paint) ----
    setTex(bodyTex);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.60f, 0.15f)),
        glm::vec3(2.00f, 0.50f, 4.0f)));
    boxMesh.draw();

    // ---- Hood (sloped toward the nose) ----
    {
        glm::mat4 hood = glm::rotate(glm::translate(base, glm::vec3(0, 0.84f, -1.45f)),
            glm::radians(-7.0f), glm::vec3(1, 0, 0));
        setModel(glm::scale(hood, glm::vec3(1.94f, 0.20f, 1.5f)));
        boxMesh.draw();
    }

    // ---- Nose + front splitter ----
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.66f, -2.02f)),
        glm::vec3(1.92f, 0.42f, 0.5f)));   // nose (paint)
    boxMesh.draw();
    setColor(0.05f, 0.05f, 0.06f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.40f, -2.18f)),
        glm::vec3(2.0f, 0.14f, 0.45f)));   // splitter
    boxMesh.draw();

    // ---- Rear deck (slight rise) ----
    setTex(bodyTex);
    {
        glm::mat4 deck = glm::rotate(glm::translate(base, glm::vec3(0, 0.86f, 1.6f)),
            glm::radians(4.0f), glm::vec3(1, 0, 0));
        setModel(glm::scale(deck, glm::vec3(1.94f, 0.18f, 1.1f)));
        boxMesh.draw();
    }

    // ---- Cabin body + roof ----
    setTex(bodyTex);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.12f, 0.35f)),
        glm::vec3(1.74f, 0.5f, 1.8f)));
    boxMesh.draw();
    setColor(0.10f, 0.10f, 0.12f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.42f, 0.35f)),
        glm::vec3(1.58f, 0.10f, 1.7f)));   // roof panel
    boxMesh.draw();

    // ---- Windshield + rear glass (angled) ----
    setColor(0.22f, 0.42f, 0.58f);
    {
        glm::mat4 wsh = glm::rotate(glm::translate(base, glm::vec3(0, 1.22f, -0.62f)),
            glm::radians(32.0f), glm::vec3(1, 0, 0));
        setModel(glm::scale(wsh, glm::vec3(1.5f, 0.95f, 0.06f)));
        boxMesh.draw();
        glm::mat4 rgl = glm::rotate(glm::translate(base, glm::vec3(0, 1.22f, 1.32f)),
            glm::radians(-34.0f), glm::vec3(1, 0, 0));
        setModel(glm::scale(rgl, glm::vec3(1.5f, 0.9f, 0.06f)));
        boxMesh.draw();
    }

    // ---- Side windows ----
    setColor(0.28f, 0.48f, 0.62f);
    for (float sx : {-0.85f, 0.85f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 1.26f, 0.35f)),
            glm::vec3(0.05f, 0.40f, 1.35f)));
        boxMesh.draw();
    }

    // ---- Mirrors ----
    setColor(0.05f, 0.05f, 0.06f);
    for (float sx : {-1.06f, 1.06f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 1.12f, -0.55f)),
            glm::vec3(0.14f, 0.14f, 0.32f)));
        boxMesh.draw();
    }

    // ---- Rear wing / spoiler ----
    setColor(0.05f, 0.05f, 0.06f);
    for (float sx : {-0.72f, 0.72f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 1.22f, 2.0f)),
            glm::vec3(0.10f, 0.42f, 0.22f)));   // uprights
        boxMesh.draw();
    }
    setColor(0.09f, 0.09f, 0.10f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.46f, 2.05f)),
        glm::vec3(1.9f, 0.08f, 0.5f)));         // wing blade
    boxMesh.draw();

    // ---- Rear bumper + exhausts ----
    setColor(0.07f, 0.07f, 0.08f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.45f, 2.22f)),
        glm::vec3(2.0f, 0.4f, 0.2f)));
    boxMesh.draw();
    setColor(0.55f, 0.55f, 0.6f);
    for (float sx : {-0.5f, 0.5f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.30f, 2.34f)),
            glm::vec3(0.18f, 0.18f, 0.14f)));
        boxMesh.draw();
    }

    // ---- Headlights (self-lit; manual switch, full beam at night) ----
    if (headlightsOn) {
        float hb = isNight ? 1.0f : 0.9f;
        setGlow(hb, hb * 0.96f, hb * 0.78f);
        for (float sx : {-0.7f, 0.7f}) {
            setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.72f, -2.2f)),
                glm::vec3(0.42f, 0.18f, 0.12f)));
            boxMesh.draw();
        }
        if (isNight) {                          // soft glow halo
            setGlow(0.55f, 0.54f, 0.42f);
            for (float sx : {-0.7f, 0.7f}) {
                setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.72f, -2.33f)),
                    glm::vec3(0.78f, 0.42f, 0.05f)));
                boxMesh.draw();
            }
        }
    }
    else {                                      // lights off: dark glass lenses
        setColor(0.12f, 0.12f, 0.10f);
        for (float sx : {-0.7f, 0.7f}) {
            setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.72f, -2.2f)),
                glm::vec3(0.42f, 0.18f, 0.12f)));
            boxMesh.draw();
        }
    }

    // ---- Taillights (red; bright on braking) ----
    float tb = brakeLight ? 1.0f : 0.4f;
    setGlow(tb, 0.03f, 0.03f);
    for (float sx : {-0.7f, 0.7f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.74f, 2.28f)),
            glm::vec3(0.44f, 0.20f, 0.10f)));
        boxMesh.draw();
    }
    if (brakeLight) {                           // high brake bar + halo
        setGlow(1.0f, 0.1f, 0.1f);
        setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.0f, 2.12f)),
            glm::vec3(1.0f, 0.09f, 0.08f)));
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
    if (gameState == 1) return;              // frozen after a crash

    // Brake light: on when braking/reversing input or handbrake is held
    brakeLight = keyDown || keySpace;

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

    // ---- Collisions with impact feedback ----------------------------
    float impact = 0.0f;

    float treeX[2] = { -20.0f, 20.0f };
    float baseZ2 = floorf(carPos.z / TREE_SPACING) * TREE_SPACING;
    for (int i = -2; i < TREE_COUNT; i++) {
        float tz = baseZ2 + i * TREE_SPACING;

        for (int s = 0; s < 2; s++) {
            float dx = carPos.x - treeX[s];
            float dz = carPos.z - tz;
            float dist = sqrtf(dx * dx + dz * dz);

            if (dist < 3.3f && dist > 0.0001f) {
                impact = fmaxf(impact, fabsf(carSpeed));
                float nx = dx / dist, nz = dz / dist;
                carPos.x = treeX[s] + nx * 3.4f;
                carPos.z = tz + nz * 3.4f;
                carSpeed *= -0.35f;              // bounce off the tree
            }
        }
    }

    const float BORDER = 20.0f;
    if (carPos.x > BORDER) { impact = fmaxf(impact, fabsf(carSpeed) * 0.6f); carPos.x = BORDER;  carSpeed *= -0.2f; }
    if (carPos.x < -BORDER) { impact = fmaxf(impact, fabsf(carSpeed) * 0.6f); carPos.x = -BORDER; carSpeed *= -0.2f; }

    // ---- React to impact: sound + shake, hard hit = game over -------
    if (impact > 6.0f) {
        crashSoundPending = true;
        crashVolume = glm::clamp(impact / MAX_SPEED, 0.25f, 1.0f);
        shakeTime = 0.18f + 0.35f * (impact / MAX_SPEED);
        shakeMag = glm::clamp(impact / MAX_SPEED, 0.15f, 1.0f);
    }
    if (impact > 26.0f) {                        // hard crash -> game over
        gameState = 1;
        carSpeed = 0.0f;
        brakeLight = false;
        shakeTime = 0.6f;
        shakeMag = 1.0f;
    }

    // ---- Smooth day <-> night transition ----------------------------
    float dd = dayTarget - dayBlend;
    dayBlend += glm::clamp(dd, -1.0f, 1.0f) * dt * 0.9f;   // ~1.1s full fade
    dayBlend = glm::clamp(dayBlend, 0.0f, 1.0f);
    isNight = dayBlend > 0.5f;

    // ---- Body lean (bank + dive/squat) ------------------------------
    float spd = fabsf(carSpeed) / MAX_SPEED;
    float targetRoll = -steerAngle * spd * 0.18f;          // lean outward in turns
    carRoll += (targetRoll - carRoll) * 6.0f * dt;

    static float prevSpeed = 0.0f;
    float safeDt = (dt > 0.0001f) ? dt : 0.0001f;
    float accel = (carSpeed - prevSpeed) / safeDt;
    prevSpeed = carSpeed;
    float targetPitch = glm::clamp(-accel * 0.06f, -3.5f, 3.5f); // brake=dive, accel=squat
    carPitch += (targetPitch - carPitch) * 5.0f * dt;

    // ---- Tyre skid marks --------------------------------------------
    bool skidding = (keySpace && fabsf(carSpeed) > 8.0f) ||
        (fabsf(steerAngle) > 22.0f && fabsf(carSpeed) > MAX_SPEED * 0.55f);
    float cr = glm::radians(carYaw);
    glm::vec3 fwd(-sinf(cr), 0.0f, -cosf(cr));
    glm::vec3 right(cosf(cr), 0.0f, -sinf(cr));
    glm::vec3 rear = carPos - fwd * 1.35f;                 // rear axle
    if (skidding) {
        addSkidMark(rear + right * 1.02f, carYaw);
        addSkidMark(rear - right * 1.02f, carYaw);
    }

    // ---- Tyre smoke: burnouts / hard braking throw up a cloud --------
    bool hardBrake = keyDown && carSpeed > MAX_SPEED * 0.35f;
    static float smokeTimer = 0.0f;
    smokeTimer -= dt;
    if ((skidding || hardBrake) && smokeTimer <= 0.0f) {
        spawnSmoke(rear + right * 1.02f + glm::vec3(0, 0.25f, 0));
        spawnSmoke(rear - right * 1.02f + glm::vec3(0, 0.25f, 0));
        smokeTimer = 0.035f;
    }
}

// ==================== RESTART =========================================================
void resetGame() {
    carPos = glm::vec3(0.0f, 0.0f, 0.0f);
    carYaw = 0.0f;
    carSpeed = 0.0f;
    wheelAngle = 0.0f;
    steerAngle = 0.0f;
    carRoll = 0.0f;
    carPitch = 0.0f;
    score = 0;
    gameState = 0;
    shakeTime = 0.0f;
    shakeMag = 0.0f;
    brakeLight = false;
    clearSkidMarks();
    clearSmoke();
    initCoins();
    initTraffic();
    initPedestrians();
}