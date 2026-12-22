/* side_pattern.cpp: the ornament beside the 4:3 pictures of a talk in 16:9 (gx_aurora.cpp, "16:9";
   docs/port/WIDESCREEN.md). Drawn here, no game data: dark stone with a vine pressed into it and
   a thin frame that is open towards the picture, in the manner of Radiant Dawn's side panels.
   The left side; the right one is its mirror image. */
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace {
constexpr int K = 2, W = 102, H = 448, w = W * K, h = H * K;   /* texels per unit; units: 4:3 pixels */
constexpr float kPi = 3.14159265f;
struct P { float x, y, f; };   /* f: thickness */

float rnd(int x, int y, int seed) {
    uint32_t v = (uint32_t)x * 0x9E3779B1u ^ (uint32_t)y * 0x85EBCA77u ^ (uint32_t)seed * 0xC2B2AE3Du;
    v ^= v >> 15, v *= 0x2C1B3C6Du, v ^= v >> 12, v *= 0x297A2D39u, v ^= v >> 15;
    return (float)(v >> 8) / 16777216.f - 0.5f;
}
float noise(float x, float y, int seed) {
    const int xi = (int)x, yi = (int)y;
    float fx = x - (float)xi, fy = y - (float)yi;
    fx = fx * fx * (3 - 2 * fx), fy = fy * fy * (3 - 2 * fy);
    const float a = rnd(xi, yi, seed), b = rnd(xi + 1, yi, seed), c = rnd(xi, yi + 1, seed), d = rnd(xi + 1, yi + 1, seed);
    return (a + (b - a) * fx) * (1 - fy) + (c + (d - c) * fx) * fy;
}
struct Relief {
    std::vector<float> v = std::vector<float>((size_t)w * h);
    void stroke(const std::vector<P>& p, float wd) {
        for (size_t i = 1; i < p.size(); i++) {
            const P &a = p[i - 1], &b = p[i];
            const int x0 = std::max(0, (int)((std::min(a.x, b.x) - 4) * K)), x1 = std::min(w - 1, (int)((std::max(a.x, b.x) + 4) * K));
            const int y0 = std::max(0, (int)((std::min(a.y, b.y) - 4) * K)), y1 = std::min(h - 1, (int)((std::max(a.y, b.y) + 4) * K));
            const float dx = b.x - a.x, dy = b.y - a.y, l = dx * dx + dy * dy + 1e-9f;
            for (int y = y0; y <= y1; y++)
                for (int x = x0; x <= x1; x++) {
                    const float px = ((float)x + .5f) / K - a.x, py = ((float)y + .5f) / K - a.y;
                    const float t = std::clamp((px * dx + py * dy) / l, 0.f, 1.f), ex = px - t * dx, ey = py - t * dy;
                    const float f = a.f + (b.f - a.f) * t, s = wd * f;
                    float& o = v[(size_t)y * w + x];
                    o = std::max(o, std::exp(-(ex * ex + ey * ey) / (2 * s * s)) * std::min(1.f, .45f + .55f * f));
                }
        }
    }
    /* a tendril: starts at x, y towards `ang`, curls more and more (`turn` turns in all) */
    void tendril(float x, float y, float ang, float len, float turn, float wd) {
        constexpr int n = 72;
        constexpr float c = 1.75f;
        std::vector<P> p{{x, y, 1.f}};
        for (int i = 0; i < n; i++) {
            const float t = ((float)i + .5f) / n;
            ang += turn * (c + 1) * std::pow(t, c) * 2 * kPi / n;
            x += std::cos(ang) * len / n, y += std::sin(ang) * len / n;
            p.push_back({x, y, 1 - .5f * t});
        }
        stroke(p, wd);
    }
};
} // namespace

/* w x h RGB, rows from the top; the picture is at the right */
void fe9_side_pattern(std::vector<uint8_t>& rgb, int& ow, int& oh) {
    Relief r;
    r.stroke({{W + 2, 12, 1}, {13, 12, 1}, {13, H - 12, 1}, {W + 2, H - 12, 1}}, .55f);
    /* the vine, point-symmetric about the middle */
    constexpr float cx = 56;
    auto stem = [](float y) { return cx + 16 * std::sin(2 * kPi * (y - H / 2) / (H / 2)); };
    std::vector<P> s;
    for (int y = 30; y <= H - 30; y += 2) s.push_back({stem((float)y), (float)y, 1.f});
    r.stroke(s, .7f);
    static const float kT[][5] = {   /* y, direction, length, turns, thickness */
        {222, -1.95f, 150, -1.45f, .68f}, {190, -.75f, 122, 1.4f, .66f}, {150, -2.3f, 124, -1.4f, .64f},
        {116, -.85f, 108, 1.4f, .62f},    {82, -2.35f, 92, -1.35f, .6f}, {56, -.7f, 74, 1.35f, .58f}};
    for (int half = 0; half < 2; half++) {
        auto put = [&](float x, float y, float a, float l, float t, float d) {
            half ? r.tendril(2 * cx - x, H - y, a + kPi, l, t, d) : r.tendril(x, y, a, l, t, d);
        };
        for (auto& t : kT) {
            put(stem(t[0]), t[0], t[1], t[2], t[3], t[4]);
            put(stem(t[0] - 8), t[0] - 8, t[1] * .5f - .8f, t[2] * .4f, -t[3] * .85f, t[4] * .75f);
        }
        put(stem(30), 30, -1.6f, 42, -1.2f, .58f);
    }
    ow = w, oh = h;
    rgb.resize((size_t)w * h * 3);
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++) {
            const float ux = (float)x / K, uy = (float)y / K;
            float l = 47 + 7 * noise(ux / 3, uy / 3, 1) + 10 * noise(ux / 9, uy / 9, 2) + 15 * noise(ux / 34, uy / 34, 3) + 7 * rnd(x, y, 4);
            const float v = r.v[(size_t)y * w + x];
            /* raised, lit from the upper left */
            const float e = x && y && x < w - 1 && y < h - 1 ? r.v[(size_t)(y + 1) * w + x + 1] - r.v[(size_t)(y - 1) * w + x - 1] : 0.f;
            l += 17 * v + 17 * e;
            const float edge = (float)W - ux;   /* a shadow beside the picture */
            l *= .5f + .5f * std::clamp(edge / 7, 0.f, 1.f);
            uint8_t* o = &rgb[((size_t)y * w + x) * 3];
            const float tint[3] = {1.07f, .99f, .85f};
            for (int c = 0; c < 3; c++) o[c] = (uint8_t)std::clamp(l * tint[c], 0.f, 255.f);
        }
}
