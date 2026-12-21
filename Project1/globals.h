#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <iostream>
#include <cstdlib>

// ==================== SETTINGS ========================================================
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;
const float PI = 3.14159265358979f;

// ==================== MESH ============================================================
struct Mesh {
    unsigned int VAO = 0, VBO = 0, EBO = 0, count = 0;

    void init(std::vector<float>& V, std::vector<unsigned int>& I) {
        count = (unsigned int)I.size();
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);
        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, V.size() * sizeof(float), V.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, I.size() * sizeof(unsigned int), I.data(), GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
        glBindVertexArray(0);
    }

    void draw() {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, count, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    void cleanup() {
        if (VAO) { glDeleteVertexArrays(1, &VAO); VAO = 0; }
        if (VBO) { glDeleteBuffers(1, &VBO);      VBO = 0; }
        if (EBO) { glDeleteBuffers(1, &EBO);      EBO = 0; }
    }
};

// ==================== GLOBALS =========================================================

// --- Car -----------------------
extern glm::vec3 carPos;
extern float     carYaw;
extern float     carSpeed;
extern float     wheelAngle;
extern float     steerAngle;
extern float     carRoll;   // body bank into turns
extern float     carPitch;  // nose dive/squat on brake/accel

extern const float MAX_SPEED;
extern const float CAR_ACCEL;
extern const float CAR_BRAKE_F;
extern const float FRICTION;
extern const float TURN_SPD;
extern const float ROAD_HW;

// --- Camera --------------------
extern float camDist;
extern float camHeight;
extern float camYawOff;
extern float lastMouseX;
extern bool  firstMouse;
extern bool  mouseDown;
extern int   camMode;

// --- Keys ----------------------
extern bool keyUp;
extern bool keyDown;
extern bool keyLeft;
extern bool keyRight;
extern bool keySpace;

// --- Shader --------------------
extern unsigned int gShader;

// --- Day/Night -----------------
extern float dayTime;
extern float daySpeed;
extern bool  isNight;
extern float dayBlend;   // 0 = full day, 1 = full night (smoothly animated)
extern float dayTarget;  // where the T key wants dayBlend to go

// --- Score ---------------------
extern int score;

// --- Game state / crash --------
extern int   gameState;         // 0 = playing, 1 = crashed (game over)
extern float shakeTime;         // remaining screen-shake time
extern float shakeMag;          // shake strength
extern bool  crashSoundPending; // request main to fire the crash sound
extern float crashVolume;       // volume for the crash sound (by impact)
extern bool  brakeLight;        // rear brake light is on this frame
extern bool  headlightsOn;      // player headlights toggle (L key)

// --- Trees ---------------------
extern const int   TREE_COUNT;
extern const float TREE_SPACING;

// --- Global Meshes -------------
extern Mesh boxMesh;
extern Mesh wheelMesh;
extern Mesh sphereMesh;