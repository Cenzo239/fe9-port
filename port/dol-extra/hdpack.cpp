/* hdpack.cpp: does a folder hold HD textures for this game?
 *
 * Every Dolphin texture pack names its files tex1_<size>_<hash>..., for any game, so the names
 * alone say nothing. hdpack_keys.inc (tools/mods/gen_pack_keys.py) has a number for each texture
 * of Path of Radiance; a file counts when the game would really load it. */
#include "fe9/hdpack.h"

#include <dolphin/gx.h>
#include <aurora/texture.hpp>

#include <algorithm>
#include <cinttypes>
#include <cstdio>
#include <filesystem>
#include <iterator>
#include <mutex>
#include <set>
#include <thread>

namespace fs = std::filesystem;

namespace {

const uint64_t kKeys[] = {
#include "hdpack_keys.inc"
};

/* the number of a texture in kKeys: FNV-1a 64 of its name without "tex1_" (gen_pack_keys.py) */
uint64_t number(const aurora::texture::TextureSourceKey& k) {
    char s[96], tlut[24] = "";
    if (k.hasTlut) {
        if (k.tlutHash == aurora::texture::kWildcardTlutHash) snprintf(tlut, sizeof tlut, "$_");
        else snprintf(tlut, sizeof tlut, "%016" PRIx64 "_", k.tlutHash);
    }
    snprintf(s, sizeof s, "%ux%u_%016" PRIx64 "_%s%u", (unsigned)k.width, (unsigned)k.height, k.textureHash, tlut,
             (unsigned)k.format);
    uint64_t h = 0xCBF29CE484222325ull;
    for (const char* c = s; *c; c++) h = (h ^ (unsigned char)*c) * 0x100000001B3ull;
    return h;
}

/* further mip levels of a texture: <name>_mip1.png */
bool isMip(const std::string& stem) {
    size_t p = stem.rfind("_mip");
    return p != std::string::npos && p + 4 < stem.size() && stem.find_first_not_of("0123456789", p + 4) == std::string::npos;
}

std::string grouped(int n) {
    std::string s = std::to_string(n);
    for (int p = (int)s.size() - 3; p > 0; p -= 3) s.insert((size_t)p, ",");
    return s;
}

std::mutex gLock;
std::string gDir;        /* the folder gPack is about */
HdPack gPack;
bool gKnown;

}  // namespace

HdPack fe9_hdpack_scan(const std::string& dir) {
    HdPack p;
    std::set<uint64_t> seen;
    std::error_code ec;
    for (auto it = fs::recursive_directory_iterator(dir, fs::directory_options::skip_permission_denied |
                                                             fs::directory_options::follow_directory_symlink, ec);
         !ec && it != fs::recursive_directory_iterator(); it.increment(ec)) {
        std::error_code e2;
        if (!it->is_regular_file(e2)) continue;
        const auto u8 = it->path().filename().u8string();
        const std::string name(u8.begin(), u8.end());
        if (name.compare(0, 5, "tex1_") != 0) continue;
        const auto key = aurora::texture::parse_replacement_filename(name);   /* also checks .png / .dds */
        if (!key || isMip(name.substr(0, name.rfind('.')))) continue;
        const uint64_t n = number(*key);
        if (!seen.insert(n).second) continue;
        p.files++;
        p.game += std::binary_search(std::begin(kKeys), std::end(kKeys), n);
    }
    return p;
}

std::string fe9_hdpack_text(const HdPack& p) {
    if (p.ok()) return grouped(p.game) + (p.game == 1 ? " texture" : " textures") + " for Path of Radiance found.";
    if (!p.files) return "That folder has no texture files (tex1_...) in it or its subfolders.";
    if (!p.game)
        return "The textures in that folder are not for Path of Radiance (" + grouped(p.files) + " checked, none fits).";
    return "Only " + grouped(p.game) + " of the " + grouped(p.files) +
           " textures in that folder are for Path of Radiance. Choose the folder of the Path of Radiance pack itself.";
}

bool fe9_hdpack_status(const std::string& dir, HdPack& out) {
    std::lock_guard<std::mutex> g(gLock);
    if (gDir != dir) {
        gDir = dir;
        gKnown = false;
        std::thread([dir] {
            HdPack p = fe9_hdpack_scan(dir);
            std::lock_guard<std::mutex> g2(gLock);
            if (gDir == dir) gPack = p, gKnown = true;
        }).detach();
    }
    if (gKnown) out = gPack;
    return gKnown;
}

void fe9_hdpack_known(const std::string& dir, const HdPack& p) {
    std::lock_guard<std::mutex> g(gLock);
    gDir = dir;
    gPack = p;
    gKnown = true;
}
