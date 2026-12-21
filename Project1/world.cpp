#include "world.h"
#include "renderer.h"

// ==================== COINS DATA ======================================================
std::vector<Coin> coins;

// ==================== DAY/NIGHT =======================================================
void getDayNightColors(glm::vec3& skyColor, glm::vec3& lightColor, glm::vec3& lightPos) {
    // Smoothly interpolate everything by dayBlend (0 = day, 1 = night).
    glm::vec3 daySky(0.53f, 0.75f, 0.95f), nightSky(0.05f, 0.05f, 0.12f);
    glm::vec3 dayLight(1.00f, 0.97f, 0.90f), nightLight(0.55f, 0.58f, 0.82f);
    glm::vec3 dayPos(50.0f, 80.0f, 50.0f), nightPos(0.0f, 30.0f, 0.0f);

    skyColor = glm::mix(daySky, nightSky, dayBlend);
    lightColor = glm::mix(dayLight, nightLight, dayBlend);
    lightPos = glm::mix(dayPos, nightPos, dayBlend);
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

// ==================== SKID MARKS ======================================================
struct SkidMark { glm::vec3 pos; float yaw; };
static std::vector<SkidMark> skidMarks;
static const size_t MAX_SKIDS = 600;

void addSkidMark(glm::vec3 pos, float yaw) {
    pos.y = 0.03f;                               // sit just above the road
    if (skidMarks.size() >= MAX_SKIDS)
        skidMarks.erase(skidMarks.begin());      // FIFO: oldest mark fades out
    skidMarks.push_back({ pos, yaw });
}

void drawSkidMarks() {
    setColor(0.05f, 0.05f, 0.05f);               // dark rubber streak
    for (auto& s : skidMarks) {
        glm::mat4 m = glm::translate(glm::mat4(1.0f), s.pos);
        m = glm::rotate(m, glm::radians(s.yaw), glm::vec3(0, 1, 0));
        m = glm::scale(m, glm::vec3(0.35f, 0.02f, 0.7f));
        setModel(m);
        boxMesh.draw();
    }
}

void clearSkidMarks() {
    skidMarks.clear();
}

// ==================== CRASH HELPER ====================================================
// Shared "you lost" trigger used by traffic + pedestrian collisions.
static void crashIntoObstacle(float vol) {
    if (gameState == 1) return;
    gameState = 1;
    carSpeed = 0.0f;
    brakeLight = false;
    crashSoundPending = true;
    crashVolume = glm::clamp(vol, 0.45f, 1.0f);
    shakeTime = 0.6f;
    shakeMag = 1.0f;
}

static float frand() { return (float)rand() / (float)RAND_MAX; }  // 0..1

// ==================== TRAFFIC CARS ====================================================
struct TrafficCar {
    glm::vec3 pos;   // world position (x = lane, z = along road)
    float     yaw;   // 0 = same direction as player, 180 = oncoming
    int       dir;   // +1 moves toward +z (oncoming), -1 moves toward -z (same way)
    float     speed;
    glm::vec3 col;
};
static std::vector<TrafficCar> traffic;
static const int NUM_TRAFFIC = 8;

static glm::vec3 randCarColor() {
    glm::vec3 c[7] = {
        {0.85f,0.85f,0.88f}, {0.08f,0.08f,0.10f}, {0.15f,0.28f,0.70f},
        {0.85f,0.70f,0.10f}, {0.65f,0.10f,0.10f}, {0.10f,0.50f,0.30f},
        {0.55f,0.55f,0.60f}
    };
    return c[rand() % 7];
}

// Put a traffic car fresh somewhere ahead of the player, with a new look.
static void placeTrafficAhead(TrafficCar& c, float minDist) {
    c.pos.z = carPos.z - (minDist + frand() * 130.0f);
    c.col = randCarColor();
    if (c.dir > 0) c.speed = 16.0f + frand() * 20.0f;   // oncoming: a bit quicker
    else           c.speed = 9.0f + frand() * 11.0f;    // same way: slow, player overtakes
}

void initTraffic() {
    traffic.clear();
    // Oncoming lanes (left side, facing the player) + same-way lanes (right side).
    float laneX[4] = { -8.0f, -4.0f, 4.0f, 8.0f };
    int   laneDir[4] = { +1, +1, -1, -1 };
    for (int i = 0; i < NUM_TRAFFIC; i++) {
        TrafficCar c;
        int lane = i % 4;
        c.pos = glm::vec3(laneX[lane], 0.0f, 0.0f);
        c.dir = laneDir[lane];
        c.yaw = (c.dir > 0) ? 180.0f : 0.0f;
        placeTrafficAhead(c, 40.0f + i * 28.0f);
        traffic.push_back(c);
    }
}

static void drawTrafficCar(const TrafficCar& c) {
    glm::mat4 base = glm::translate(glm::mat4(1.0f), c.pos);
    base = glm::rotate(base, glm::radians(c.yaw), glm::vec3(0, 1, 0));

    // Body
    setColor(c.col.r, c.col.g, c.col.b);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.55f, 0)),
        glm::vec3(2.0f, 0.55f, 4.2f)));
    boxMesh.draw();
    // Lower sill (dark)
    setColor(c.col.r * 0.4f, c.col.g * 0.4f, c.col.b * 0.4f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 0.30f, 0)),
        glm::vec3(2.02f, 0.26f, 4.0f)));
    boxMesh.draw();
    // Cabin
    setColor(c.col.r * 0.85f, c.col.g * 0.85f, c.col.b * 0.85f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.02f, 0.25f)),
        glm::vec3(1.7f, 0.5f, 1.9f)));
    boxMesh.draw();
    // Glass
    setColor(0.22f, 0.40f, 0.55f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.08f, 0.25f)),
        glm::vec3(1.56f, 0.34f, 1.74f)));
    boxMesh.draw();

    // Wheels
    float wx = 1.02f, wz = 1.3f;
    setColor(0.07f, 0.07f, 0.07f);
    for (int s = 0; s < 4; s++) {
        float sx = (s & 1) ? wx : -wx;
        float sz = (s < 2) ? -wz : wz;
        glm::mat4 wm = glm::rotate(glm::translate(base, glm::vec3(sx, 0.36f, sz)),
            glm::radians(90.0f), glm::vec3(0, 0, 1));
        setModel(glm::scale(wm, glm::vec3(1.0f, 1.0f, 1.0f)));
        wheelMesh.draw();
    }

    // Headlights (front = local -z) and taillights (rear = local +z)
    float hb = isNight ? 1.0f : 0.75f;
    setGlow(hb, hb * 0.95f, hb * 0.75f);
    for (float sx : {-0.7f, 0.7f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.60f, -2.08f)),
            glm::vec3(0.38f, 0.18f, 0.10f)));
        boxMesh.draw();
    }
    setGlow(0.7f, 0.04f, 0.04f);
    for (float sx : {-0.7f, 0.7f}) {
        setModel(glm::scale(glm::translate(base, glm::vec3(sx, 0.62f, 2.08f)),
            glm::vec3(0.40f, 0.18f, 0.10f)));
        boxMesh.draw();
    }
}

