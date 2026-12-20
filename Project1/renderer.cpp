#include "renderer.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// ==================== SHADERS =========================================================
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos     = vec3(model * vec4(aPos, 1.0));
    Normal      = mat3(transpose(inverse(model))) * aNormal;
    TexCoord    = aTexCoord;
    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

uniform vec3      lightPos;
uniform vec3      viewPos;
uniform vec3      lightColor;
uniform vec3      objectColor;
uniform bool      useTexture;
uniform sampler2D tex;
uniform bool      isHUD;

void main()
{
    vec3 base = useTexture ? texture(tex, TexCoord).rgb : objectColor;

    if(isHUD) {
        FragColor = vec4(base, 1.0);
        return;
    }

    vec3 ambient  = 0.4 * lightColor;
    vec3  norm     = normalize(Normal);
    vec3  lightDir = normalize(lightPos - FragPos);
    float diff     = max(dot(norm, lightDir), 0.0);
    vec3  diffuse  = diff * lightColor;

    vec3  viewDir    = normalize(viewPos - FragPos);
    vec3  reflectDir = reflect(-lightDir, norm);
    float spec       = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3  specular   = 0.3 * spec * lightColor;

    FragColor = vec4((ambient + diffuse + specular) * base, 1.0);
}
)";

// ==================== SHADER FUNCTIONS ================================================
unsigned int compileShader(GLenum type, const char* src) {
    unsigned int s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    int ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[512]; glGetShaderInfoLog(s, 512, NULL, log);
        std::cerr << "Shader error: " << log << "\n";
    }
    return s;
}

unsigned int makeProgram() {
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    unsigned int p = glCreateProgram();
    glAttachShader(p, vs); glAttachShader(p, fs);
    glLinkProgram(p);
    glDeleteShader(vs); glDeleteShader(fs);
    return p;
}

// ==================== GEOMETRY BUILDERS ===============================================
void buildBox(std::vector<float>& V, std::vector<unsigned int>& I,
    float sx, float sy, float sz)
{
    float hx = sx / 2, hy = sy / 2, hz = sz / 2;
    struct Face { glm::vec3 n; glm::vec3 p[4]; };
    Face faces[6] = {
        {{ 0, 0, 1},{{-hx,-hy, hz},{hx,-hy, hz},{hx, hy, hz},{-hx, hy, hz}}},
        {{ 0, 0,-1},{{ hx,-hy,-hz},{-hx,-hy,-hz},{-hx,hy,-hz},{hx, hy,-hz}}},
        {{ 1, 0, 0},{{ hx,-hy, hz},{hx,-hy,-hz},{hx, hy,-hz},{hx, hy, hz}}},
        {{-1, 0, 0},{{-hx,-hy,-hz},{-hx,-hy,hz},{-hx,hy, hz},{-hx,hy,-hz}}},
        {{ 0, 1, 0},{{-hx, hy, hz},{hx, hy, hz},{hx, hy,-hz},{-hx,hy,-hz}}},
        {{ 0,-1, 0},{{-hx,-hy,-hz},{hx,-hy,-hz},{hx,-hy, hz},{-hx,-hy,hz}}},
    };
    float uvs[4][2] = { {0,0},{1,0},{1,1},{0,1} };
    for (auto& f : faces) {
        unsigned int base = (unsigned int)(V.size() / 8);

        for (int i = 0; i < 4; i++) {
            V.push_back(f.p[i].x); V.push_back(f.p[i].y); V.push_back(f.p[i].z);
            V.push_back(f.n.x);    V.push_back(f.n.y);    V.push_back(f.n.z);
            V.push_back(uvs[i][0]); V.push_back(uvs[i][1]);
        }
        I.push_back(base + 0); I.push_back(base + 1); I.push_back(base + 2);
        I.push_back(base + 0); I.push_back(base + 2); I.push_back(base + 3);
    }
}

