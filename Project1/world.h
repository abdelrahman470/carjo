#pragma once
#include "globals.h"

// ==================== COINS ===========================================================
struct Coin {
    glm::vec3 pos;
	bool collected; float  rot;
};

extern std::vector<Coin> coins;

// ==================== DAY/NIGHT =======================================================
void getDayNightColors(glm::vec3& skyColor, glm::vec3& lightColor, glm::vec3& lightPos);
// ==================== SKY =============================================================
void drawSkyAndSun(glm::vec3 camPos, glm::vec3 skyColor);

// ==================== WORLD ===========================================================
void drawTree(glm::vec3 pos, unsigned int trunkTex, unsigned int leafTex);
void drawBillboards(float carZ, unsigned int billTex);
void drawRoadBorders(float carZ, float carX);

// ==================== COINS ===========================================================
void initCoins();
void updateCoins(float dt);
void drawCoins();

// ==================== SKID MARKS ======================================================
void addSkidMark(glm::vec3 pos, float yaw);
void drawSkidMarks();
void clearSkidMarks();

// ==================== TRAFFIC CARS ====================================================
void initTraffic();
void updateTraffic(float dt);   // moves cars, recycles them, checks for a crash
void drawTraffic();

// ==================== PEDESTRIANS =====================================================
void initPedestrians();
void updatePedestrians(float dt);
void drawPedestrians();

// ==================== TYRE SMOKE ======================================================
void spawnSmoke(glm::vec3 pos);
void updateSmoke(float dt);
void drawSmoke();
void clearSmoke();