void updateTraffic(float dt) {
    for (auto& c : traffic) {
        c.pos.z += c.dir * c.speed * dt;
        float rel = c.pos.z - carPos.z;
        if (rel > 70.0f || rel < -320.0f)
            placeTrafficAhead(c, 120.0f);

        // Collision with the player -> you lose
        float dx = fabsf(carPos.x - c.pos.x);
        float dz = fabsf(carPos.z - c.pos.z);
        if (dx < 2.0f && dz < 3.4f) {
            float closing = fabsf(carSpeed) + (c.dir > 0 ? c.speed : 0.0f);
            crashIntoObstacle(glm::clamp(closing / MAX_SPEED, 0.6f, 1.0f));
        }
    }
}

void drawTraffic() {
    for (auto& c : traffic) drawTrafficCar(c);
}

// ==================== PEDESTRIANS =====================================================
struct Ped {
    glm::vec3 pos;
    int       dir;    // walking direction along z (+1 / -1)
    float     speed;
    float     phase;  // leg-swing animation phase
    glm::vec3 shirt;
};
static std::vector<Ped> peds;
static const int NUM_PED = 10;

static void placePedAhead(Ped& p, float minDist) {
    p.pos.z = carPos.z - (minDist + frand() * 120.0f);
    p.speed = 1.4f + frand() * 1.8f;
    glm::vec3 shirts[5] = { {0.85f,0.2f,0.2f},{0.2f,0.4f,0.85f},{0.9f,0.8f,0.2f},
                            {0.2f,0.7f,0.4f},{0.8f,0.8f,0.85f} };
    p.shirt = shirts[rand() % 5];
}

void initPedestrians() {
    peds.clear();
    for (int i = 0; i < NUM_PED; i++) {
        Ped p;
        float side = (i % 2 == 0) ? -16.6f : 16.6f;  // on the sidewalks, outside the curb
        p.pos = glm::vec3(side, 0.0f, 0.0f);
        p.dir = (i % 2 == 0) ? 1 : -1;
        p.phase = frand() * 6.28f;
        placePedAhead(p, 20.0f + i * 20.0f);
        peds.push_back(p);
    }
}