void buildCylinder(std::vector<float>& V, std::vector<unsigned int>& I,
    float r, float h, int seg)
{
    float hh = h / 2;
    for (int i = 0; i <= seg; i++) {
        float a = i * 2 * PI / seg;
        float x = r * cosf(a), z = r * sinf(a);
        float nx = cosf(a), nz = sinf(a);
        float u = (float)i / seg;
        V.push_back(x); V.push_back(-hh); V.push_back(z);
        V.push_back(nx); V.push_back(0); V.push_back(nz);
        V.push_back(u); V.push_back(0);
        V.push_back(x); V.push_back(hh); V.push_back(z);
        V.push_back(nx); V.push_back(0); V.push_back(nz);
        V.push_back(u); V.push_back(1);
    }
    for (int i = 0; i < seg; i++) {
        unsigned int b = i * 2;
        I.push_back(b);   I.push_back(b + 2); I.push_back(b + 1);
        I.push_back(b + 1); I.push_back(b + 2); I.push_back(b + 3);
    }
    auto addCap = [&](float y, float ny) {
        unsigned int center = (unsigned int)(V.size() / 8);
        V.push_back(0); V.push_back(y); V.push_back(0);
        V.push_back(0); V.push_back(ny); V.push_back(0);
        V.push_back(0.5f); V.push_back(0.5f);

        for (int i = 0; i <= seg; i++) {
            float a = i * 2 * PI / seg;
            float x = r * cosf(a), z = r * sinf(a);
            V.push_back(x); V.push_back(y); V.push_back(z);
            V.push_back(0); V.push_back(ny); V.push_back(0);
            V.push_back(0.5f + 0.5f * cosf(a)); V.push_back(0.5f + 0.5f * sinf(a));
        }
        for (int i = 0; i < seg; i++) {
            if (ny > 0) { I.push_back(center); I.push_back(center + 1 + i); I.push_back(center + 2 + i); }
            else { I.push_back(center); I.push_back(center + 2 + i); I.push_back(center + 1 + i); }
        }
        };
    addCap(-hh, -1); addCap(hh, 1);
}

void buildSphere(std::vector<float>& V, std::vector<unsigned int>& I,
    float r, int sec, int stk)
{
    for (int i = 0; i <= stk; i++) {
        float phi = PI / 2.0f - i * (PI / stk);
        float xz = r * cosf(phi);
        float y = r * sinf(phi);
        for (int j = 0; j <= sec; j++) {
            float theta = j * (2.0f * PI / sec);
            float x = xz * cosf(theta), z = xz * sinf(theta);
            V.push_back(x); V.push_back(y); V.push_back(z);
            V.push_back(x / r); V.push_back(y / r); V.push_back(z / r);
            V.push_back((float)j / sec); V.push_back((float)i / stk);
        }
    }
    for (int i = 0; i < stk; i++) {
        int k1 = i * (sec + 1), k2 = k1 + sec + 1;
        for (int j = 0; j < sec; j++, k1++, k2++) {
            if (i != 0) { I.push_back(k1);   I.push_back(k2);   I.push_back(k1 + 1); }
            if (i != stk - 1) { I.push_back(k1 + 1); I.push_back(k2);   I.push_back(k2 + 1); }
        }
    }
}

void buildGround(std::vector<float>& V, std::vector<unsigned int>& I,
    float sz, float rep)
{
    V = {
        -sz,0,-sz, 0,1,0, 0,   0,
         sz,0,-sz, 0,1,0, rep, 0,
         sz,0, sz, 0,1,0, rep, rep,
        -sz,0, sz, 0,1,0, 0,   rep,
    };
    I = { 0,1,2, 0,2,3 };
}

void buildRoad(std::vector<float>& V, std::vector<unsigned int>& I,
    float hw, float len, float rep)
{
    float y = 0.01f;
    V = {
        -hw,y,-len, 0,1,0, 0, 0,
         hw,y,-len, 0,1,0, 1, 0,
         hw,y, len, 0,1,0, 1, rep,
        -hw,y, len, 0,1,0, 0, rep,
    };
    I = { 0,1,2, 0,2,3 };
}

// ==================== TEXTURES ========================================================
unsigned int makeColorTex(unsigned char r, unsigned char g, unsigned char b) {
    unsigned int tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    unsigned char data[3] = { r, g, b };
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    return tex;
}

unsigned int makeCheckerTex(unsigned char r1, unsigned char g1, unsigned char b1,
    unsigned char r2, unsigned char g2, unsigned char b2, int tile)
{
    const int SZ = 512;
    std::vector<unsigned char> d(SZ * SZ * 3);
    for (int y = 0; y < SZ; y++)
        for (int x = 0; x < SZ; x++) {
            bool w = ((x / tile) + (y / tile)) % 2 == 0;
            int i = (y * SZ + x) * 3;
            d[i + 0] = w ? r1 : r2; d[i + 1] = w ? g1 : g2; d[i + 2] = w ? b1 : b2;
        }

    unsigned int tex;
    glGenTextures(1, &tex); glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, SZ, SZ, 0, GL_RGB, GL_UNSIGNED_BYTE, d.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return tex;
}

