#include "globals.h"
#include "renderer.h"
#include "world.h"
#include "car.h"
#ifdef _WIN32
#include <direct.h>
#endif
#include <filesystem>

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

// ==================== GLOBALS DEFINITIONS =============================================
// Car
glm::vec3 carPos = glm::vec3(0.0f, 0.0f, 0.0f);
float     carYaw = 0.0f;
float     carSpeed = 0.0f;
float     wheelAngle = 0.0f;
float     steerAngle = 0.0f;
float     carRoll = 0.0f;
float     carPitch = 0.0f;

const float MAX_SPEED = 100.0f;
const float CAR_ACCEL = 20.0f;
const float CAR_BRAKE_F = 25.0f;
const float FRICTION = 10.0f;
const float TURN_SPD = 75.0f;
const float ROAD_HW = 14.5f;

// Camera
float camDist = 10.0f;
float camHeight = 3.5f;
float camYawOff = 0.0f;
float lastMouseX = SCR_WIDTH / 2.0f;
bool  firstMouse = true;
bool  mouseDown = false;
int   camMode = 0;

// Keys
bool keyUp = false;
bool keyDown = false;
bool keyLeft = false;
bool keyRight = false;
bool keySpace = false;

// Shader
unsigned int gShader = 0;

// Day/Night
float dayTime = 0.5f;
float daySpeed = 0.004f;
bool  isNight = false;
float dayBlend = 0.0f;
float dayTarget = 0.0f;

// Score
int score = 0;

// Game state / crash
int   gameState = 0;
float shakeTime = 0.0f;
float shakeMag = 0.0f;
bool  crashSoundPending = false;
float crashVolume = 0.0f;
bool  brakeLight = false;
bool  headlightsOn = true;

// Trees
const int   TREE_COUNT = 22;
const float TREE_SPACING = 12.0f;

// Global Meshes
Mesh boxMesh, wheelMesh, sphereMesh;

ma_engine audioEngine;
ma_sound  engineSound;
ma_sound  crashSound;

static void setAssetWorkingDirectory() {
    std::filesystem::path directory = std::filesystem::current_path();

    for (int level = 0; level < 6; ++level) {
        if (std::filesystem::exists(directory / "image_1.jpg") ||
            std::filesystem::exists(directory / "Car Sound.wav")) {
            std::filesystem::current_path(directory);
            return;
        }
        if (!directory.has_parent_path()) break;
        directory = directory.parent_path();
    }
}

