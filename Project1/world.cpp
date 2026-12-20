#include "world.h"
#include "renderer.h"

// ==================== COINS DATA ======================================================
std::vector<Coin> coins;

// ==================== DAY/NIGHT =======================================================
void getDayNightColors(glm::vec3& skyColor, glm::vec3& lightColor, glm::vec3& lightPos) {
    if (!isNight) {
        skyColor = glm::vec3(0.53f, 0.75f, 0.95f);
        lightColor = glm::vec3(1.0f, 0.97f, 0.90f);
        lightPos = glm::vec3(50.0f, 80.0f, 50.0f);
    }
    else {
        skyColor = glm::vec3(0.05f, 0.05f, 0.12f);
        lightColor = glm::vec3(0.65f, 0.65f, 0.85f);
        lightPos = glm::vec3(0.0f, 30.0f, 0.0f);
    }
}

// ==================== SKY =============================================================
void drawSkyAndSun(glm::vec3 camPos, glm::vec3 skyColor) {

    if (!isNight) {
        glm::vec3 sunPos = camPos + glm::vec3(80.0f, 60.0f, -200.0f);
        setColor(1.0f, 0.95f, 0.3f);
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), sunPos), glm::vec3(8.0f)));
        sphereMesh.draw();
        setColor(1.0f, 1.0f, 0.7f);
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), sunPos), glm::vec3(5.0f)));
        sphereMesh.draw();
    }
    else {
        glm::vec3 moonPos = camPos + glm::vec3(-80.0f, 60.0f, -200.0f);
        setColor(0.8f, 0.8f, 0.9f);
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), moonPos), glm::vec3(6.0f)));
        sphereMesh.draw();
        setColor(0.95f, 0.95f, 1.0f);
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), moonPos), glm::vec3(3.5f)));
        sphereMesh.draw();
    }
}

// ==================== TREE ============================================================
void drawTree(glm::vec3 pos, unsigned int trunkTex, unsigned int leafTex) {
    setTex(trunkTex);
    setModel(glm::scale(glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, 1, 0)),
        glm::vec3(0.4f, 2.0f, 0.4f)));
    boxMesh.draw();

    setTex(leafTex);
    float lsz[3] = { 2.2f, 1.7f, 1.2f };
    float ly[3] = { 2.2f, 3.0f, 3.7f };
    for (int i = 0; i < 3; i++) {
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), pos + glm::vec3(0, ly[i], 0)),
            glm::vec3(lsz[i], 1.0f, lsz[i])));
        boxMesh.draw();
    }
}

// ==================== BILLBOARDS ======================================================
void drawBillboards(float carZ, unsigned int billTex) {
    const float SP = 40.0f;
    const int   CNT = 20;
    float snapZ = floorf(carZ / SP) * SP;

    for (int i = -6; i < CNT; i++) {
        float tz = snapZ - i * SP;

        for (int side = -1; side <= 1; side += 2) {
            float bx = side * 18.0f;

            setColor(0.35f, 0.32f, 0.28f);
            glm::mat4 pole = glm::translate(glm::mat4(1.0f), glm::vec3(bx, 2.9f, tz));
            setModel(glm::scale(pole, glm::vec3(0.3f, 5.8f, 0.3f)));
            boxMesh.draw();

            setColor(0.1f, 0.1f, 0.1f);
            glm::mat4 frame = glm::translate(glm::mat4(1.0f), glm::vec3(bx, 8.0f, tz));
            setModel(glm::scale(frame, glm::vec3(7.4f, 4.4f, 0.1f)));
            boxMesh.draw();

            setTex(billTex);
            glm::mat4 board = glm::translate(glm::mat4(1.0f), glm::vec3(bx, 8.0f, tz));
            setModel(glm::scale(board, glm::vec3(7.0f, 4.0f, 0.12f)));
            boxMesh.draw();
        }
    }
}

// ==================== ROAD BORDERS ====================================================
void drawRoadBorders(float carZ, float carX) {
    const float BORDER_X = 14.5f;
    const float SEG_LEN = 8.0f;
    const int   CNT = 50;
    float snapZ = floorf(carZ / SEG_LEN) * SEG_LEN;

    for (int i = -20; i < CNT; i++) {
        float tz = snapZ - i * SEG_LEN;

        for (int side = -1; side <= 1; side += 2) {
            setColor(0.55f, 0.55f, 0.58f);
            glm::mat4 curb = glm::translate(glm::mat4(1.0f),
                glm::vec3(side * BORDER_X, 0.08f, tz));
            setModel(glm::scale(curb, glm::vec3(0.5f, 0.16f, SEG_LEN * 0.9f)));
            boxMesh.draw();
        }
    }
}

// ==================== COINS ===========================================================
void initCoins() {
    coins.clear();
    for (int i = 0; i < 20; i++) {
        float z = carPos.z - 15.0f - i * 10.0f;
        float xOptions[3] = { -2.5f, 0.0f, 2.5f };
        float x = xOptions[i % 3];
        coins.push_back({ glm::vec3(x, 0.7f, z), false, 0.0f });
    }
}

void updateCoins(float dt) {
    for (auto& c : coins) {
        c.rot += dt * 130.0f;
        if (!c.collected) {
            float dx = c.pos.x - carPos.x;
            float dz = c.pos.z - carPos.z;
            if (sqrtf(dx * dx + dz * dz) < 1.8f) {
                c.collected = true;
                score += 1;
            }
        }
    }
    for (int ci = 0; ci < (int)coins.size(); ci++) {
        auto& c = coins[ci];
        if (c.collected || c.pos.z > carPos.z + 100.0f) {
            float xOptions[3] = { -2.5f, 0.0f, 2.5f };
            float zOff = 15.0f + ci * 10.0f;
            c.pos = glm::vec3(xOptions[ci % 3], 0.7f, carPos.z - zOff);
            c.collected = false;
            c.rot = 0.0f;
        }
    }
}

void drawCoins() {
    for (auto& c : coins) {
        if (c.collected) continue;
        setColor(1.0f, 0.85f, 0.1f);
        glm::mat4 cm = glm::translate(glm::mat4(1.0f), c.pos);
        cm = glm::rotate(cm, glm::radians(c.rot), glm::vec3(0, 1, 0));
        setModel(glm::scale(cm, glm::vec3(0.5f, 0.5f, 0.5f)));
        boxMesh.draw();

        setColor(1.0f, 1.0f, 0.6f);
        glm::mat4 glow = glm::translate(glm::mat4(1.0f), c.pos);
        glow = glm::rotate(glow, glm::radians(c.rot * 0.5f), glm::vec3(0, 1, 0));
        setModel(glm::scale(glow, glm::vec3(0.75f, 0.08f, 0.75f)));
        boxMesh.draw();
    }
}