unsigned int makeRoadTex() {
    const int SZ = 512;
    std::vector<unsigned char> d(SZ * SZ * 3, 80);
    for (int y = 0; y < SZ; y++)
        for (int x = SZ / 2 - 8; x < SZ / 2 + 8; x++)
            if ((y / 60) % 2 == 0) {
                int i = (y * SZ + x) * 3;
                d[i + 0] = 255; d[i + 1] = 255; d[i + 2] = 255;
            }
    unsigned int tex;
    glGenTextures(1, &tex); glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, SZ, SZ, 0, GL_RGB, GL_UNSIGNED_BYTE, d.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return tex;
}

unsigned int loadTexture(const char* path) {
    unsigned int tex;
    glGenTextures(1, &tex);
    int w, h, ch;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &w, &h, &ch, 0);
    if (data) {
        GLenum fmt = (ch == 4) ? GL_RGBA : GL_RGB;
        glBindTexture(GL_TEXTURE_2D, tex);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, w, h, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);
        std::cout << "Loaded: " << path << std::endl;
    }
    else {
        std::cerr << "Failed: " << path << std::endl;
        glBindTexture(GL_TEXTURE_2D, tex);
        unsigned char white[3] = { 200, 200, 200 };
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, white);
    }
    return tex;
}

// ==================== DRAW HELPERS ====================================================
void setModel(glm::mat4 m) {
    glUniformMatrix4fv(glGetUniformLocation(gShader, "model"), 1, GL_FALSE, glm::value_ptr(m));
}
void setColor(float r, float g, float b) {
    glUniform1i(glGetUniformLocation(gShader, "useTexture"), 0);
    glUniform3f(glGetUniformLocation(gShader, "objectColor"), r, g, b);
}
void setTex(unsigned int tex) {
    glUniform1i(glGetUniformLocation(gShader, "useTexture"), 1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
}

// ==================== HUD =============================================================
void drawDigit(int d, float x, float y, float w, float h, glm::mat4& iden) {
    if (d < 0 || d > 9) return;
    bool seg[10][7] = {
        {1,1,1,0,1,1,1},{0,0,1,0,0,1,0},{1,0,1,1,1,0,1},{1,0,1,1,0,1,1},
        {0,1,1,1,0,1,0},{1,1,0,1,0,1,1},{1,1,0,1,1,1,1},{1,0,1,0,0,1,0},
        {1,1,1,1,1,1,1},{1,1,1,1,0,1,1}
    };
    float t = h * 0.08f, sl = w * 0.72f, sh = h * 0.44f;
    if (seg[d][0]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x, y + h, 0)), glm::vec3(sl, t, 1))); boxMesh.draw(); }
    if (seg[d][1]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x - sl / 2, y + h * 0.55f, 0)), glm::vec3(t, sh, 1))); boxMesh.draw(); }
    if (seg[d][2]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x + sl / 2, y + h * 0.55f, 0)), glm::vec3(t, sh, 1))); boxMesh.draw(); }
    if (seg[d][3]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x, y + h * 0.5f, 0)), glm::vec3(sl, t, 1))); boxMesh.draw(); }
    if (seg[d][4]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x - sl / 2, y + h * 0.25f, 0)), glm::vec3(t, sh, 1))); boxMesh.draw(); }
    if (seg[d][5]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x + sl / 2, y + h * 0.25f, 0)), glm::vec3(t, sh, 1))); boxMesh.draw(); }
    if (seg[d][6]) { setModel(glm::scale(glm::translate(iden, glm::vec3(x, y, 0)), glm::vec3(sl, t, 1))); boxMesh.draw(); }
}

