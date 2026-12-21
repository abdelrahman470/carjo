#pragma once
#include "globals.h"

// ==================== SHADERS =========================================================
extern const char* vertexShaderSource;
extern const char* fragmentShaderSource;
// ==================== SHADER FUNCTIONS ================================================
unsigned int compileShader(GLenum type, const char* src);
unsigned int makeProgram();

// ==================== GEOMETRY BUILDERS ===============================================
void buildBox(std::vector<float>& V, std::vector<unsigned int>& I,
    float sx = 1, float sy = 1, float sz = 1);
void buildCylinder(std::vector<float>& V, std::vector<unsigned int>& I,
    float r = 0.5f, float h = 0.3f, int seg = 24);
void buildSphere(std::vector<float>& V, std::vector<unsigned int>& I,
    float r = 1.0f, int sec = 24, int stk = 12);
void buildGround(std::vector<float>& V, std::vector<unsigned int>& I,
    float sz, float rep);
void buildRoad(std::vector<float>& V, std::vector<unsigned int>& I,
    float hw, float len, float rep);

// ==================== TEXTURES ========================================================
unsigned int makeColorTex(unsigned char r, unsigned char g, unsigned char b);
unsigned int makeCheckerTex(unsigned char r1, unsigned char g1, unsigned char b1,
    unsigned char r2, unsigned char g2, unsigned char b2, int tile = 32);
unsigned int makeRoadTex();
unsigned int loadTexture(const char* path);
// ==================== DRAW HELPERS ====================================================
void setModel(glm::mat4 m);
void setColor(float r, float g, float b);
void setTex(unsigned int tex);
void setGlow(float r, float g, float b);
// ==================== HUD =============================================================
void drawDigit(int d, float x, float y, float w, float h, glm::mat4& iden);
void drawHUD(float speed, float maxSpeed);
void drawGameOver(int finalScore, bool blink);