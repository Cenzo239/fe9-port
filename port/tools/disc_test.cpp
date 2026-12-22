/* disc_test.cpp: DiscImage against a plain image, without the game (tools/port/test_disc_formats.py).
     fe9_disc_test IMAGE PLAIN    every byte of both is the same, sequentially and at random offsets
                                  from two threads; prints the times
     fe9_disc_test IMAGE          prints the open result (0 ok, 1 unreadable, 2 not a disc,
                                  3 incomplete, also when only DiscImage::complete says so)
     fe9_disc_test --scan IMAGE   reads the first 16 MB; exit 0 fine, 1 an error was returned
     fe9_disc_test --nod          prints the path of the nod library */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <random>
#include <thread>
#include <vector>

#include "fe9/discimage.h"

static double now() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

int main(int argc, char** argv) {
    if (argc < 2) return 2;
    if (!strcmp(argv[1], "--nod")) return puts(fe9_nod_library().c_str()) < 0;
    if (argc > 2 && !strcmp(argv[1], "--scan")) {   /* damaged images: an error, never a crash */
        DiscImage d;
        if (d.open(argv[2]) != DiscImage::Ok) return 1;
        std::vector<uint8_t> x(1 << 16);
        int bad = 0;
        for (uint64_t o = 0; o < 0x1000000; o += x.size()) bad += !d.read(x.data(), x.size(), o);
        return bad != 0;
    }
    DiscImage a, b;
    int r = a.open(argv[1]);
    if (r == DiscImage::Ok && !a.complete()) r = DiscImage::Incomplete;
    if (argc < 3) return printf("%d\n", r) < 0;
    if (r != DiscImage::Ok || b.open(argv[2]) != DiscImage::Ok) return puts("cannot open"), 1;
    FILE* f = fopen(argv[2], "rb");
    if (!f) return 1;
    fseek(f, 0, SEEK_END);
    const uint64_t size = (uint64_t)ftell(f);
    fclose(f);
    double t = now();
    std::vector<uint8_t> x(1 << 20), y(1 << 20);
    for (uint64_t o = 0; o < size; o += x.size()) {
        size_t n = (size_t)std::min<uint64_t>(x.size(), size - o);
        if (!a.read(x.data(), n, o) || !b.read(y.data(), n, o) || memcmp(x.data(), y.data(), n))
            return printf("differs in the MB at %#llx\n", (unsigned long long)o), 1;
    }
    const double seq = now() - t;
    std::atomic<int> bad{0};
    double worst[2] = {};
    t = now();
    auto work = [&](int k) {
        std::mt19937_64 g((unsigned)k + 1);
        std::vector<uint8_t> p(1 << 16), q(1 << 16);
        for (int i = 0; i < 2000; i++) {
            size_t n = 1 + g() % p.size();
            uint64_t o = g() % (size - n);
            double s = now();
            bool ok = a.read(p.data(), n, o);
            worst[k] = std::max(worst[k], now() - s);
            if (!ok || !b.read(q.data(), n, o) || memcmp(p.data(), q.data(), n)) bad++;
        }
    };
    std::thread t0(work, 0), t1(work, 1);
    t0.join(), t1.join();
    printf("%s: %.0f MB/s, random 1-64 KB read %.2f ms (worst %.1f ms), %d bad\n", bad ? "FAIL" : "ok",
           (double)size / 1e6 / seq, (now() - t) / 4000 * 1e3, std::max(worst[0], worst[1]) * 1e3, bad.load());
    return bad ? 1 : 0;
}