void drawHUD(float speed, float maxSpeed) {
    glm::mat4 ortho = glm::ortho(0.0f, (float)SCR_WIDTH, 0.0f, (float)SCR_HEIGHT, -1.0f, 1.0f);
    glm::mat4 iden = glm::mat4(1.0f);
    glUniformMatrix4fv(glGetUniformLocation(gShader, "projection"), 1, GL_FALSE, glm::value_ptr(ortho));
    glUniformMatrix4fv(glGetUniformLocation(gShader, "view"), 1, GL_FALSE, glm::value_ptr(iden));
    glDisable(GL_DEPTH_TEST);
    glUniform1i(glGetUniformLocation(gShader, "isHUD"), 1);

    float cx = SCR_WIDTH - 110.0f, cy = 110.0f, R = 85.0f;

    setColor(0.15f, 0.15f, 0.20f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(cx, cy, 0)), glm::vec3(R * 2.2f, R * 2.2f, 1))); boxMesh.draw();
    setColor(0.35f, 0.35f, 0.40f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(cx, cy, 0)), glm::vec3(R * 2.0f, R * 2.0f, 1))); boxMesh.draw();
    setColor(0.15f, 0.15f, 0.20f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(cx, cy, 0)), glm::vec3(R * 1.82f, R * 1.82f, 1))); boxMesh.draw();

    float ratio = glm::clamp(fabsf(speed) / maxSpeed, 0.0f, 1.0f);
    int   bars = 30;
    float sA = PI * 1.15f, eA = PI * 1.85f;
    for (int i = 0; i < bars; i++) {
        float t = (float)i / bars, ang = sA + t * (eA - sA);
        float bx = cx + cosf(ang) * R * 0.75f, by = cy + sinf(ang) * R * 0.75f;
        if (t < ratio) {
            if (t < 0.55f) setColor(0.2f, 1.0f, 0.4f);
            else if (t < 0.80f) setColor(1.0f, 0.95f, 0.1f);
            else                setColor(1.0f, 0.3f, 0.3f);
        }
        else setColor(0.35f, 0.35f, 0.40f);
        glm::mat4 bar = glm::rotate(glm::translate(iden, glm::vec3(bx, by, 0)), ang, glm::vec3(0, 0, 1));
        setModel(glm::scale(bar, glm::vec3(3.5f, 14.0f, 1.0f))); boxMesh.draw();
    }

    float na = sA + ratio * (eA - sA);
    setColor(1.0f, 1.0f, 1.0f);
    glm::mat4 ndl = glm::translate(glm::rotate(glm::translate(iden, glm::vec3(cx, cy, 0)), na - 1.65f, glm::vec3(0, 0, 1)), glm::vec3(0, R * 0.3f, 0));
    setModel(glm::scale(ndl, glm::vec3(2.5f, R * 0.7f, 1.0f))); boxMesh.draw();

    setColor(0.9f, 0.9f, 0.9f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(cx, cy, 0)), glm::vec3(11, 11, 1))); boxMesh.draw();

    int kmh = (int)(fabsf(speed) * 3.6f);
    float dw = 26.0f, dh = 36.0f, dy = cy - dh / 2 - 8.0f;
    if (ratio < 0.55f) setColor(0.2f, 1.0f, 0.4f);
    else if (ratio < 0.80f) setColor(1.0f, 0.95f, 0.1f);
    else                    setColor(1.0f, 0.3f, 0.3f);
    drawDigit(kmh / 100, cx - dw - 3.0f, dy, dw, dh, iden);
    drawDigit((kmh % 100) / 10, cx, dy, dw, dh, iden);
    drawDigit(kmh % 10, cx + dw + 3.0f, dy, dw, dh, iden);

    float sx = 110.0f, sy = 70.0f;
    setColor(0.15f, 0.15f, 0.20f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(sx, sy, 0)), glm::vec3(196, 72, 1))); boxMesh.draw();
    setColor(0.35f, 0.35f, 0.40f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(sx, sy, 0)), glm::vec3(188, 64, 1))); boxMesh.draw();
    setColor(0.15f, 0.15f, 0.20f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(sx, sy, 0)), glm::vec3(180, 56, 1))); boxMesh.draw();

    setColor(1.0f, 0.98f, 0.3f);
    setModel(glm::scale(glm::translate(iden, glm::vec3(sx - 68.0f, sy, 0)), glm::vec3(20, 20, 1))); boxMesh.draw();

    float sdw = 20.0f, sdh = 30.0f, sdy = sy - sdh / 2;
    setColor(1.0f, 0.98f, 0.3f);
    drawDigit(score / 100, sx - 22.0f, sdy, sdw, sdh, iden);
    drawDigit((score % 100) / 10, sx + 1.0f, sdy, sdw, sdh, iden);
    drawDigit(score % 10, sx + 24.0f, sdy, sdw, sdh, iden);

    float cc[2][3] = { {0.3f,1.0f,0.3f},{1.0f,0.8f,0.2f} };
    for (int i = 0; i < 2; i++) {
        bool act = (i == camMode);
        setColor(0.15f, 0.15f, 0.20f);
        setModel(glm::scale(glm::translate(iden, glm::vec3(SCR_WIDTH - 22.0f, SCR_HEIGHT - 18.0f - i * 22.0f, 0)), glm::vec3(34, 18, 1))); boxMesh.draw();
        setColor(cc[i][0], cc[i][1], cc[i][2]);
        setModel(glm::scale(glm::translate(iden, glm::vec3(SCR_WIDTH - 22.0f, SCR_HEIGHT - 18.0f - i * 22.0f, 0)), glm::vec3(act ? 15.0f : 7.0f, act ? 15.0f : 7.0f, 1))); boxMesh.draw();
    }

    glUniform1i(glGetUniformLocation(gShader, "isHUD"), 0);
    glEnable(GL_DEPTH_TEST);
}