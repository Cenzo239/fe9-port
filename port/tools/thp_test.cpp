/* thp_test: checks dol-extra/thp_host.cpp without the game.
 *   thp_test FILE.thp OUTDIR [frame...]   -> OUTDIR/frame_N.ppm (RGB), OUTDIR/audio.wav (all frames)
 * clang++ -std=c++17 -O2 port/tools/thp_test.cpp port/dol-extra/thp_host.cpp -o build/thp_test */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
extern "C" int THPInit(void);
extern "C" int32_t fe9_thp_video_decode(void*, void*, void*, void*);
extern "C" uintptr_t fe9_win = 0;
extern "C" uint32_t fe9_thp_audio_decode(int16_t*, uint8_t*, int32_t);
static uint32_t be32(const uint8_t* p) { return (uint32_t)p[0] << 24 | p[1] << 16 | p[2] << 8 | p[3]; }
static uint8_t untile(const uint8_t* pl, unsigned w, unsigned x, unsigned y) {
    return pl[((y >> 2) * (w >> 3) + (x >> 3)) * 32 + (y & 3) * 8 + (x & 7)];
}
int main(int argc, char** argv) {
    if (argc < 3) { fprintf(stderr, "usage: thp_test FILE OUTDIR [frame...]\n"); return 2; }
    FILE* f = fopen(argv[1], "rb");
    if (!f) return 1;
    std::vector<uint8_t> d;
    fseek(f, 0, SEEK_END); d.resize(ftell(f)); fseek(f, 0, SEEK_SET);
    fread(d.data(), 1, d.size(), f); fclose(f);
    const uint8_t* h = d.data();
    if (memcmp(h, "THP", 3)) { fprintf(stderr, "not THP\n"); return 1; }
    uint32_t version = be32(h + 4), nframes = be32(h + 20), firstSize = be32(h + 24);
    uint32_t compOff = be32(h + 32), movieOff = be32(h + 40);
    uint32_t ncomp = be32(h + compOff);
    const uint8_t* types = h + compOff + 4;
    const uint8_t* info = h + compOff + 20;
    unsigned W = 0, H = 0, chans = 0, freq = 0;
    for (unsigned c = 0; c < ncomp; c++) {
        if (types[c] == 0) { W = be32(info); H = be32(info + 4); info += version >= 0x11000 ? 12 : 8; }
        else if (types[c] == 1) { chans = be32(info); freq = be32(info + 4); info += version >= 0x11000 ? 16 : 12; }
    }
    printf("version %#x frames %u comps %u video %ux%u audio %u ch %u Hz\n", version, nframes, ncomp, W, H, chans, freq);
    THPInit();
    std::vector<int> want;
    for (int i = 3; i < argc; i++) want.push_back(atoi(argv[i]));
    std::vector<uint8_t> Y(W * H), U(W * H / 4), V(W * H / 4);
    std::vector<int16_t> pcm;
    uint32_t off = movieOff, size = firstSize;
    for (uint32_t fr = 0; fr < nframes && off + size <= d.size(); fr++) {
        const uint8_t* fp = h + off;
        uint32_t next = be32(fp);
        const uint8_t* data = fp + 8 + 4 * ncomp;
        for (unsigned c = 0; c < ncomp; c++) {
            uint32_t cs = be32(fp + 8 + 4 * c);
            if (types[c] == 0) {
                bool w = false;
                for (int x : want) w |= x == (int)fr;
                if (w) {
                    int r = fe9_thp_video_decode((void*)data, Y.data(), U.data(), V.data());
                    std::string p = std::string(argv[2]) + "/frame_" + std::to_string(fr) + ".ppm";
                    FILE* o = fopen(p.c_str(), "wb");
                    fprintf(o, "P6\n%u %u\n255\n", W, H);
                    for (unsigned y = 0; y < H; y++)
                        for (unsigned x = 0; x < W; x++) {
                            float yy = untile(Y.data(), W, x, y), cb = untile(U.data(), W / 2, x / 2, y / 2) - 128.f,
                                  cr = untile(V.data(), W / 2, x / 2, y / 2) - 128.f;
                            float rgb[3] = {yy + 1.402f * cr, yy - 0.344136f * cb - 0.714136f * cr, yy + 1.772f * cb};
                            for (float v : rgb) fputc(v < 0 ? 0 : v > 255 ? 255 : (int)v, o);
                        }
                    fclose(o);
                    printf("frame %u -> %s (rc %d)\n", fr, p.c_str(), r);
                }
            } else if (types[c] == 1) {
                std::vector<int16_t> buf(2 * 0x10000);
                uint32_t n = fe9_thp_audio_decode(buf.data(), (uint8_t*)data, 0);
                pcm.insert(pcm.end(), buf.begin(), buf.begin() + 2 * n);
            }
            data += cs;
        }
        off += size;
        size = next;
    }
    if (!pcm.empty()) {
        std::string p = std::string(argv[2]) + "/audio.wav";
        FILE* o = fopen(p.c_str(), "wb");
        uint32_t bytes = pcm.size() * 2, rate = freq ? freq : 32000;
        auto w32 = [&](uint32_t v) { fwrite(&v, 4, 1, o); };
        auto w16 = [&](uint16_t v) { fwrite(&v, 2, 1, o); };
        fwrite("RIFF", 1, 4, o); w32(36 + bytes); fwrite("WAVEfmt ", 1, 8, o); w32(16); w16(1); w16(2); w32(rate);
        w32(rate * 4); w16(4); w16(16); fwrite("data", 1, 4, o); w32(bytes);
        fwrite(pcm.data(), 2, pcm.size(), o); fclose(o);
        printf("audio %zu samples -> %s\n", pcm.size() / 2, p.c_str());
    }
    return 0;
}