// ==================== MAIN ============================================================
int main() {
    setAssetWorkingDirectory();
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    // -------- Full Screen ------------------------------------
    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height,
        "Car Simulation - OpenGL", monitor, NULL);

    if (!window) { std::cerr << "Window failed\n"; glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_pos_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetKeyCallback(window, key_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "GLAD failed\n"; return -1;
    }

	// ----- Voice Engine --------------------------------------
    ma_engine_init(NULL, &audioEngine);
    ma_sound_init_from_file(&audioEngine, "Car Sound.wav",0, NULL, NULL, &engineSound);
    ma_sound_set_looping(&engineSound, MA_TRUE);
    ma_sound_set_volume(&engineSound, 0.0f);
    ma_sound_start(&engineSound);

    // One-shot crash sound (fired on impact)
    ma_sound_init_from_file(&audioEngine, "crash.wav", 0, NULL, NULL, &crashSound);
    ma_sound_set_looping(&crashSound, MA_FALSE);
    ma_sound_set_volume(&crashSound, 0.0f);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);

    gShader = makeProgram();
    glUseProgram(gShader);
    glUniform1i(glGetUniformLocation(gShader, "tex"), 0);

    // ---- Build Meshes ---------------------------------------
    { std::vector<float> V; std::vector<unsigned int> I; buildBox(V, I); boxMesh.init(V, I); }
    { std::vector<float> V; std::vector<unsigned int> I; buildCylinder(V, I, 0.38f, 0.55f, 20); wheelMesh.init(V, I); }
    { std::vector<float> V; std::vector<unsigned int> I; buildSphere(V, I, 1.0f, 24, 12); sphereMesh.init(V, I); }

    std::vector<float> gV; std::vector<unsigned int> gI;
    buildGround(gV, gI, 200.0f, 40.0f);
    Mesh groundMesh; groundMesh.init(gV, gI);

    std::vector<float> rV; std::vector<unsigned int> rI;
    buildRoad(rV, rI, ROAD_HW, 200.0f, 80.0f);
    Mesh roadMesh; roadMesh.init(rV, rI);

    // Full-screen quad in NDC for the gradient sky (pos, normal, uv)
    std::vector<float> skV = {
        -1,-1,0,  0,0,1,  0,0,
         1,-1,0,  0,0,1,  1,0,
         1, 1,0,  0,0,1,  1,1,
        -1, 1,0,  0,0,1,  0,1,
    };
    std::vector<unsigned int> skI = { 0,1,2, 0,2,3 };
    Mesh skyQuad; skyQuad.init(skV, skI);

    // ---- Textures -------------------------------------------
    unsigned int groundTex = makeCheckerTex(60, 110, 40, 50, 95, 35, 48);
    unsigned int roadTex = makeRoadTex();
    unsigned int bodyTex = makeColorTex(200, 30, 30);
    unsigned int wheelTex = makeCheckerTex(30, 30, 30, 60, 60, 60, 16);
    unsigned int trunkTex = makeCheckerTex(100, 60, 20, 80, 45, 15, 16);
    unsigned int leafTex = makeCheckerTex(30, 120, 30, 20, 100, 20, 32);

    unsigned int billTex = 0;
    const char* imgPaths[] = { "image_1.jpg", nullptr };
    for (int p = 0; imgPaths[p] != nullptr; p++) {
        billTex = loadTexture(imgPaths[p]);
        if (billTex) { std::cout << "Image loaded: " << imgPaths[p] << std::endl; break; }
    }
    if (!billTex) {
        std::cout << "Image not found - using default\n";
        billTex = makeCheckerTex(200, 100, 50, 50, 100, 200, 64);
    }

    initCoins();
    initTraffic();
    initPedestrians();

    float lastFrame = 0.0f;

    while (!glfwWindowShouldClose(window)) {
        float now = (float)glfwGetTime();
        float dt = now - lastFrame;
        if (dt > 0.05f) dt = 0.05f;
        lastFrame = now;

        glfwPollEvents();
        processKeys(window);

        // ======== UPDATE =====================================
        updateCar(dt);
        static float currentVolume = 0.0f;
        static float currentPitch = 0.8f;

        float speedRatio = fabsf(carSpeed) / MAX_SPEED;
        float targetVolume = speedRatio * 1.2f;
        if (targetVolume > 1.0f) targetVolume = 1.0f;
        if (gameState == 1) targetVolume = 0.0f;   // engine cuts out on crash
        float targetPitch = 0.8f + speedRatio * 1.0f;

        // -------- SMOOTH TRANSITION --------------------------
        currentVolume += (targetVolume - currentVolume) * 3.0f * dt;
        currentPitch += (targetPitch - currentPitch) * 3.0f * dt;

        ma_sound_set_volume(&engineSound, currentVolume);
        ma_sound_set_pitch(&engineSound, currentPitch);

        // Fire the crash sound on impact
        if (crashSoundPending) {
            ma_sound_seek_to_pcm_frame(&crashSound, 0);
            ma_sound_set_volume(&crashSound, crashVolume);
            ma_sound_start(&crashSound);
            crashSoundPending = false;
        }

        if (gameState == 0) {
            updateCoins(dt);
            updateTraffic(dt);
            updatePedestrians(dt);
        }
        updateSmoke(dt);   // puffs keep drifting/fading even after a crash

        // ======== CAMERA =====================================
        glm::vec3 camPos;
        glm::vec3 camTarget = carPos + glm::vec3(0, 1.0f, 0);
        float rad = glm::radians(carYaw);

        if (camMode == 0) {
            float cYaw = carYaw + camYawOff;
            float cRad = glm::radians(cYaw);
            camPos = carPos + glm::vec3(sinf(cRad) * camDist, camHeight, cosf(cRad) * camDist)
                + glm::vec3(0, 1, 0);
        }
        else {
            glm::vec3 front = glm::vec3(-sinf(rad), 0, -cosf(rad));
            camPos = carPos + front * 10.0f + glm::vec3(0, 2.0f, 0);
        }

        // Screen shake after an impact
        if (shakeTime > 0.0f) {
            shakeTime -= dt;
            float s = (shakeTime < 0.0f ? 0.0f : shakeTime) * shakeMag * 2.2f;
            camPos += glm::vec3(sinf(now * 91.0f) * s,
                sinf(now * 133.0f) * s,
                cosf(now * 77.0f) * s);
        }

        glm::mat4 view = glm::lookAt(camPos, camTarget, glm::vec3(0, 1, 0));

        glm::mat4 proj = glm::perspective(glm::radians(60.0f),
            (float)SCR_WIDTH / SCR_HEIGHT, 0.1f, 600.0f);

        // ======== LIGHTING ===================================
        glm::vec3 skyColor, lightColor, lightPos;
        getDayNightColors(skyColor, lightColor, lightPos);

        // Gradient sky + fog colours, eased by the same dayBlend
        glm::vec3 dayTop(0.25f, 0.50f, 0.90f), dayBot(0.72f, 0.86f, 0.99f);
        glm::vec3 nightTop(0.02f, 0.02f, 0.08f), nightBot(0.09f, 0.10f, 0.20f);
        glm::vec3 skyTop = glm::mix(dayTop, nightTop, dayBlend);
        glm::vec3 skyBottom = glm::mix(dayBot, nightBot, dayBlend);
        glm::vec3 fogColor = skyBottom;   // horizon colour

        // ======== RENDER =====================================
        glClearColor(skyBottom.x, skyBottom.y, skyBottom.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(gShader);

        // Shared sky/fog uniforms
        glUniform3fv(glGetUniformLocation(gShader, "skyTop"), 1, glm::value_ptr(skyTop));
        glUniform3fv(glGetUniformLocation(gShader, "skyBottom"), 1, glm::value_ptr(skyBottom));
        glUniform3fv(glGetUniformLocation(gShader, "fogColor"), 1, glm::value_ptr(fogColor));
        glUniform1f(glGetUniformLocation(gShader, "fogStart"), 70.0f);
        glUniform1f(glGetUniformLocation(gShader, "fogEnd"), 450.0f);

        // ----- Gradient sky background (identity matrices, no depth) -----
        glm::mat4 iden(1.0f);
        glUniform1i(glGetUniformLocation(gShader, "isSky"), 1);
        glUniformMatrix4fv(glGetUniformLocation(gShader, "model"), 1, GL_FALSE, glm::value_ptr(iden));
        glUniformMatrix4fv(glGetUniformLocation(gShader, "view"), 1, GL_FALSE, glm::value_ptr(iden));
        glUniformMatrix4fv(glGetUniformLocation(gShader, "projection"), 1, GL_FALSE, glm::value_ptr(iden));
        glDisable(GL_DEPTH_TEST);
        skyQuad.draw();
        glEnable(GL_DEPTH_TEST);
        glUniform1i(glGetUniformLocation(gShader, "isSky"), 0);

        // Real 3D matrices + lighting
        glUniformMatrix4fv(glGetUniformLocation(gShader, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(gShader, "projection"), 1, GL_FALSE, glm::value_ptr(proj));
        glUniform3fv(glGetUniformLocation(gShader, "lightPos"), 1, glm::value_ptr(lightPos));
        glUniform3fv(glGetUniformLocation(gShader, "viewPos"), 1, glm::value_ptr(camPos));
        glUniform3fv(glGetUniformLocation(gShader, "lightColor"), 1, glm::value_ptr(lightColor));

        // ===== Sky (sun / moon) ==============================
        drawSkyAndSun(camPos, skyColor);

        // ===== Ground ========================================
        float snapX = floorf(carPos.x / 200.0f) * 200.0f;
        float snapZ = floorf(carPos.z / 200.0f) * 200.0f;
        setTex(groundTex);
        for (int gx = -1; gx <= 1; gx++)
            for (int gz = -1; gz <= 1; gz++) {
                setModel(glm::translate(glm::mat4(1.0f),
                    glm::vec3(snapX + gx * 200.0f, 0, snapZ + gz * 200.0f)));
                groundMesh.draw();
            }

        // ===== Road ==========================================
        float roadSnapZ = floorf(carPos.z / 200.0f) * 200.0f;
        setTex(roadTex);
        for (int rz = -1; rz <= 1; rz++) {
            setModel(glm::translate(glm::mat4(1.0f),
                glm::vec3(0, 0, roadSnapZ + rz * 200.0f)));
            roadMesh.draw();
        }

        // ===== Skid marks (on top of the road) ===============
        drawSkidMarks();

        // ===== Trees =========================================
        {
            float tSnapZ = floorf(carPos.z / TREE_SPACING) * TREE_SPACING;
            for (int i = -20; i < TREE_COUNT * 2; i++) {
                float tz = tSnapZ - i * TREE_SPACING;
                drawTree(glm::vec3(-20.0f, 0, tz), trunkTex, leafTex);
                drawTree(glm::vec3(20.0f, 0, tz), trunkTex, leafTex);
            }
        }

        // ===== World =========================================
        drawBillboards(carPos.z, billTex);
        drawRoadBorders(carPos.z, carPos.x);
        drawCoins();

        // ===== Traffic + pedestrians =========================
        drawTraffic();
        drawPedestrians();

        // ===== Car ===========================================
        drawCar(carYaw, carPos, wheelAngle, steerAngle, bodyTex, wheelTex);

        // ===== Tyre smoke / dust (on top of the car) =========
        drawSmoke();

        // ===== HUD ===========================================
        drawHUD(carSpeed, MAX_SPEED);

        // ===== Game-over overlay =============================
        if (gameState == 1) {
            bool blink = fmodf(now, 1.0f) < 0.6f;
            drawGameOver(score, blink);
        }

        // ===== Restore 3D matrices ===========================
        glUniformMatrix4fv(glGetUniformLocation(gShader, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(gShader, "projection"), 1, GL_FALSE, glm::value_ptr(proj));

        glfwSwapBuffers(window);
    }

    // ======== CLEANUP =================================================================
    ma_sound_uninit(&engineSound);
    ma_sound_uninit(&crashSound);
    ma_engine_uninit(&audioEngine);
    boxMesh.cleanup();
    wheelMesh.cleanup();
    sphereMesh.cleanup();
    groundMesh.cleanup();
    roadMesh.cleanup();
    skyQuad.cleanup();
    glDeleteProgram(gShader);
    glfwTerminate();

    return 0;
}