static void drawPed(const Ped& p) {
    float swing = sinf(p.phase) * 28.0f;          // leg + arm swing (degrees)
    glm::mat4 base = glm::translate(glm::mat4(1.0f), p.pos);
    base = glm::rotate(base, glm::radians(p.dir > 0 ? 180.0f : 0.0f), glm::vec3(0, 1, 0));

    // Legs (swing opposite to each other)
    setColor(0.15f, 0.15f, 0.20f);
    for (int s = 0; s < 2; s++) {
        float sx = s ? 0.14f : -0.14f;
        float a = s ? swing : -swing;
        glm::mat4 leg = glm::rotate(glm::translate(base, glm::vec3(sx, 0.55f, 0)),
            glm::radians(a), glm::vec3(1, 0, 0));
        setModel(glm::scale(glm::translate(leg, glm::vec3(0, -0.28f, 0)),
            glm::vec3(0.16f, 0.6f, 0.18f)));
        boxMesh.draw();
    }
    // Torso
    setColor(p.shirt.r, p.shirt.g, p.shirt.b);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.0f, 0)),
        glm::vec3(0.42f, 0.6f, 0.26f)));
    boxMesh.draw();
    // Arms (swing opposite to legs)
    setColor(p.shirt.r * 0.8f, p.shirt.g * 0.8f, p.shirt.b * 0.8f);
    for (int s = 0; s < 2; s++) {
        float sx = s ? 0.28f : -0.28f;
        float a = s ? -swing : swing;
        glm::mat4 arm = glm::rotate(glm::translate(base, glm::vec3(sx, 1.18f, 0)),
            glm::radians(a), glm::vec3(1, 0, 0));
        setModel(glm::scale(glm::translate(arm, glm::vec3(0, -0.22f, 0)),
            glm::vec3(0.12f, 0.5f, 0.14f)));
        boxMesh.draw();
    }
    // Head
    setColor(0.85f, 0.68f, 0.55f);
    setModel(glm::scale(glm::translate(base, glm::vec3(0, 1.48f, 0)), glm::vec3(0.46f)));
    sphereMesh.draw();
}

void updatePedestrians(float dt) {
    for (auto& p : peds) {
        p.pos.z += p.dir * p.speed * dt;
        p.phase += p.speed * dt * 5.0f;
        float rel = p.pos.z - carPos.z;
        if (rel > 55.0f || rel < -260.0f)
            placePedAhead(p, 110.0f);

        // Running one over -> you lose
        float dx = fabsf(carPos.x - p.pos.x);
        float dz = fabsf(carPos.z - p.pos.z);
        if (dx < 1.1f && dz < 1.1f)
            crashIntoObstacle(glm::clamp(fabsf(carSpeed) / MAX_SPEED, 0.5f, 1.0f));
    }
}

void drawPedestrians() {
    for (auto& p : peds) drawPed(p);
}

// ==================== TYRE SMOKE ======================================================
struct Smoke { glm::vec3 pos; glm::vec3 vel; float life; float maxLife; };
static std::vector<Smoke> smokes;
static const size_t MAX_SMOKE = 260;

void spawnSmoke(glm::vec3 pos) {
    if (smokes.size() >= MAX_SMOKE) smokes.erase(smokes.begin());
    Smoke s;
    s.pos = pos;
    s.vel = glm::vec3((frand() - 0.5f) * 0.8f, 0.5f + frand() * 0.9f, (frand() - 0.5f) * 0.8f);
    s.maxLife = 0.55f + frand() * 0.35f;
    s.life = s.maxLife;
    smokes.push_back(s);
}

void updateSmoke(float dt) {
    for (size_t i = 0; i < smokes.size();) {
        Smoke& s = smokes[i];
        s.life -= dt;
        if (s.life <= 0.0f) { smokes.erase(smokes.begin() + i); continue; }
        s.pos += s.vel * dt;
        s.vel *= 0.94f;              // drag
        s.vel.y += 0.3f * dt;        // keep drifting up
        ++i;
    }
}

void drawSmoke() {
    for (auto& s : smokes) {
        float t = s.life / s.maxLife;          // 1 fresh -> 0 gone
        float sz = 0.30f + (1.0f - t) * 0.85f; // grows as it ages
        float g = 0.42f + (1.0f - t) * 0.40f;  // darkens->lightens as it thins
        setColor(g, g, g * 1.02f);
        setModel(glm::scale(glm::translate(glm::mat4(1.0f), s.pos), glm::vec3(sz)));
        sphereMesh.draw();
    }
}

void clearSmoke() {
    smokes.clear();
}