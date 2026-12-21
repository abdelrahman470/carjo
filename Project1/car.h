#pragma once
#include "globals.h"

// ==================== CALLBACKS =======================================================
void framebuffer_size_callback(GLFWwindow* w, int width, int height);
void key_callback(GLFWwindow* w, int key, int scancode, int action, int mods);
void processKeys(GLFWwindow* w);
void mouse_button_callback(GLFWwindow* w, int button, int action, int mods);
void cursor_pos_callback(GLFWwindow* w, double xpos, double ypos);
void scroll_callback(GLFWwindow* w, double xoffset, double yoffset);

// ==================== CAR =============================================================
void drawCar(float yaw, glm::vec3 pos, float wRot, float steer,
    unsigned int bodyTex, unsigned int wTex);
void updateCar(float dt);
void resetGame();