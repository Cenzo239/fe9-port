/* Battle models on the map (docs/port/MODS.md "Battle models on the map").

   The mod folder <mods>/battle-models/ (tools/mods/battle_models/build_battle_models.py) holds
   one virtual map-model folder per battle model, files/ymu/bm_<model>/ (skeleton + mesh in
   pack.cmp, battle textures tex_<k>.tpl, every battle motion), which exist only in the mod
   (dvd_dol.cpp adds them after the FST), and units.txt, the battle scene's own choice
   (zdbx/jobList.dbx, zu/<model>_prm.dbx):
     R <AID | JID | JID,PID> <model>     battle model of a unit
     M <model> <scale> <tex army0..3>    size on the map, battle texture per army
     T <model> <PID | AID> <tex>         person / animation set texture
     Z <model> <PID> <factor>            one person's size on top of M (Brom, Muarim: Enzo)
     W <model> <factor>                  weapon size of the model (Black Knight, Titania: Enzo)
     G <model> <motion> ...              battle motions in the folder
     S / C <model> <joint> ...           mounted: the rider's joints / its cape chains
     A <model> <joint> <parent> <12 f>   mounted: the right arm at the battle idle (local)

   Hooks (game code, TARGET_PC):
   - fe9_bm_record: every resolution of a unit's FE8Anim record (the inline resolver after
     fn_8000D354 "AID_<set>_<weapon>") hands humanoid units a copy of the record whose folder
     is bm_<model>/ and whose army texture bytes pick the battle textures. The map code then
     loads skeleton, mesh, textures and motions from there as for any map model.
   - fe9_bm_motion_path (fn_8004AFD4): the motion file of a copied record: for wait / move /
     ready / event the unit's map motion retargeted onto the battle skeleton
     (ymu/bm_<model>/<map folder>/, when the builder made one), else the matching battle
     motion (atk1 -> at1 / lda, damage -> dam, ...; wait -> poi without a retarget).
   - fe9_unit_model_scale (fn_8004E040): battle models are smaller than map models; the unit
     matrix gets the model's size (units.txt) times map.battle_models_scale / 1.8.
   - fe9_bm_weapon_draw (fn_8004D3A4, after the unit is queued): battle models carry no weapon;
     the equipped item's xwp/<id>/<id>.cmp is loaded into its own actor, put on the hand node
     (_r_hand_, bows _l_hand_) as the class change scene does (fn_801EEDB4: actor matrix x node
     matrix x fn_800656C8 joint orient correction) and queued with the unit. The node index
     is searched by name here: fn_8006135C only finds nodes the loader marked. fe9_bm_unit_release (fn_8004E9D8 /
     fn_8004EA60) frees it with the unit model.

   settings.ini: map.battle_models_scale (1.8 = sizes as in units.txt), map.battle_models_weapons
   (on/off), map.battle_models_weapon_scale, map.battle_models_mount_scale (mounted units),
   map.battle_models_rider_scale (their rider, about the hips),
   map.battle_models_wyvern_lance / map.battle_models_pegasus_lance (0..4: how the rider holds the weapon, default 3),
   map.battle_models_wyvern_saddle (wyvern riders on the saddle, default on),
   map.battle_models_wyvern_seat (with the saddle off: riders moved back along the spine),
   map.battle_models_wyvern_arm / map.battle_models_pegasus_arm (the lance arm, 0..3). The mod switch itself is mods.battle-models (restart). FE9_TRACE_BM=1 logs. */
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <algorithm>
#include <array>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "../aurora/png_min.h"
#include "fe9/endian.h"
#include "fe9/gamemenu.h"
#include "fe9/host.h"
#include "fe9/mods.h"

extern "C" {
const char* fe9_user_dir(void);   /* app_mac.cpp */
int fe9_dvd_exists(const char* path);   /* dvd_dol.cpp */
/* game code */
void* fn_8000D354(int8_t* name);
void* fn_80037D54(void* unit);
void* fn_8005C82C(char* name, uint16_t flags);
void fn_8005C7E8(uint32_t handle);
void fn_8005F4F4(void* actor, int32_t gpath);
void fn_8005F554(void* actor, void* gspath);
void fn_8005F494(void* actor, void* tplpath);
void fn_8005F7B0(void* actor, uint8_t alpha);
void fn_8006140C(void* actor);
void fn_800616A0(void* actor);
int32_t* fn_80061870(void);
int32_t fn_8006135C(void* actor, void* name);
void fn_80060F70(void* actor, int32_t node, float* out);
void fn_800609DC(uint8_t* actor);
void fn_8006CAD4(uint8_t* actor);
void fn_8006D378(void* actor);   /* envelope skinning from the +0x64 matrices */
void* fn_800656C8(void* nodeEntry, void* out);   /* inverse joint orient of a node (and parents) */
}

namespace {
bool trace() { static int t = -1; if (t < 0) t = getenv("FE9_TRACE_BM") ? 1 : 0; return t; }

uint32_t rd32(const void* p, unsigned off) { uint32_t v; memcpy(&v, (const uint8_t*)p + off, 4); return v; }
void wr32(void* p, unsigned off, uint32_t v) { memcpy((uint8_t*)p + off, &v, 4); }
const char* str32(const void* p, unsigned off) {
    uint32_t v = rd32(p, off);
    return v ? (const char*)fe9_p32(v) : nullptr;
}
/* a string the game can keep (window memory) */
char* winStr(const std::string& s) {
    char* c = (char*)fe9_alloc(s.size() + 1, 4);
    memcpy(c, s.c_str(), s.size() + 1);
    return c;
}

struct Model {
    std::string name;
    float scale = 1.8f;
    int army[4] = {0, 0, 0, 0};
    std::map<std::string, int> keyed;   /* PID_ / AID_ -> tex */
    std::map<std::string, float> psize; /* PID_ -> size factor (Z lines) */
    float wsize = 1.f;                  /* weapon size factor (W line) */
    float wsizeT[8] = {1, 1, 1, 1, 1, 1, 1, 1};   /* per item type (V line: model type size) */
    std::set<std::string> motions;
    std::set<std::string> runs;         /* its own runs in place, fit for the map's walk (N line) */
    std::map<std::string, std::string> pick;   /* "*" / PID_ -> motions of standing armed, standing
                                                  unarmed, walking: b battle, m map (U lines) */
    std::vector<std::string> rider;     /* mounted: the rider's joints, "Hips" first (S line) */
    std::vector<std::vector<std::string>> cloth;   /* the rider's cape / skirt chains (C lines) */
    struct Arm { std::string joint, parent; float local[12]; };
    std::vector<Arm> arm;               /* the rider's right arm at the battle idle (A lines) */
};
/* B lines: a PID or a model -> the weapons (record suffixes, kSuffix) it fights with the battle motions with; "*" all, "-" none */
std::map<std::string, std::string> gFightOwn;
std::map<std::string, Model> gModels;
std::unordered_map<std::string, std::string> gRules;
std::string gRoot;   /* the mods folder (units.txt, files/) */
bool gLoaded, gOn;

void load() {
    if (gLoaded) return;
    gLoaded = true;
    const char* e = getenv("FE9_MODS");
    if (e && (!strcmp(e, "off") || !strcmp(e, "0"))) return;
    const char* on = fe9_setting("mods.battle-models");
    if (on && !strcmp(on, "off")) return;
    std::string root = getenv("FE9_MODS_DIR") ? getenv("FE9_MODS_DIR") : std::string(fe9_user_dir()) + "/mods";
    gRoot = root;
    std::ifstream f(root + "/battle-models/units.txt");
    if (!f) return;
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;
        if (tag == "R") {
            std::string k, m;
            ss >> k >> m;
            gRules[k] = m;
        } else if (tag == "M") {
            Model md;
            ss >> md.name >> md.scale >> md.army[0] >> md.army[1] >> md.army[2] >> md.army[3];
            gModels[md.name] = md;
        } else if (tag == "W") {
            std::string m;
            float z = 1.f;
            ss >> m >> z;
            if (ss && z > 0.2f && z < 5.f) gModels[m].wsize = z;
        } else if (tag == "V") {
            std::string m;
            int t = -1;
            float z = 1.f;
            ss >> m >> t >> z;
            if (ss && t >= 0 && t < 8 && z > 0.2f && z < 5.f) gModels[m].wsizeT[t] = z;
        } else if (tag == "Z") {
            std::string m, k;
            float z = 1.f;
            ss >> m >> k >> z;
            if (ss && z > 0.2f && z < 5.f) gModels[m].psize[k] = z;
        } else if (tag == "T") {
            std::string m, k;
            int t = 0;
            ss >> m >> k >> t;
            gModels[m].keyed[k] = t;
        } else if (tag == "S") {
            std::string m, n;
            ss >> m;
            while (ss >> n) gModels[m].rider.push_back(n);
        } else if (tag == "C") {
            std::string m, n;
            ss >> m;
            std::vector<std::string> ch;
            while (ss >> n) ch.push_back(n);
            if (!ch.empty()) gModels[m].cloth.push_back(ch);
        } else if (tag == "A") {
            std::string m;
            Model::Arm a;
            ss >> m >> a.joint >> a.parent;
            for (float& v : a.local) ss >> v;
            if (ss) gModels[m].arm.push_back(a);
        } else if (tag == "G") {
            std::string m, g;
            ss >> m;
            while (ss >> g) gModels[m].motions.insert(g);
        } else if (tag == "N") {
            std::string m, g;
            ss >> m;
            while (ss >> g) gModels[m].runs.insert(g);
        } else if (tag == "U") {
            std::string m, k, p;
            ss >> m >> k >> p;
            if (p.size() == 3) gModels[m].pick[k] = p;
        } else if (tag == "B") {   /* who fights on the map with the battle scene's motions */
            std::string k, w = "*";
            ss >> k >> w;
            if (!k.empty()) gFightOwn[k] = w.empty() ? "*" : w;
        }
    }
    gOn = !gRules.empty();
    fprintf(stderr, "fe9: battle models: %zu rules, %zu models\n", gRules.size(), gModels.size());
}

/* copies of FE8Anim records (window memory, never freed): key -> copy */
std::unordered_map<std::string, uint8_t*> gCopies;
std::unordered_map<uint32_t, const Model*> gCopyModel;   /* copy (window offset) -> model */
std::set<uint32_t> gCopyFightOwn;                        /* their copies */
std::unordered_map<uint32_t, std::string> gCopyPick;     /* copy -> its U line ("bbb": see Model::pick) */
std::unordered_map<uint32_t, std::string> gCopyFolder;   /* copy -> the original map folder */
std::unordered_map<std::string, bool> gExists;            /* virtual file -> exists */

struct Weapon {
    const void* item = nullptr;   /* equipped item data the weapon was loaded for */
    void* actor = nullptr;
    uint32_t pack = 0;
    int node = -1;
    int type = 0;                 /* item +0x12: 0 sword, 1 lance, 2 axe, 3 bow */
    uint32_t unitPack = 0;        /* unit +0x164 when loaded: a reloaded unit model drops it */
    float edge[2] = {0.f, 0.f};   /* the trail's two points on the weapon's z axis, 0 = not looked up */
};
struct UnitState {
    const Model* model = nullptr;
    Weapon w;
    std::vector<int> rider;       /* rider node indices (Hips first), for riderPack */
    std::vector<int> clothOf;     /* per rider node: index into cloth roots or -1 */
    std::vector<int> clothRoot;   /* cloth chain roots (node indices) */
    uint32_t riderPack = 0;       /* unit +0x164 the joint lists below belong to, 0 = none: a pack of
                                     another model can get the same address (the next map), so a
                                     released unit and a new map heap clear it */
    const Model* riderModel = nullptr;
    float riderHips[12];          /* the rider hips matrix as last scaled (not scaled twice) */
    float riderHipsUi[12] = {};   /* the same for the menus' copy of the unit model */
    float riderS = 1.f;           /* the scale the rider's matrices carry now */
    std::vector<int> spine;       /* wyverns: the mount's spine and neck joints, tail to head */
    int wing = -1;                /* wyverns: the left wing root joint */
    int neck = -1;                /* wyverns: the neck joint that carries the saddle */
    std::vector<int> armIdx, armPar;   /* the A lines' joints and parents (node indices) */
    std::vector<bool> armUpper;        /* below RightArm (turned when the lance is aimed) */
    int rArm = -1, rHand = -1;
    std::string folder;           /* the unit's map folder (its FE8Anim record) */
    Weapon sh;                    /* the map model's shield on the left hand (shield.cmp) */
    Weapon ax;                    /* the map model's axe on the right hand (mapaxe.cmp) */
    Weapon ar;                    /* the arrow in the right hand while the bow is drawn (xwp/arrow) */
    uint8_t mapTex[4] = {0, 0, 0, 0};   /* the map model's texture per army (record +0xC) */
    float trail[6];               /* the trail's two points in the world, as last drawn */
    bool trailOk = false;
    bool battleStand = false;     /* stands in the battle idle, so without the map model's shield */
};
std::unordered_map<uint32_t, UnitState> gUnits;   /* unit (low 32 bits) -> state */

const char* const kSuffix[] = {"_N", "_SW", "_AX", "_HA", "_SP", "_JA", "_BW", "_EX"};

std::string baseAid(const char* n) {
    std::string s = n;
    for (const char* x : kSuffix) {
        size_t l = strlen(x);
        if (s.size() > l && !strcasecmp(s.c_str() + s.size() - l, x)) return s.substr(0, s.size() - l);
    }
    return s;
}

const Model* modelOf(void* unit, const std::string& aid, std::string* pidOut) {
    void* person = fe9_p32(rd32(unit, 0x188));
    void* job = fe9_p32(rd32(unit, 0x18C));
    if (!person || !job) return nullptr;
    if (((uint8_t*)unit)[3] & 4) {   /* transformed laguz: the counterpart class, as the resolver */
        const char* c = str32(job, 0xC);
        job = c ? fn_8000D354((int8_t*)c) : nullptr;
        if (!job) return nullptr;
    }
    const char* jid = str32(job, 0);
    const char* pid = str32(person, 0);
    if (!jid) return nullptr;
    *pidOut = pid ? pid : "";
    /* event doubles of a person (PID_TIAMAT_EV in the talk after the prologue, PID_IKE_EV1, ..)
       take the person's own rules and textures (T lines name the regular PID) */
    {
        std::string& po = *pidOut;
        size_t e = po.rfind("_EV");
        if (e != std::string::npos && e > 4 && po.find_first_not_of("0123456789", e + 3) == std::string::npos)
            po.erase(e);
    }
    pid = pidOut->empty() ? nullptr : pidOut->c_str();
    auto it = gRules.find(aid);
    if (it == gRules.end() && pid) it = gRules.find(std::string(jid) + "," + pid);
    if (it == gRules.end()) it = gRules.find(jid);
    if (it == gRules.end()) return nullptr;
    auto m = gModels.find(it->second);
    if (m == gModels.end() || m->second.motions.empty()) return nullptr;
    return &m->second;
}
}  // namespace

static std::string battleMotion(const Model* m, const std::string& pick, int motion, unsigned suf);

/* the unit's FE8Anim record -> the copy with the battle model folder (or rec unchanged) */
extern "C" void* fe9_bm_record(void* unit, void* rec) {
    load();
    if (!gOn || !unit || !rec) return rec;
    const char* name = str32(rec, 0);
    if (!name) return rec;
    std::string aid = baseAid(name), pid;
    const Model* m = modelOf(unit, aid, &pid);
    UnitState& us = gUnits[(uint32_t)(uintptr_t)unit];
    us.model = m;
    {
        const char* f = str32(rec, 4);
        std::string fs = f ? f : "";
        while (!fs.empty() && fs.back() == '/') fs.pop_back();
        us.folder = fs;
        memcpy(us.mapTex, (const uint8_t*)rec + 0xC, 4);
    }
    if (!m) {
        if (trace()) fprintf(stderr, "fe9: bm: %s (%s, %s) keeps %s\n", name, pid.c_str(), us.folder.c_str(), us.folder.c_str());
        return rec;
    }
    uint8_t tex[4];
    auto k = m->keyed.find(aid);
    if (k == m->keyed.end()) k = m->keyed.find(pid);
    for (int a = 0; a < 4; a++) tex[a] = (uint8_t)(k != m->keyed.end() ? k->second : m->army[a]);
    auto u = m->pick.find(pid);
    if (u == m->pick.end()) u = m->pick.find("*");
    const std::string pick = u != m->pick.end() ? u->second : "mmm";
    us.battleStand = !battleMotion(m, pick, 0, ((const uint8_t*)rec)[8]).empty();
    char key[160];
    auto fo = gFightOwn.find(pid);   /* the person's own line goes before the model's */
    if (fo == gFightOwn.end()) fo = gFightOwn.find(m->name);
    const bool own = fo != gFightOwn.end() && (fo->second == "*" || fo->second.find((char)('0' + ((const uint8_t*)rec)[8])) != std::string::npos);
    snprintf(key, sizeof key, "%s|%s|%d,%d,%d,%d|%s%s", name, m->name.c_str(), tex[0], tex[1], tex[2], tex[3], pick.c_str(), own ? "|f" : "");
    auto c = gCopies.find(key);
    if (c != gCopies.end()) return c->second;
    uint8_t* cp = (uint8_t*)fe9_alloc(0x20, 8);
    memcpy(cp, rec, 0x14);
    wr32(cp, 4, fe9_c32(winStr("bm_" + m->name + "/")));
    memcpy(cp + 0xC, tex, 4);
    gCopies[key] = cp;
    gCopyModel[fe9_c32(cp)] = m;
    gCopyPick[fe9_c32(cp)] = pick;
    if (own) gCopyFightOwn.insert(fe9_c32(cp));
    {
        const char* f = str32(rec, 4);   /* the map folder ("lord/"): its retargeted motions */
        std::string fs = f ? f : "";
        while (!fs.empty() && fs.back() == '/') fs.pop_back();
        gCopyFolder[fe9_c32(cp)] = fs;
    }
    if (trace()) fprintf(stderr, "fe9: bm: %s -> bm_%s tex %d %d %d %d\n", name, m->name.c_str(), tex[0], tex[1], tex[2], tex[3]);
    return cp;
}

/* fn_8004AFD4: motion file of a copied record (else NULL: the game's own path) */
/* map.battle_models_battle_motions: 1 (default) = every unit's own choice (U lines, picked by
   Enzo per unit in the comparison gallery): it stands in its battle idle or the map's idle, with and
   without a weapon in hand, and walks with its battle run or the map's walk; 0 = the map's
   motions for all, 2 = the battle motions for all. A model without a run of its own that stays in
   place (archers, mages, laguz birds, pegasi and wyverns: theirs is a take-off) walks with the
   map's motion. The motion names carry the skeleton's model name, not always the model's
   (amr2 has amr1_poi_sp), so only the end counts. "" = none */
static std::string battleMotion(const Model* m, const std::string& pick, int motion, unsigned suf) {
    int mode = (int)fe9_setting_float("map.battle_models_battle_motions", 1.f);
    if (mode <= 0) return "";
    bool stand = motion == 0 || motion == 16, walk = motion == 1 || motion == 15;
    if (!stand && !walk) return "";
    static const char* const kWp[] = {"no", "sw", "ax", "ax", "sp", "sp", "ar", "no"};
    if (mode == 1 && pick[walk ? 2 : suf >= 1 && suf <= 6 ? 0 : 1] != 'b') return "";
    const std::set<std::string>& from = walk ? m->runs : m->motions;
    const char* const want[] = {kWp[suf < 8 ? suf : 0], "no"};
    for (const char* wp : want) {
        std::string end = std::string(walk ? "_mov_" : "_poi_") + wp;
        for (const std::string& n : from)
            if (n.size() > end.size() && !n.compare(n.size() - end.size(), end.size(), end)) return n;
    }
    return walk && !from.empty() ? *from.begin() : "";   /* the run of another weapon type */
}

extern "C" char* fe9_bm_motion_path(void* rec, int motion) {
    auto it = gCopyModel.find((uint32_t)(uintptr_t)rec);   /* the caller may hand the 32-bit value back */
    if (it == gCopyModel.end()) return nullptr;
    const Model* m = it->second;
    if (motion < 0 || motion > 16) motion = 0;
    int32_t mask;
    memcpy(&mask, (uint8_t*)rec + 0x10, 4);
    if (!(mask & (1 << motion))) motion = 6;   /* as the game: a missing motion plays "tackle" */
    unsigned suf = ((uint8_t*)rec)[8];
    static char* buf;
    if (!buf) buf = (char*)fe9_alloc(128, 8);
    /* standing and walking: the map folder's own motion retargeted onto the battle skeleton
       (build_battle_models.py -> retarget_map.py), so units stand like map units instead of
       in the battle stance */
    if (std::string bn = battleMotion(m, gCopyPick[(uint32_t)(uintptr_t)rec], motion, suf); !bn.empty()) {
        snprintf(buf, 128, "ymu/bm_%s/%s.ga", m->name.c_str(), bn.c_str());
        if (trace()) fprintf(stderr, "fe9: bm motion %d%s -> %s (battle)\n", motion, kSuffix[suf < 8 ? suf : 0], buf);
        return buf;
    }
    static const char* const kMapName[17] = {"wait", "move", "atk1", "atk2", "crit", "rod", "tackle", "escape", "ready",
        "damage", 0, "dead", "magic1", "magic2", "crit2", "move2", "event"};   /* a fight on the map ("ready": the guard between the blows) is always the map model's */
    static const char* const kMapSuf[] = {"n", "sw", "ax", "ha", "sp", "ja", "bw", "ex"};
    auto fit = gCopyFolder.find((uint32_t)(uintptr_t)rec);
    /* the persons and models of the B lines (Enzo's choice, 2026-12-26) fight with the battle scene's motions */
    const bool fight = motion != 0 && motion != 1 && motion != 15 && motion != 16;
    const bool own = fight && gCopyFightOwn.count((uint32_t)(uintptr_t)rec);
    if (!own && kMapName[motion] && fit != gCopyFolder.end() && !fit->second.empty() && fe9_setting_bool("map.battle_models_map_motions", 1)) {
        char p[128];
        snprintf(p, sizeof p, "ymu/bm_%s/%s/%s_%s.ga", m->name.c_str(), fit->second.c_str(), kMapName[motion], kMapSuf[suf < 8 ? suf : 0]);
        auto ex = gExists.find(p);
        bool have = ex != gExists.end() ? ex->second : (gExists[p] = fe9_dvd_exists(p) != 0);
        if (have) {
            snprintf(buf, 128, "%s", p);
            if (trace()) fprintf(stderr, "fe9: bm motion %d%s -> %s\n", motion, kSuffix[suf < 8 ? suf : 0], buf);
            return buf;
        }
    }
    static const char* const kWp[] = {"no", "sw", "ax", "ax", "sp", "sp", "ar", "no"};
    const char* wp = kWp[suf < 8 ? suf : 0];
    bool ranged = suf == 3 || suf == 5;
    static const char* const kCodes[17][5] = {
        {"poi"}, {"mov", "sds", "poi"}, {"at1", "lda"}, {"at2", "at1", "lda"}, {"cr1", "at1", "ldc"},
        {"at1", "poi"}, {"at1", "poi"}, {"dog", "poi"}, {"poi"}, {"dam", "poi"}, {"poi"}, {"ded", "dam"},
        {"at1", "poi"}, {"at2", "at1", "poi"}, {"cr2", "cr1", "at1", "ldc"}, {"mov", "sds", "poi"}, {"poi"},
    };
    std::vector<std::string> codes;
    if (ranged && (motion == 2 || motion == 3)) codes.push_back("lda");
    if (ranged && (motion == 4 || motion == 14)) codes.push_back("ldc");
    for (const char* c : kCodes[motion])
        if (c) codes.push_back(c);
    std::string pick;
    for (auto& c : codes) {
        std::string pre = m->name + "_" + c + "_";
        if (auto own = m->motions.lower_bound(pre); own == m->motions.end() || own->compare(0, pre.size(), pre)) {
            /* the files of a sibling model carry the shared skeleton's name (Mia is smf2, her files
               smf1_at1_sw): without this every motion fell to the first file of the folder */
            const std::string mid = "_" + c + "_";
            for (const std::string& n : m->motions)
                if (size_t at = n.find('_'); at != std::string::npos && !n.compare(at, mid.size(), mid)) {
                    pre = n.substr(0, at) + mid;
                    break;
                }
        }
        if (m->motions.count(pre + wp)) { pick = pre + wp; break; }
        if (m->motions.count(pre + "no")) { pick = pre + "no"; break; }
        auto lb = m->motions.lower_bound(pre);
        if (lb != m->motions.end() && !lb->compare(0, pre.size(), pre)) { pick = *lb; break; }
    }
    if (pick.empty()) pick = *m->motions.begin();
    snprintf(buf, 128, "ymu/bm_%s/%s.ga", m->name.c_str(), pick.c_str());
    if (trace()) fprintf(stderr, "fe9: bm motion %d%s -> %s\n", motion, kSuffix[suf < 8 ? suf : 0], buf);
    return buf;
}

/* fn_8004E040: size of the unit model */
/* map unit heap BMAP_MEM (0x180000, made when a map starts; BMAP_FILE gets the rest of the
   arena after it): battle skeletons have many more joints than map ones, so their pose
   buffers filled it on big maps (Ch.15: out of memory in fn_8006140C). Ten times the size with
   the mod; the arena is 32 MB bigger with the mod (fe9_mod_arena_extra), so BMAP_FILE (the
   rest of the arena: battle meshes and textures) still grows. */
/* game memory: 32 MB more arena (os_min.cpp OSGetArenaHi) when the mod is on */
extern "C" uint32_t fe9_mod_arena_extra(void) {
    load();
    return gModels.empty() ? 0 : 0x02000000u;   /* 32 MB: the map heap below is 15 MB with the mod */
}

extern "C" int32_t fe9_bm_map_heap(int32_t size) {
    load();
    /* a new map: nothing loaded for a unit of the old one is left (its heaps are gone) */
    for (auto& u : gUnits) {
        u.second.w = u.second.sh = u.second.ax = u.second.ar = Weapon();
        u.second.riderPack = 0;
    }
    /* x10: the late base (Enzo's save, a full army on the base map) filled 4x = 6 MB and 6x
       with the mod: about 40 units with two battle-model blocks of 0x20000..0x2B000 each (out
       of memory in fn_8006140C, Linux test 2026-12-17) */
    return gModels.empty() ? size : size * 10;
}

extern "C" float fe9_unit_model_scale(void* unit) {
    float fe9_bm_gallery_scale(void* unit);
    if (!gOn) return fe9_bm_gallery_scale(unit);   /* the gallery without the mod: map models */
    auto it = gUnits.find((uint32_t)(uintptr_t)unit);
    if (it == gUnits.end() || !it->second.model) return fe9_bm_gallery_scale(unit);
    float s = fe9_setting_float("map.battle_models_scale", 1.8f);
    s = s < 0.5f ? 0.5f : s > 3.f ? 3.f : s;
    float k = it->second.model->scale * s / 1.8f * fe9_bm_gallery_scale(unit);
    if (!it->second.model->psize.empty()) {
        void* person = fe9_p32(rd32(unit, 0x188));
        const char* pid = person ? str32(person, 0) : nullptr;
        auto z = pid ? it->second.model->psize.find(pid) : it->second.model->psize.end();
        if (z != it->second.model->psize.end()) k *= z->second;
    }
    if (!it->second.model->rider.empty()) {
        /* map.battle_models_mount_scale: mounted units as a whole (horse / pegasus / wyvern
           and rider) */
        float ms = fe9_setting_float("map.battle_models_mount_scale", 1.1f);
        k *= ms < 0.5f ? 0.5f : ms > 3.f ? 3.f : ms;
    }
    return k;
}

/* ---- weapons ---- */
namespace {
void weaponFree(Weapon& w) {
    if (w.actor) fn_800616A0(w.actor);
    if (w.pack) fn_8005C7E8(w.pack);
    w = Weapon();
}

/* item data of the equipped weapon (slot +0), NULL without one */
}  // namespace
const void* fe9_bm_gallery_item(void* unit);
bool fe9_bm_gallery_unarmed(void* unit);
namespace {
const void* equipped(void* unit) {
    /* a gallery page without an item ("-": herons, Nasir): no weapon, not the save unit's */
    if (fe9_bm_gallery_unarmed(unit)) return nullptr;
    /* gallery units: the item put in slot 1, also where the unit's own weapon ranks would not
       let it equip it (the unit slots keep the save's ranks: Titania showed no axe, Enzo) */
    if (const void* g = fe9_bm_gallery_item(unit)) return g;
    void* slot = fn_80037D54(unit);
    if (!slot) return nullptr;
    return fe9_p32(rd32(slot, 0));
}

/* node index by name in the actor's skeleton set (fn_8006135C only sees "marked" nodes) */
int findNode(void* actor, const char* name) {
    void* set = nullptr;
    for (void* a = actor; a && !set; a = fe9_p32(rd32(a, 4))) set = fe9_p32(rd32(a, 0x40));
    if (!set) return -1;
    int n = (int)rd32(set, 8);
    uint8_t* e = (uint8_t*)fe9_p32(rd32(set, 0xC));
    /* the exact name first: Titania's and Jill's models have a mesh node "head" before the
       joint "Head", so the rider's head joint was never scaled (head inside the body, Enzo) */
    for (int i = 0; i < n && e; i++) {
        const char* nm = str32(e + i * 0xF4, 0xF0);
        if (nm && !strcmp(nm, name)) return i;
    }
    for (int i = 0; i < n && e; i++) {
        const char* nm = str32(e + i * 0xF4, 0xF0);
        if (nm && !strcasecmp(nm, name)) return i;
    }
    if (trace()) {
        fprintf(stderr, "fe9: bm nodes (%d):", n);
        for (int i = 0; i < n && i < 40; i++) {
            const char* nm = str32(e + i * 0xF4, 0xF0);
            fprintf(stderr, " %s/%x", nm ? nm : "-", rd32(e + i * 0xF4, 0xC));
        }
        fprintf(stderr, "\n");
    }
    return -1;
}

bool weaponLoad(Weapon& w, void* unit, const void* item, const char* part = nullptr) {   /* part: another model than the item's, in the right hand (the arrow) */
    w.item = item;
    w.unitPack = rd32(unit, 0x164);
    w.edge[0] = w.edge[1] = 0.f;
    if (!item) return false;
    const char* iid = str32(item, 0);
    if (trace()) fprintf(stderr, "fe9: bm weapon item %s type %d\n", iid ? iid : "?", ((const uint8_t*)item)[0x12]);
    if (!iid || strncmp(iid, "IID_", 4)) return false;
    std::string n = iid + 4;
    for (char& ch : n) ch = (char)tolower((unsigned char)ch);
    if (part) n = part;
    std::string base = "xwp/" + n + "/" + n;
    if (!fe9_dvd_exists((base + ".cmp").c_str())) {
        if (trace()) fprintf(stderr, "fe9: bm weapon %s: no %s.cmp\n", iid, base.c_str());
        return false;
    }
    uint8_t type = part ? 0 : ((const uint8_t*)item)[0x12];
    w.type = type < 8 ? type : 0;
    void* ua = (uint8_t*)unit + 0x1C;
    static char* nodeName[2];
    if (!nodeName[0]) nodeName[0] = winStr("_r_hand_"), nodeName[1] = winStr("_l_hand_");
    w.node = fn_8006135C(ua, nodeName[type == 3 ? 1 : 0]);
    if (w.node < 0) w.node = findNode(ua, type == 3 ? "_l_hand_" : "_r_hand_");
    if (w.node < 0 && type == 3) w.node = findNode(ua, "lhand");
    if (w.node < 0) {
        if (trace()) fprintf(stderr, "fe9: bm weapon %s: no hand node\n", iid);
        return false;
    }
    static char* path;
    if (!path) path = (char*)fe9_alloc(96, 8);
    snprintf(path, 96, "%s.cmp", base.c_str());
    void* pk = fn_8005C82C(path, 0);
    w.pack = pk ? fe9_c32(pk) : 0;
    w.actor = fn_80061870();
    snprintf(path, 96, "%s.g", base.c_str());
    fn_8005F4F4(w.actor, (int32_t)fe9_c32(path));
    snprintf(path, 96, "%s.gs", base.c_str());
    fn_8005F554(w.actor, path);
    snprintf(path, 96, "%s.tpl", base.c_str());
    fn_8005F494(w.actor, path);
    fn_8006140C(w.actor);
    uint32_t f = rd32(w.actor, 0) | 0x8000 | (rd32(ua, 0) & 0x61100000);
    wr32(w.actor, 0, f);
    ((uint8_t*)w.actor)[0x87] = ((uint8_t*)ua)[0x87];
    if (trace()) fprintf(stderr, "fe9: bm weapon %s on %s node %d (unit %p)\n", base.c_str(), type == 3 ? "_l_hand_" : "_r_hand_", w.node, unit);
    return true;
}

/* the map model's shield for battle models without one (build_battle_models.py writes
   ymu/bm_<model>/<map folder>/shield.cmp: the map model with everything but the shield
   collapsed, its root placed so the shield sits against the battle model's _l_hand_ as the
   map model holds it; Enzo, gallery review: paladins, halberdiers, Titania) */
extern "C" uint32_t fn_80060638(void*);
extern "C" void fn_800688D4(void*, int32_t, void*, int32_t);
extern "C" int32_t fn_8004B3DC(void*, int32_t);

bool mapPartLoad(UnitState& us, void* unit, Weapon& w, const char* file, const char* hand, const char* tex) {
    w.item = (const void*)1;
    w.unitPack = rd32(unit, 0x164);
    if (!us.model || us.folder.empty()) return false;
    std::string base = "ymu/bm_" + us.model->name + "/" + us.folder + "/" + file;
    std::string pack = base, texPre = tex;
    if (&w == &us.sh) {
        /* a rider's shield in their armour's colour: shield_<PID>.cmp (Enzo, round 4) with
           sh_<pid 4..7>.g / .gs and t_<pid 4..7>_<k>.tpl inside: own texture names (a texture
           is found by name among the loaded packs, Kieran got another rider's) and short ones
           (a path over 40 characters was not found in the pack and hung the game, round 5) */
        void* person = fe9_p32(rd32(unit, 0x188));
        const char* pid = person ? str32(person, 0) : nullptr;
        if (pid && strlen(pid) > 4 && fe9_dvd_exists((base + "_" + pid + ".cmp").c_str())) {
            pack = base + "_" + pid;
            std::string sh(pid + 4, std::min<size_t>(4, strlen(pid + 4)));
            for (char& c : sh) c = (char)tolower((unsigned char)c);
            base = base.substr(0, base.rfind('/')) + "/sh_" + sh;
            texPre = "t_" + sh + "_";
        }
    }
    if (!fe9_dvd_exists((pack + ".cmp").c_str())) return false;
    void* ua = (uint8_t*)unit + 0x1C;
    w.node = findNode(ua, hand);
    if (w.node < 0) return false;
    static char* path;
    if (!path) path = (char*)fe9_alloc(128, 8);
    snprintf(path, 128, "%s.cmp", pack.c_str());
    void* pk = fn_8005C82C(path, 0);
    w.pack = pk ? fe9_c32(pk) : 0;
    w.actor = fn_80061870();
    snprintf(path, 128, "%s.g", base.c_str());
    fn_8005F4F4(w.actor, (int32_t)fe9_c32(path));
    snprintf(path, 128, "%s.gs", base.c_str());
    fn_8005F554(w.actor, path);
    /* the map model's texture, as fn_8004EB14 picks it (the army: unit +0x190 -> +8) */
    void* ar = fe9_p32(rd32(unit, 0x190));
    int army = ar ? ((const uint8_t*)ar)[8] : 0;
    snprintf(path, 128, "%s/%s%d.tpl", base.substr(0, base.rfind('/')).c_str(), texPre.c_str(), us.mapTex[army < 4 ? army : 0]);
    fn_8005F494(w.actor, path);
    fn_8006140C(w.actor);
    uint32_t f = rd32(w.actor, 0) | 0x8000 | (rd32(ua, 0) & 0x61100000);
    wr32(w.actor, 0, f);
    ((uint8_t*)w.actor)[0x87] = ((uint8_t*)ua)[0x87];
    /* the map model's material callback, as fn_8004EB14 sets it on the unit: map models
       take their colours (army) from it; without it the shield came out grey / pale (Enzo,
       round 3) */
    if (fe9_setting_bool("map.battle_models_shield_material", 1)) {
        fn_800688D4((void*)(uintptr_t)fn_80060638(w.actor), 0, (void*)fn_8004B3DC, 0x4000);
        *(void**)((uint8_t*)w.actor + 0x90) = unit;
    }
    if (trace()) fprintf(stderr, "fe9: bm map part %s (unit %p)\n", base.c_str(), unit);
    return true;
}

void mtxMul(const float* a, const float* b, float* o) {   /* 3x4 row-major a*b */
    float r[12];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 4; j++)
            r[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + (j == 3 ? a[i * 4 + 3] : 0.f);
    memcpy(o, r, sizeof r);
}
}  // namespace

extern "C" void fe9_bm_unit_release(void* unit) {
    auto it = gUnits.find((uint32_t)(uintptr_t)unit);
    if (it == gUnits.end()) return;
    weaponFree(it->second.w);
    weaponFree(it->second.sh);
    weaponFree(it->second.ax);
    weaponFree(it->second.ar);
    /* the joint lists too: the next model in this unit slot can lie at the same address. With the
       old one's joints riderScale wrote past the end of a smaller model's matrices, over the
       headers of the next heap blocks (crash in fn_800C53B0 at the end of the map, after a
       checkpoint of another chapter; test 2026-12-25) */
    it->second.riderPack = 0;
}

bool holdAxes(const Model* md, int k, float* x, float* y, float* z);

/* map.battle_models_wyvern_arm / map.battle_models_pegasus_arm (proposals for Enzo, default
   0): the rider's right arm. 0 = the retargeted map arm, the weapon turned in the hand to the
   lance setting; 1 = the battle idle's arm (A lines), the weapon as it is held there; 2 = the
   battle idle's arm turned about the shoulder so the lance points the lance setting's way;
   3 = the map arm turned about the shoulder the same way. With 2 and 3 the fist stays round
   the shaft, the arm aims the lance instead of the lance turning in the hand. */
bool gBattlePose;   /* the unit being drawn plays a battle idle / run (map.battle_models_battle_motions) */
bool gFightPose;    /* it plays a fighting motion of the map */
bool gThrown;       /* ... and the hand axe / javelin has left the hand */
float gFlies;       /* ... it is still seen flying: 0 = in the hand .. 1 = at gFly, */
float gFly[3];      /* the middle of its blade is here (model space) */
void armSettings(const Model* md, int* mode, int* k) {
    const char* n = md->name.c_str();
    bool wyv = !strncmp(n, "drk", 3) || !strncmp(n, "drm", 3);
    bool peg = !strncmp(n, "pek", 3) || !strncmp(n, "fak", 3);
    *mode = 0;
    *k = 0;
    if ((!wyv && !peg) || gBattlePose || gFightPose) return;   /* the motion's own arm and hold */
    *mode = (int)fe9_setting_float(wyv ? "map.battle_models_wyvern_arm" : "map.battle_models_pegasus_arm", 2.f);
    *k = (int)fe9_setting_float(wyv ? "map.battle_models_wyvern_lance" : "map.battle_models_pegasus_lance", 3.f);
    if (*mode < 0 || *mode > 3) *mode = 0;
    if (*mode == 1 && md->arm.empty()) *mode = 0;
}

void inv34(const float* m, float* o) {
    float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], i = m[10];
    float det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
    float r[12] = {(e * i - f * h) / det, (c * h - b * i) / det, (b * f - c * e) / det, 0.f,
                   (f * g - d * i) / det, (a * i - c * g) / det, (c * d - a * f) / det, 0.f,
                   (d * h - e * g) / det, (b * g - a * h) / det, (a * e - b * d) / det, 0.f};
    for (int k = 0; k < 3; k++) r[k * 4 + 3] = -(r[k * 4] * m[3] + r[k * 4 + 1] * m[7] + r[k * 4 + 2] * m[11]);
    memcpy(o, r, sizeof r);
}

void armPose(UnitState& us, const Model* md, uint8_t* ua, float* mats, float* env, int mode, int k) {
    size_t n = us.armIdx.size();
    if ((mode == 1 || mode == 2) && !n) return;
    std::vector<float> old(n * 12);
    for (size_t j = 0; j < n; j++) memcpy(&old[j * 12], mats + us.armIdx[j] * 12, 48);
    if (mode == 1 || mode == 2)
        for (size_t j = 0; j < n; j++)   /* parents come first in the A lines */
            mtxMul(mats + us.armPar[j] * 12, md->arm[j].local, mats + us.armIdx[j] * 12);
    float zt[3], xt[3], yt[3];
    if ((mode == 2 || mode == 3) && us.rArm >= 0 && us.rHand >= 0 && holdAxes(md, k, xt, yt, zt)) {
        /* the lance's direction now: the hand node x the joint orient correction, as the
           weapon is drawn */
        void* set = nullptr;
        for (void* a = ua; a && !set; a = fe9_p32(rd32(a, 4))) set = fe9_p32(rd32(a, 0x40));
        float fix[12], w[12];
        if (!set) return;
        fn_800656C8((uint8_t*)fe9_p32(rd32(set, 0xC)) + us.rHand * 0xF4, fix);
        mtxMul(mats + us.rHand * 12, fix, w);
        float u[3] = {w[2], w[6], w[10]};
        float l = sqrtf(u[0] * u[0] + u[1] * u[1] + u[2] * u[2]);
        if (l > 0.f) {
            for (float& c : u) c /= l;
            /* the shortest turn from u to zt, about the shoulder (Rodrigues) */
            float ax[3] = {u[1] * zt[2] - u[2] * zt[1], u[2] * zt[0] - u[0] * zt[2], u[0] * zt[1] - u[1] * zt[0]};
            float sn = sqrtf(ax[0] * ax[0] + ax[1] * ax[1] + ax[2] * ax[2]);
            float cs = u[0] * zt[0] + u[1] * zt[1] + u[2] * zt[2];
            float q[12] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0};
            if (sn > 1e-4f) {
                for (float& c : ax) c /= sn;
                float t = 1.f - cs;
                float X = ax[0], Y = ax[1], Z = ax[2];
                float R[9] = {cs + X * X * t, X * Y * t - Z * sn, X * Z * t + Y * sn,
                              Y * X * t + Z * sn, cs + Y * Y * t, Y * Z * t - X * sn,
                              Z * X * t - Y * sn, Z * Y * t + X * sn, cs + Z * Z * t};
                const float* P = mats + us.rArm * 12;
                float p[3] = {P[3], P[7], P[11]};
                for (int r = 0; r < 3; r++) {
                    for (int c = 0; c < 3; c++) q[r * 4 + c] = R[r * 3 + c];
                    q[r * 4 + 3] = p[r] - (R[r * 3] * p[0] + R[r * 3 + 1] * p[1] + R[r * 3 + 2] * p[2]);
                }
            }
            /* the A lines' joints below RightArm; the map arm: RightArm and every rider joint
               whose parent chain reaches it */
            std::vector<int> turn;
            if (mode == 2) {
                for (size_t j = 0; j < n; j++)
                    if (us.armUpper[j]) turn.push_back(us.armIdx[j]);
            } else {
                std::set<std::string> under = {"RightArm"};
                for (const auto& a : md->arm)
                    if (under.count(a.parent)) under.insert(a.joint);
                for (const std::string& nm : under) {
                    int i = findNode(ua, nm.c_str());
                    if (i >= 0) turn.push_back(i);
                }
                if (md->arm.empty()) turn.push_back(us.rArm), turn.push_back(us.rHand);
            }
            for (int i : turn) mtxMul(q, mats + i * 12, mats + i * 12);
            if (mode == 3) {
                /* the map arm's joints are not in old[]: their env follows with q directly */
                for (int i : turn) mtxMul(q, env + i * 12, env + i * 12);
                return;
            }
        }
    }
    /* the skin: world x inverse bind = new x old^-1 x (old world x inverse bind) */
    for (size_t j = 0; j < n; j++) {
        float inv[12], d[12];
        inv34(&old[j * 12], inv);
        mtxMul(mats + us.armIdx[j] * 12, inv, d);
        mtxMul(d, env + us.armIdx[j] * 12, env + us.armIdx[j] * 12);
    }
}

/* fn_8004D3A4, right after the unit model was queued for drawing */
/* The actor the parts below belong to: the unit's own on the map (unit +0x1C) or, while a menu
   draws it (fe9_bm_ui_begin), the menu's copy: an actor with the unit's as its parent (+4) and
   its own matrix and pose (status screen fn_80137F14 / fn_80138808, shops, base menus). */
static uint8_t* gUi;
static uint8_t* actorOf(void* unit) { return gUi ? gUi : (uint8_t*)unit + 0x1C; }
/* the motion the unit plays is a battle idle or run (0xB1), or a fight's (0xB2): the builder marks
   those files (byte 9) */
static void readPose(void* unit) {
    uint32_t an = 0;
    for (void* a = actorOf(unit); a && !an; a = fe9_p32(rd32(a, 4))) an = rd32(a, 0x44);
    uint32_t mark = an ? (rd32(fe9_p32(an), 8) >> 16) & 0xFF : 0;   /* the loader turned the word round */
    gBattlePose = mark == 0xB1;
    gFightPose = mark == 0xB2;
    /* the map model's part is scaled to 0 while it flies: the frames are in the 16 bytes before the
       event slots (retarget_map.py with_events), as in the file */
    gThrown = false, gFlies = 0.f;
    const uint32_t extra = gFightPose ? (rd32(fe9_p32(an), 8) >> 8) & 0xFF : 0;   /* 1 + frames of the flight */
    if (extra && rd32(fe9_p32(an), 0)) {
        const uint8_t* r = (const uint8_t*)fe9_p32(rd32(fe9_p32(an), 0)) - 16;
        uint32_t fb = rd32(actorOf(unit), 0x58);
        float f;
        memcpy(&f, &fb, 4);
        for (int k = 0; k < 2; k++) {
            int a = (int16_t)(r[k * 4] << 8 | r[k * 4 + 1]), b = (int16_t)(r[k * 4 + 2] << 8 | r[k * 4 + 3]);
            if (a >= 0 && f > a - 0.5f && f < b + 0.5f) gThrown = true;
        }
        bool next = false;   /* from the last entry to the first */
        for (uint32_t k = 1; k < extra && !gThrown; k++) {
            const uint8_t* e = r - 8 * k;
            auto s16 = [&](int i) { return (int16_t)(e[2 * i] << 8 | e[2 * i + 1]); };
            float d = f - s16(0);   /* between two frames as the game blends them */
            bool last = d >= 0.f && !next;   /* the next frame is the one without it */
            float k1 = 1.f - fabsf(d);
            if (k1 <= 0.f) continue;
            for (int i = 0; i < 3; i++)
                gFly[i] = (gFlies * gFly[i] + k1 * (s16(1 + i) / 256.f)) / (gFlies + k1);
            gFlies += k1;
            next = s16(0) == (int)floorf(f) + 1;
            if (last) gFlies = 1.f;
        }
    }
    if (trace()) {
        static std::map<uint32_t, uint32_t> seen;
        uint32_t& l = seen[(uint32_t)(uintptr_t)unit];
        if (an && l != an) {
            const uint8_t* h = (const uint8_t*)fe9_p32(an);
            fprintf(stderr, "fe9: bm pose unit %08x battle %d fight %d (%02x %02x %02x %02x)\n", (uint32_t)(uintptr_t)unit, gBattlePose, gFightPose, h[8], h[9], h[10], h[11]);
        }
        l = an;
    }
}
/* map.battle_models_return: the way back to the guard after a blow. The game blends every motion
   change on the map (fn_80184C7C makes the process, fn_8018C9CC counts it up), after a blow over
   only 4 frames: enough for the map motions, which end near the guard. The battle scene's attacks
   end up to 2.6 body heights away, so the figure jumped back (Enzo, 2026-12-25). Only the length of
   the blend changes: it is a process of its own (its parent is the root), and the fight waits for it
   only as long as for the game's own (fe9_bm_blend_waits). Every step of the process comes through here, the first one counts */
extern "C" void fe9_bm_blend(void* proc) {
    const uint32_t to = rd32(proc, 0x38);   /* 8 the guard, 7 a dodge */
    if (rd32(proc, 0x40) != 0) return;
    wr32(proc, 0x44, rd32(proc, 0x3C));   /* the game's own length, for fe9_bm_blend_waits */
    if (to != 8 && to != 7) return;
    const uint32_t len = rd32(proc, 0x3C), unit = rd32(proc, 0x30);
    auto it = gUnits.find(unit);
    if (it == gUnits.end() || !it->second.model || rd32(proc, 0x18) > 0xFF) return;   /* a parent that may wait */
    /* a blow with the map's own motion (0xB2, as readPose) stays as it is */
    void* old = fe9_p32(rd32(actorOf(fe9_p32(unit)), 0x74));
    const uint32_t an = old ? rd32(old, 0x44) : 0;
    if (!an || ((rd32(fe9_p32(an), 8) >> 16) & 0xFF) == 0xB2) return;
    /* into a dodge: its first pose is a different stance, over 2 to 4 frames that looked like a jump too */
    const float want = std::min(to == 7 ? 8.f : 40.f, fe9_setting_float("map.battle_models_return", 24.f));
    const uint32_t n = want < 0.f ? 0 : want > 40.f ? 40 : (uint32_t)want;
    if (n > len) wr32(proc, 0x3C, n);
    if (trace()) fprintf(stderr, "fe9: bm return unit %08x over %u frames, was %u\n", unit, std::max(n, len), len);
}
/* fn_80183974 (the fight and the event scripts wait until no unit motion runs): a lengthened blend counts
   only as long as the game's own would last, so a fight keeps the length it has in the game */
extern "C" int fe9_bm_blend_waits(void) {
    for (uint32_t p = 0x802A66D8; p < 0x802A66D8 + 256 * 0x70; p += 0x70) {
        if (rd32(fe9_p32(p), 0) != 0x80295A00) continue;
        const uint32_t n = rd32(fe9_p32(p), 0x40);
        if (n <= rd32(fe9_p32(p), 0x44)) return 1;   /* the poll sees the last step too, as with the game's own */
    }
    return 0;
}


extern "C" void fn_80069F2C(int32_t, void*);

/* a part's actor, posed: queued with the map's units, or drawn at once in a menu (the menu's
   depth mode, not the map's flags) */
static void partDraw(Weapon& w) {
    if (!gUi) { fn_8006CAD4((uint8_t*)w.actor); return; }
    uint32_t f = rd32(w.actor, 0);
    wr32(w.actor, 0, (f & ~0x70000000u) | (rd32(gUi, 0) & 0x70028400u));
    fn_80069F2C(-1, w.actor);
    wr32(w.actor, 0, f);
}

/* map.battle_models_rider_scale: the rider of a mounted unit, relative to the mount, scaled
   about the rider's hips (so it stays in the saddle). The unit's node matrices (model space,
   unit +0x1C +0x60) were just posed by fn_8006CAD4 / fn_80060638, the meshes are drawn from
   them later (fn_80067708 queues the draw): the rider's ones are scaled here. A matrix the
   game did not pose again (paused) is recognised by the hips and left alone. */
void riderScale(UnitState& us, void* unit) {
    const Model* md = us.model;
    us.riderS = 1.f;
    if (md->rider.empty()) return;
    float s = fe9_setting_float("map.battle_models_rider_scale", 1.3f);
    s = s < 0.5f ? 0.5f : s > 3.f ? 3.f : s;
    /* map.battle_models_wyvern_seat: a wyvern's rider moved back along its spine, 0 = the
       battle model's seat (on the neck), 1 = above the wing roots; the height follows the
       spine, so the rider stays on the back (Enzo wants to see Jill further back) */
    bool wyv = !strncmp(md->name.c_str(), "drk", 3) || !strncmp(md->name.c_str(), "drm", 3);
    float seat = wyv ? fe9_setting_float("map.battle_models_wyvern_seat", 0.f) : 0.f;
    seat = seat < 0.f ? 0.f : seat > 2.f ? 2.f : seat;
    /* map.battle_models_wyvern_saddle (default on): the rider sits on the wyvern's saddle
       (the yellow / gold part on the neck) as in the battle scene; the seat setting is then
       not used. The map motions moved the rider's hips below the saddle, into the neck (Enzo) */
    bool saddle = wyv && fe9_setting_bool("map.battle_models_wyvern_saddle", 1);
    if (saddle) seat = 0.f;
    int armMode = 0, lanceK = 0;
    armSettings(md, &armMode, &lanceK);
    if (s == 1.f && seat == 0.f && !saddle && !armMode) return;
    uint8_t* ua = actorOf(unit);
    uint32_t buf = rd32(ua, 0x60);
    if (!buf) return;
    if (us.riderPack != rd32(unit, 0x164) || us.riderModel != md) {
        us.riderPack = rd32(unit, 0x164);
        us.riderModel = md;
        us.rider.clear();
        us.clothOf.clear();
        us.clothRoot.clear();
        std::map<int, int> chainOf;
        for (const auto& ch : md->cloth) {
            int root = findNode(ua, ch[0].c_str());
            if (root < 0) continue;
            int k = (int)us.clothRoot.size();
            us.clothRoot.push_back(root);
            for (const std::string& n : ch) {
                int i = findNode(ua, n.c_str());
                if (i >= 0) chainOf[i] = k;
            }
        }
        for (const std::string& n : md->rider) {
            int i = findNode(ua, n.c_str());
            if (i >= 0) {
                us.rider.push_back(i);
                auto c = chainOf.find(i);
                us.clothOf.push_back(c == chainOf.end() ? -1 : c->second);
            } else if (us.rider.empty()) break;   /* no hips */
        }
        memset(us.riderHips, 0, sizeof us.riderHips);
        memset(us.riderHipsUi, 0, sizeof us.riderHipsUi);
        us.spine.clear();
        static const char* const kSpine[] = {"prefix_Hips", "prefix_Spine", "prefix_Spine1", "prefix_Spine2",
                                             "prefix_Neck", "prefix_Neck1", "prefix_Neck2", "prefix_Head"};
        for (const char* n : kSpine) {
            int i = findNode(ua, n);
            if (i >= 0) us.spine.push_back(i);
        }
        us.wing = findNode(ua, "prefix_l_wing_bone_01");
        us.neck = findNode(ua, "prefix_Neck");
        us.armIdx.clear();
        us.armPar.clear();
        us.armUpper.clear();
        us.rArm = findNode(ua, "RightArm");
        us.rHand = findNode(ua, "_r_hand_");
        std::set<std::string> upper = {"RightArm"};
        for (const auto& a : md->arm) {
            int i = findNode(ua, a.joint.c_str()), p = findNode(ua, a.parent.c_str());
            if (i < 0 || p < 0) { us.armIdx.clear(); break; }
            us.armIdx.push_back(i);
            us.armPar.push_back(p);
            if (upper.count(a.parent)) upper.insert(a.joint);
            us.armUpper.push_back(upper.count(a.joint) > 0);
        }
    }
    if (us.rider.empty()) return;
    float* mats = (float*)fe9_p32(buf);
    float* h = mats + us.rider[0] * 12;
    float* hips = gUi ? us.riderHipsUi : us.riderHips;
    if (!memcmp(h, hips, sizeof us.riderHips)) {
        us.riderS = s;
        return;
    }
    us.riderS = s;
    float p[3] = {h[3], h[7], h[11]};
    float d[3] = {0.f, 0.f, 0.f};
    uint32_t envp = 0, anim = 0;
    for (void* a = ua; a && !envp; a = fe9_p32(rd32(a, 4))) envp = rd32(a, 0x64);
    for (void* a = ua; a && !anim; a = fe9_p32(rd32(a, 4))) anim = rd32(a, 0x48);
    float* env = envp ? (float*)fe9_p32(envp) : nullptr;
    if (saddle && env && us.neck >= 0) {
        /* the saddle's seat in the wyvern's bind pose: the middle of the saddle's top between
           its back and front edges (the saddle: the body mesh's triangles in the gold texture
           island at u 0.74..1, v 0.28..0.52, skinned to prefix_Neck; the same geometry for
           drk1, drk2 and drm1, only the colour differs); it moves with the
           neck's skin matrix (unit +0x64: world x inverse bind). The rider's hips go where
           they are in the battle idle relative to that point: 0.69 above and 0.24 behind,
           times the rider scale (the rider is scaled about the hips) */
        static const float kSeat[3] = {0.f, 16.625f, 3.562f}, kHips[3] = {0.f, 0.687f, -0.24f};
        const float* e = env + us.neck * 12;
        for (int r = 0; r < 3; r++) {
            float t = e[r * 4 + 0] * kSeat[0] + e[r * 4 + 1] * kSeat[1] + e[r * 4 + 2] * kSeat[2] + e[r * 4 + 3];
            d[r] = t + s * kHips[r] - p[r];
        }
    }
    if (seat > 0.f && us.spine.size() >= 2 && us.wing >= 0) {
        float zt = p[2] + seat * (mats[us.wing * 12 + 11] - p[2]);
        auto spineY = [&](float z) {   /* the spine's height at z, piecewise linear */
            float y = mats[us.spine[0] * 12 + 7];
            for (size_t i = 0; i + 1 < us.spine.size(); i++) {
                const float* a = mats + us.spine[i] * 12;
                const float* b = mats + us.spine[i + 1] * 12;
                if (i == 0 && z <= a[11]) return a[7];
                if (z >= a[11] && z <= b[11] && b[11] > a[11]) return a[7] + (z - a[11]) / (b[11] - a[11]) * (b[7] - a[7]);
                y = b[7];
            }
            return y;
        };
        /* the back is thin at the neck (the rider straddles it, hips below the neck joints)
           and thick at the wing roots: the height above the spine goes from the seat's to the
           wing roots' (the top of the shoulders) and stays at that behind them */
        float wz = mats[us.wing * 12 + 11];
        float t0 = p[1] - spineY(p[2]), t1 = mats[us.wing * 12 + 7] - spineY(wz);
        float f = wz != p[2] ? (zt - p[2]) / (wz - p[2]) : 1.f;
        f = f < 0.f ? 0.f : f > 1.f ? 1.f : f;
        d[1] = spineY(zt) + t0 + f * (t1 - t0) - p[1];
        d[2] = zt - p[2];
    }
    /* per model seat corrections in model space (+x the rider's left, +y up, +z forward;
       Enzo, gallery review 2026-12-18: Marcia's falcon knight sat in the pegasus, Astrid's
       bow knight to the right of the saddle). FE9_BM_SEAT="fak2:0,2,0;kni2:1,0,0" overrides
       for tuning */
    {
        static std::map<std::string, std::array<float, 3>> seatFix;
        static bool seatInit;
        if (!seatInit) {
            seatInit = true;
            seatFix["fak2"] = {0.f, 2.5f, 0.f};
            seatFix["kni1"] = {-0.75f, 0.f, 0.f};
            seatFix["kni2"] = {-0.75f, 0.f, 0.f};
            seatFix["asn2"] = {0.f, -3.f, 0.f};   /* round 10: Ashnard's 2nd form sat above the dragon */
            if (const char* e = getenv("FE9_BM_SEAT")) {
                std::string all = e;
                size_t a = 0;
                while (a < all.size()) {
                    size_t b = all.find(';', a);
                    if (b == std::string::npos) b = all.size();
                    std::string it = all.substr(a, b - a);
                    size_t c = it.find(':');
                    float v[3] = {0, 0, 0};
                    if (c != std::string::npos && sscanf(it.c_str() + c + 1, "%f,%f,%f", &v[0], &v[1], &v[2]) == 3)
                        seatFix[it.substr(0, c)] = {v[0], v[1], v[2]};
                    a = b + 1;
                }
            }
        }
        auto it = seatFix.find(md->name);
        if (it != seatFix.end())
            for (int r = 0; r < 3; r++) d[r] += it->second[r];
    }
    /* the envelope (skinned) meshes were already skinned by fn_800609DC from the +0x64
       matrices (world x inverse bind) before this: those get the same change (a scale about
       the hips is a left multiply, so it carries over to world x inverse bind) and the skin
       is done again. Before, only the rigid parts and the weapon grew: the weapon floated
       beside the unscaled hand (Enzo) */
    /* capes and skirts (C lines) keep their size and only move with their root: scaled, they
       reached into the horse */
    std::vector<float> root(us.clothRoot.size() * 3);
    for (size_t k = 0; k < us.clothRoot.size(); k++)
        for (int r = 0; r < 3; r++) root[k * 3 + r] = mats[us.clothRoot[k] * 12 + r * 4 + 3];
    for (size_t j = 0; j < us.rider.size(); j++) {
        float* m = mats + us.rider[j] * 12;
        float* e = env ? env + us.rider[j] * 12 : nullptr;
        int k = us.clothOf[j];
        for (int r = 0; r < 3; r++) {
            if (k >= 0) {
                float q = root[k * 3 + r];
                float dq = p[r] + d[r] + s * (q - p[r]) - q;   /* moved with the scaled root */
                m[r * 4 + 3] += dq;
                if (e) e[r * 4 + 3] += dq;
                continue;
            }
            for (int c = 0; c < 3; c++) m[r * 4 + c] *= s;
            m[r * 4 + 3] = p[r] + d[r] + s * (m[r * 4 + 3] - p[r]);
            if (e) {
                for (int c = 0; c < 3; c++) e[r * 4 + c] *= s;
                e[r * 4 + 3] = p[r] + d[r] + s * (e[r * 4 + 3] - p[r]);
            }
        }
    }
    if (armMode && env) armPose(us, md, ua, mats, env, armMode, lanceK);
    memcpy(hips, h, sizeof us.riderHips);
    if (env && anim && rd32(fe9_p32(anim), 0x48)) fn_8006D378(ua);
}

/* map.battle_models_wyvern_lance / map.battle_models_pegasus_lance (0 = as the map model):
   how a wyvern / pegasus rider holds the weapon, since the map model's hold hides Jill's
   lance behind her body and the wing (Enzo picked 3, the default). The grip stays in the hand, only the
   direction changes; directions in model space (the mount faces +z, the rider's right is -x):
   1 upright at her right side, tip up; 2 couched forward along the neck, tip forward-down;
   3 out to her right at about 45 degrees; 4 as in the battle scene's idle (poi); 5 back
   over her right shoulder, tip up; 6 low, tip forward-down and out */
bool holdAxes(const Model* md, int k, float* x, float* y, float* z) {
    bool wyv = !strncmp(md->name.c_str(), "drk", 3) || !strncmp(md->name.c_str(), "drm", 3);
    if (k <= 0 || k > 6) return false;
    if (k == 4) {
        /* the weapon's axes (x, y, z) at the battle idle, measured with FE9_TRACE_BM ("rot")
           and map.battle_models_map_motions = off; models not measured yet take Jill's
           (wyverns) or Tanith's (pegasi) */
        static const struct { const char* n; float r[9]; } kIdle[] = {
            {"drk2", {0.034f, 0.971f, 0.236f, -0.993f, 0.005f, 0.122f, 0.117f, -0.239f, 0.964f}},
            {"drk1", {-0.042f, 0.418f, -0.908f, -0.906f, 0.368f, 0.212f, 0.423f, 0.831f, 0.363f}},
            {"drm1", {0.934f, -0.306f, 0.186f, 0.222f, 0.087f, -0.972f, 0.281f, 0.948f, 0.149f}},
            {"fak1", {0.813f, 0.524f, -0.256f, -0.569f, 0.618f, -0.544f, -0.126f, 0.587f, 0.799f}},
        };
        const float* r = wyv ? kIdle[0].r : kIdle[3].r;
        for (const auto& e : kIdle)
            if (md->name == e.n) r = e.r;
        for (int i = 0; i < 3; i++) { x[i] = r[i]; y[i] = r[3 + i]; z[i] = r[6 + i]; }
        return true;
    }
    /* 5: back over her right shoulder, tip up and out; 6: low, tip forward-down and out */
    static const float kDir[6][3] = {{-0.15f, 1.f, 0.15f}, {0.f, -0.35f, 1.f}, {-0.7f, 0.7f, 0.25f}, {0.f, 0.f, 0.f},
                                     {-0.55f, 0.65f, -0.5f}, {-0.55f, -0.35f, 0.75f}};
    const float* d = kDir[k - 1];
    float l = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    for (int i = 0; i < 3; i++) z[i] = d[i] / l;
    float up[3] = {0.f, 1.f, 0.f};
    if (fabsf(z[1]) > 0.9f) { up[1] = 0.f; up[2] = 1.f; }
    x[0] = up[1] * z[2] - up[2] * z[1];
    x[1] = up[2] * z[0] - up[0] * z[2];
    x[2] = up[0] * z[1] - up[1] * z[0];
    l = sqrtf(x[0] * x[0] + x[1] * x[1] + x[2] * x[2]);
    for (int i = 0; i < 3; i++) x[i] /= l;
    y[0] = z[1] * x[2] - z[2] * x[1];
    y[1] = z[2] * x[0] - z[0] * x[2];
    y[2] = z[0] * x[1] - z[1] * x[0];
    return true;
}

void holdOverride(const Model* md, float* m) {
    int mode, k;
    armSettings(md, &mode, &k);
    if (mode) return;   /* the arm holds the weapon: it stays as the hand holds it */
    float x[3], y[3], z[3];
    if (!holdAxes(md, k, x, y, z)) return;
    float s = sqrtf(m[0] * m[0] + m[4] * m[4] + m[8] * m[8]);
    for (int r = 0; r < 3; r++) {
        m[r * 4 + 0] = x[r] * s;
        m[r * 4 + 1] = y[r] * s;
        m[r * 4 + 2] = z[r] * s;
    }
}

bool shieldLoad(UnitState& us, void* unit) { return mapPartLoad(us, unit, us.sh, "shield", "_l_hand_", "tex_"); }

/* the map model's axe instead of the xwp axe (warriors, berserkers: their map poleaxe is far
   longer than the battle axe; round 15, Enzo: "Waffenposition wie im Original") */
bool mapAxeLoad(UnitState& us, void* unit) { return mapPartLoad(us, unit, us.ax, "mapaxe", "_r_hand_", "axt_"); }

void mapPartDraw(UnitState& us, void* unit, Weapon& w);
void shieldDraw(UnitState& us, void* unit) {
    static int on = -1;
    if (on < 0) on = fe9_setting_bool("map.battle_models_shields", 1);
    /* the map model's shield belongs to the map's arm: in the battle pose it stood across the
       horse's head (Titania); the battle scene shows these models without one. A unit that
       stands without it fights without it too, though the fight's motions are the map's (it
       popped up for the blow, Enzo) */
    if (!on || gBattlePose || us.battleStand) return;
    if (us.sh.item && us.sh.unitPack != rd32(unit, 0x164)) us.sh = Weapon();
    if (!us.sh.item) shieldLoad(us, unit);
    mapPartDraw(us, unit, us.sh);
}

/* the equipped axe held where the map model holds its axe (mapaxe.x, build: map_grip_frame):
   3x4 in the hand frame of the map part actors, map units; nullptr without one */
const float* gripFrame(UnitState& us) {
    static std::map<std::string, std::vector<float>> cache;
    if (!us.model || us.folder.empty()) return nullptr;
    std::string key = us.model->name + "/" + us.folder;
    auto it = cache.find(key);
    if (it == cache.end()) {
        std::vector<float> v;
        std::ifstream f(gRoot + "/battle-models/files/ymu/bm_" + key + "/mapaxe.x");
        float x;
        while (f >> x) v.push_back(x);
        if (v.size() != 12) v.clear();
        if (trace()) fprintf(stderr, "fe9: bm grip %s/battle-models/files/ymu/bm_%s/mapaxe.x: %d\n", gRoot.c_str(), key.c_str(), (int)v.size());
        it = cache.emplace(key, v).first;
    }
    return it->second.empty() ? nullptr : it->second.data();
}

/* 1 when the map axe was drawn (the xwp weapon is then left out): only with
   map.battle_models_map_axe (round 16, Enzo: the equipped axe's model, at the map axe's place) */
bool mapAxeDraw(UnitState& us, void* unit, const void* item) {
    if (!item || ((const uint8_t*)item)[0x12] != 2) return false;
    static int on = -1;
    if (on < 0) on = fe9_setting_bool("map.battle_models_map_axe", 0);
    if (!on) return false;
    if (us.ax.item && us.ax.unitPack != rd32(unit, 0x164)) us.ax = Weapon();
    if (!us.ax.item) mapAxeLoad(us, unit);
    if (!us.ax.actor) return false;
    mapPartDraw(us, unit, us.ax);
    return true;
}

void mapPartDraw(UnitState& us, void* unit, Weapon& w) {
    if (!w.actor) return;
    uint8_t* ua = actorOf(unit);
    uint32_t buf = rd32(ua, 0x60);
    if (!buf) return;
    const float* node = (const float*)((uint8_t*)fe9_p32(buf) + w.node * 0x30);
    float m[12], fix[12];
    void* set = nullptr;
    for (void* a = ua; a && !set; a = fe9_p32(rd32(a, 4))) set = fe9_p32(rd32(a, 0x40));
    if (!set) return;
    fn_800656C8((uint8_t*)fe9_p32(rd32(set, 0xC)) + w.node * 0xF4, fix);
    mtxMul(node, fix, m);
    /* the shield is in map model units (build: map_shield): the hand's rotation without its
       scale (rider scale too), over the battle model's size in the unit matrix */
    float fe9_bm_gallery_scale(void* unit);
    float k = fe9_unit_model_scale(unit) / fe9_bm_gallery_scale(unit);
    for (int c = 0; c < 3; c++) {
        float l = sqrtf(m[c] * m[c] + m[4 + c] * m[4 + c] + m[8 + c] * m[8 + c]);
        if (l > 1e-6f) for (int r = 0; r < 3; r++) m[r * 4 + c] /= l * k;
    }
    mtxMul((const float*)(ua + 0x10), m, m);
    memcpy((uint8_t*)w.actor + 0x10, m, sizeof m);
    memcpy((uint8_t*)w.actor + 8, ua + 8, 3);
    if (!gUi && (rd32(unit, 0x1A0) & 1))
        for (int k = 0; k < 3; k++) ((uint8_t*)w.actor)[8 + k] = (uint8_t)(((uint8_t*)w.actor)[8 + k] * 0.5f);
    fn_8005F7B0(w.actor, ua[0xB]);
    fn_800609DC((uint8_t*)w.actor);
    partDraw(w);
}

/* battle-model parts not drawn on the map: their joints' skin matrices (+0x64, world x
   inverse bind) collapsed onto the joint, then the envelope is skinned again. Soren's sage
   staff (skinned to the mantoM chain, longer than he is tall) stood out like a lance behind
   him (round 10, Enzo: "Mehr wie das Original"); a zero scale in the motion was not taken.
   FE9_BM_HIDE="model:node,node;..." overrides the list for tuning */
void hideParts(UnitState& us, void* unit) {
    static const struct { const char* model; const char* node; } kHide[] = {{"sase", "mantoM1"}, {"sase", "mantoM2"}, {"sase", "mantoM3"}, {"sase", "mantoM4"}};
    uint8_t* ua = actorOf(unit);
    uint32_t envp = 0, anim = 0;
    for (void* a = ua; a && !envp; a = fe9_p32(rd32(a, 4))) envp = rd32(a, 0x64);
    for (void* a = ua; a && !anim; a = fe9_p32(rd32(a, 4))) anim = rd32(a, 0x48);
    if (!envp) return;
    float* env = (float*)fe9_p32(envp);
    uint32_t buf = rd32(ua, 0x60);
    float* mats = buf ? (float*)fe9_p32(buf) : nullptr;
    bool any = false;
    std::vector<std::pair<std::string, std::string>> list;
    for (const auto& h : kHide) list.push_back({h.model, h.node});
    if (const char* e = getenv("FE9_BM_HIDE")) {   /* "model:node,node;model:node" for tuning */
        list.clear();
        std::string all = e;
        size_t a = 0;
        while (a < all.size()) {
            size_t b = all.find(';', a);
            if (b == std::string::npos) b = all.size();
            std::string it = all.substr(a, b - a);
            size_t c = it.find(':');
            if (c != std::string::npos) {
                size_t q = c + 1;
                while (q <= it.size()) {
                    size_t r = it.find(',', q);
                    if (r == std::string::npos) r = it.size();
                    list.push_back({it.substr(0, c), it.substr(q, r - q)});
                    q = r + 1;
                }
            }
            a = b + 1;
        }
    }
    for (const auto& h : list) {
        if (us.model->name != h.first) continue;
        int i = findNode(ua, h.second.c_str());
        if (i < 0) continue;
        /* all its vertices on the joint (world translation from +0x60) */
        float* e = env + i * 12;
        const float* m = mats ? mats + i * 12 : nullptr;
        for (int r = 0; r < 3; r++) {
            for (int k = 0; k < 3; k++) e[r * 4 + k] = 0.f;
            if (m) e[r * 4 + 3] = m[r * 4 + 3];
        }
        any = true;
    }
    /* hanging parts shrunk about the top of their chain (skin matrices scaled about that
       joint): Geoffrey's caparison (pal1, shared with Oscar and Makalov) hung to the ground
       over the horse's legs (round 10, Enzo: "Rock fixen"); the motion's scale keys are not
       taken by the game. FE9_BM_SHRINK=s overrides the factor for tuning */
    static const struct { const char* model; const char* prefix; float s; } kShrink[] = {
        {"pal1", "Horse_LF_cape_0", 0.6f}, {"pal1", "Horse_RF_cape_0", 0.6f},
        {"pal1", "Horse_LB_cape_0", 0.6f}, {"pal1", "Horse_RB_cape_0", 0.6f}};
    static float shrinkEnv = getenv("FE9_BM_SHRINK") ? (float)atof(getenv("FE9_BM_SHRINK")) : 0.f;
    for (const auto& k : kShrink) {
        if (us.model->name != k.model || !mats) continue;
        float sc = shrinkEnv > 0.f ? shrinkEnv : k.s;
        int top = findNode(ua, (std::string(k.prefix) + "1").c_str());
        if (top < 0) continue;
        float p[3] = {mats[top * 12 + 3], mats[top * 12 + 7], mats[top * 12 + 11]};
        for (int j = 1; j <= 3; j++) {
            int i = findNode(ua, (std::string(k.prefix) + std::to_string(j)).c_str());
            if (i < 0) continue;
            float* e = env + i * 12;
            for (int r = 0; r < 3; r++) {
                for (int c = 0; c < 3; c++) e[r * 4 + c] *= sc;
                e[r * 4 + 3] = p[r] + sc * (e[r * 4 + 3] - p[r]);
            }
            any = true;
        }
    }
    if (any && anim && rd32(fe9_p32(anim), 0x48)) fn_8006D378(ua);
}

/* map.battle_models_arrow: the arrow an archer takes from the quiver, nocks and lets go. The
   motion says when: the battle scene's attacks have event 0x0E at the quiver and 2 for the shot,
   the map's bow motions 0x17 and 0 (there the map models scale their arrow in and out). */
extern "C" void* fn_80065634(void* anim, int32_t frame);
static bool arrowInHand(void* unit) {
    uint32_t an = 0;
    for (void* a = actorOf(unit); a && !an; a = fe9_p32(rd32(a, 4))) an = rd32(a, 0x44);
    if (!an) return false;
    void* anim = fe9_p32(an);
    const int end = std::min(1000, (int)rd32(anim, 0x18)), take = gFightPose ? 0x17 : 0x0E, shot = gFightPose ? 0 : 2;
    float at;
    const uint32_t fb = rd32(actorOf(unit), 0x58);
    memcpy(&at, &fb, 4);
    int from = -1;
    for (int f = 0; f <= end; f++) {
        const uint8_t* e = (const uint8_t*)fn_80065634(anim, f);
        if (!e) continue;
        uint16_t n, id;
        memcpy(&n, e + 2, 2);
        for (int i = 0; i < n && i < 16; i++) {
            memcpy(&id, e + 4 + i * 2, 2);
            if (id == take && from < 0) from = f;
            if (id == shot && from >= 0) {   /* a second blow in the same motion has its own pair */
                if (at >= (float)from && at < (float)f) return true;
                from = -1;
            }
        }
    }
    return false;
}
static void arrowDraw(UnitState& us, void* unit, const void* item, const float* node0) {
    static int on = -1;
    if (on < 0) on = fe9_setting_bool("map.battle_models_arrow", 1);
    if (!on || gUi || gBattlePose || us.w.type != 3 || !arrowInHand(unit)) return;
    Weapon& w = us.ar;
    if (w.item && w.unitPack != rd32(unit, 0x164)) w = Weapon();   /* as the weapon: the old data may be gone */
    if (!w.item) weaponLoad(w, unit, item, "arrow");
    if (!w.actor) return;
    uint8_t* ua = actorOf(unit);
    void* set = nullptr;
    for (void* a = ua; a && !set; a = fe9_p32(rd32(a, 4))) set = fe9_p32(rd32(a, 0x40));
    if (!set) return;
    float m[12], fix[12];
    fn_800656C8((uint8_t*)fe9_p32(rd32(set, 0xC)) + w.node * 0xF4, fix);
    mtxMul(node0 + w.node * 12, fix, m);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) m[r * 4 + c] /= us.riderS;
    /* the arrow lies along the hand's z axis, toward the bow at full draw. The
       map's motions leave it up to 60 degrees off the bow (the hand turns, not the arrow) and draw
       further than the arrow is long: on the string it points at the bow's grip and reaches it */
    if (us.w.node >= 0) {
        const float* bow = node0 + us.w.node * 12;
        float z[3], d[3], lz = 0.f, ld = 0.f, dot = 0.f;
        for (int r = 0; r < 3; r++) z[r] = m[r * 4 + 2], d[r] = bow[r * 4 + 3] - m[r * 4 + 3], lz += z[r] * z[r], ld += d[r] * d[r];
        lz = sqrtf(lz), ld = sqrtf(ld);
        if (lz > 1e-6f && ld > 1e-6f) {
            for (int r = 0; r < 3; r++) z[r] /= lz, d[r] /= ld, dot += z[r] * d[r];
            float k = (dot - 0.1f) / 0.3f;
            if (k > 0.f) {
                k = k > 1.f ? 1.f : k * k * (3.f - 2.f * k);
                float b[3], lb = 0.f;
                for (int r = 0; r < 3; r++) b[r] = z[r] + (d[r] - z[r]) * k, lb += b[r] * b[r];
                lb = sqrtf(lb);
                const float c = (z[0] * b[0] + z[1] * b[1] + z[2] * b[2]) / lb;
                const float v[3] = {(z[1] * b[2] - z[2] * b[1]) / lb, (z[2] * b[0] - z[0] * b[2]) / lb, (z[0] * b[1] - z[1] * b[0]) / lb};
                for (int i = 0; i < 3; i++) {   /* the turn from z to b on every axis (Rodrigues) */
                    const float a[3] = {m[i], m[4 + i], m[8 + i]};
                    const float va = (v[0] * a[0] + v[1] * a[1] + v[2] * a[2]) / (1.f + c);
                    m[i] = a[0] * c + (v[1] * a[2] - v[2] * a[1]) + v[0] * va;
                    m[4 + i] = a[1] * c + (v[2] * a[0] - v[0] * a[2]) + v[1] * va;
                    m[8 + i] = a[2] * c + (v[0] * a[1] - v[1] * a[0]) + v[2] * va;
                }
                /* the hand holds it 2 before its end, the tip is at 4.77: slid forward, at most to the nock */
                const float fwd = std::min(1.7f, std::max(0.f, ld / lz + 0.4f - 4.77f)) * k;
                for (int r = 0; r < 3; r++) m[r * 4 + 3] += m[r * 4 + 2] * fwd;
            }
            if (trace()) {
                static int n;
                if (n++ % 6 == 0) fprintf(stderr, "fe9: bm arrow %s dist %.2f dot %.2f z %.3f\n", us.model->name.c_str(), ld, dot, lz);
            }
        }
    }
    mtxMul((const float*)(ua + 0x10), m, m);
    memcpy((uint8_t*)w.actor + 0x10, m, sizeof m);
    memcpy((uint8_t*)w.actor + 8, ua + 8, 3);
    fn_8005F7B0(w.actor, ua[0xB]);
    fn_800609DC((uint8_t*)w.actor);
    partDraw(w);
}

/* The game's blue trail behind a weapon hangs on two markers of the map model's weapon (sw1 / sw2,
   sp1 / sp2, ax1 / ax2, hand axe ha1 / ha2, javelin ja1 / ja2; fn_80058C6C adds a pair of points
   every frame). The battle models have no weapon and no such markers: no trail (Enzo). The xwp
   weapon has its own ones, as the battle scene uses them; some lie at the grip or behind it
   (poison sword, steel blade), those get the usual places on the blade. */
static void trailPoints(UnitState& us, const float* m) {
    Weapon& w = us.w;
    if (w.type > 2) return;
    if (w.edge[1] == 0.f) {
        static char* names[3][2];
        static const char* const kName[3][2] = {{"sw1", "sw2"}, {"sp1", "sp2"}, {"ax1", "ax2"}};
        static const float kEdge[3][2] = {{6.f, 1.2f}, {9.6f, 6.5f}, {5.f, 1.8f}};
        float z[2] = {0.f, 0.f}, zz = m[2] * m[2] + m[6] * m[6] + m[10] * m[10];
        for (int k = 0; k < 2; k++) {
            char*& nm = names[w.type][k];
            if (!nm) nm = winStr(kName[w.type][k]);
            int32_t n = fn_8006135C(w.actor, nm);
            float p[3];
            if (n < 0 || zz < 1e-9f) continue;
            fn_80060F70(w.actor, n, p);
            z[k] = ((p[0] - m[3]) * m[2] + (p[1] - m[7]) * m[6] + (p[2] - m[11]) * m[10]) / zz;
        }
        bool ok = std::min(z[0], z[1]) > 0.3f && fabsf(z[0] - z[1]) > 1.f;
        w.edge[0] = ok ? std::max(z[0], z[1]) : kEdge[w.type][0];
        w.edge[1] = ok ? std::min(z[0], z[1]) : kEdge[w.type][1];
        if (trace()) fprintf(stderr, "fe9: bm trail type %d markers %.2f %.2f -> %.2f %.2f\n", w.type, z[0], z[1], w.edge[0], w.edge[1]);
    }
    for (int k = 0; k < 2; k++)
        for (int r = 0; r < 3; r++) us.trail[k * 3 + r] = m[r * 4 + 2] * w.edge[k] + m[r * 4 + 3];
    us.trailOk = true;
}

/* fn_80058A0C / fn_80058C6C: the two points for an actor without the markers; 0 = none */
extern "C" int32_t fe9_bm_trail(void* actor, float* out) {
    if (!gOn || !actor) return 0;
    auto it = gUnits.find((uint32_t)(uintptr_t)actor - 0x1C);
    if (it == gUnits.end() || !it->second.model || !it->second.trailOk) return 0;
    memcpy(out, it->second.trail, sizeof it->second.trail);
    return 1;
}

extern "C" void fe9_bm_weapon_draw(void* unit) {
    if (!gOn) return;
    auto it = gUnits.find((uint32_t)(uintptr_t)unit);
    if (it == gUnits.end() || !it->second.model) return;
    readPose(unit);
    if (!gUi) {   /* a menu: done by fe9_bm_ui_begin, before the model was drawn */
        riderScale(it->second, unit);
        hideParts(it->second, unit);
    }
    shieldDraw(it->second, unit);
    static int on = -1;
    if (on < 0) on = fe9_setting_bool("map.battle_models_weapons", 1);
    if (!on || gThrown) return;   /* thrown: the trail keeps its last points */
    UnitState& us = it->second;
    if (!gUi) us.trailOk = false;
    const void* item = equipped(unit);
    if (mapAxeDraw(us, unit, item)) return;
    if (us.w.actor && us.w.unitPack != rd32(unit, 0x164)) {
        /* the unit model was reloaded: its old actor data may be gone, drop without freeing */
        us.w = Weapon();
    }
    if (item != us.w.item || (!us.w.actor && us.w.unitPack != rd32(unit, 0x164))) {
        weaponFree(us.w);
        weaponLoad(us.w, unit, item);
    }
    Weapon& w = us.w;
    if (!w.actor) return;
    uint8_t* ua = actorOf(unit);
    uint32_t buf = rd32(ua, 0x60);
    if (!buf) return;
    const float* node = (const float*)((uint8_t*)fe9_p32(buf) + w.node * 0x30);
    /* as the class change scene (fn_801EEDB4): actor x node matrix x joint orient correction */
    float m[12], fix[12];
    void* set = nullptr;
    for (void* a = ua; a && !set; a = fe9_p32(rd32(a, 4))) set = fe9_p32(rd32(a, 0x40));
    if (!set) return;
    fn_800656C8((uint8_t*)fe9_p32(rd32(set, 0xC)) + w.node * 0xF4, fix);
    mtxMul(node, fix, m);
    /* map.battle_models_weapon_scale: battle weapons are much smaller than the map models'
       weapons; scaled about the grip (the weapon model's origin) */
    float ws = fe9_setting_float("map.battle_models_weapon_scale", 1.f);
    ws = ws < 0.5f ? 0.5f : ws > 3.f ? 3.f : ws;
    /* a rider's hand carries map.battle_models_rider_scale: the weapon keeps the size of an
       infantry unit's (Enzo) */
    ws /= us.riderS;
    ws *= us.model->wsize * us.model->wsizeT[w.type];
    if (ws != 1.f)
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++) m[r * 4 + c] *= ws;
    holdOverride(us.model, m);
    if (const float* D = w.type == 2 && !gBattlePose ? gripFrame(us) : nullptr) {
        /* the hand frame of the map part actors (mapPartDraw): rotation without scale, over
           the battle model's size; then the grip frame; the weapon keeps its own scale */
        float h[12], g[12];
        mtxMul(node, fix, h);
        float fe9_bm_gallery_scale(void* unit);
        float k = fe9_unit_model_scale(unit) / fe9_bm_gallery_scale(unit);
        for (int c = 0; c < 3; c++) {
            float l = sqrtf(h[c] * h[c] + h[4 + c] * h[4 + c] + h[8 + c] * h[8 + c]);
            if (l > 1e-6f) for (int r = 0; r < 3; r++) h[r * 4 + c] /= l * k;
        }
        mtxMul(h, D, g);
        for (int c = 0; c < 3; c++) {
            float lm = sqrtf(m[c] * m[c] + m[4 + c] * m[4 + c] + m[8 + c] * m[8 + c]);
            float lg = sqrtf(g[c] * g[c] + g[4 + c] * g[4 + c] + g[8 + c] * g[8 + c]);
            for (int r = 0; r < 3; r++) m[r * 4 + c] = lg > 1e-6f ? g[r * 4 + c] / lg * lm : m[r * 4 + c];
        }
        /* held near the end of the handle as the map axe (xwp handles reach 1.8 below their
           origin): the blade higher up, where the map axe's is */
        static float sh = -1.f;
        if (sh < 0.f) { const char* e = getenv("FE9_BM_GRIP_SHIFT"); sh = e ? (float)atof(e) : 1.3f; }
        for (int r = 0; r < 3; r++) m[r * 4 + 3] = g[r * 4 + 3] + m[r * 4 + 2] * sh;
    }
    if (trace() && strchr("dpf", us.model->name[0])) {
        static std::map<std::string, int> cnt;
        if (cnt[us.model->name]++ % 300 == 0) {
            float l[3];
            for (int c = 0; c < 3; c++) l[c] = sqrtf(m[c] * m[c] + m[4 + c] * m[4 + c] + m[8 + c] * m[8 + c]);
            fprintf(stderr, "fe9: bm weapon rot %s {%.3ff, %.3ff, %.3ff, %.3ff, %.3ff, %.3ff, %.3ff, %.3ff, %.3ff}\n", us.model->name.c_str(),
                    m[0] / l[0], m[4] / l[0], m[8] / l[0], m[1] / l[1], m[5] / l[1], m[9] / l[1], m[2] / l[2], m[6] / l[2], m[10] / l[2]);
        }
    }
    if (gFlies > 0.f && w.edge[1] != 0.f)   /* thrown: the last frames in which it is seen */
        for (int r = 0; r < 3; r++) {
            float mid = m[r * 4 + 2] * (w.edge[0] + w.edge[1]) * 0.5f;
            m[r * 4 + 3] += (gFly[r] - mid - m[r * 4 + 3]) * std::min(gFlies, 1.f);
        }
    mtxMul((const float*)(ua + 0x10), m, m);
    memcpy((uint8_t*)w.actor + 0x10, m, sizeof m);
    if (!gUi) trailPoints(us, m);
    memcpy((uint8_t*)w.actor + 8, ua + 8, 3);   /* colour */
    if (!gUi && (rd32(unit, 0x1A0) & 1)) {
        /* a greyed-out unit (moved): its material callback (fn_8004B3DC) draws it from the
           texture's green channel; that callback needs the unit's army texture atlas, which
           the weapon has not, so the weapon is dimmed with the actor colour instead */
        for (int k = 0; k < 3; k++) ((uint8_t*)w.actor)[8 + k] = (uint8_t)(((uint8_t*)w.actor)[8 + k] * 0.5f);
    }
    fn_8005F7B0(w.actor, ua[0xB]);
    fn_800609DC((uint8_t*)w.actor);
    partDraw(w);
    arrowDraw(us, unit, item, (const float*)fe9_p32(buf));
    if (trace()) {
        static int n;
        if (n++ % 600 == 0)
        {
            auto nrm = [](const float* a, int c) { return sqrtf(a[c] * a[c] + a[4 + c] * a[4 + c] + a[8 + c] * a[8 + c]); };
            const float* u = (const float*)(ua + 0x10);
            fprintf(stderr, "fe9: bm weapon unit %p node %d at (%.2f %.2f %.2f) scale %.3f %.3f %.3f; unit (%.2f %.2f %.2f) scale %.3f; node t (%.2f %.2f %.2f) scale %.3f %.3f %.3f; fix scale %.3f\n",
                    unit, w.node, m[3], m[7], m[11], nrm(m, 0), nrm(m, 1), nrm(m, 2), u[3], u[7], u[11], nrm(u, 0),
                    node[3], node[7], node[11], nrm(node, 0), nrm(node, 1), nrm(node, 2), nrm(fix, 0));
        }
    }
}

/* fn_80069F04, the menus' callback that draws an actor: a copy of a unit's model gets the size
   the unit has on the map and its weapon. The menus scale the map models by a constant, so
   Ike stood small and unarmed on the status screen (Enzo, 2026-12-21). The menu sets the
   actor's matrix anew every frame; it is put back after the draw all the same. */
static float gUiMtx[12];
extern "C" void fe9_bm_ui_begin(void* actor) {
    gUi = nullptr;
    if (!gOn || !actor) return;
    uint32_t parent = rd32(actor, 4);
    if (!parent) return;
    auto it = gUnits.find(parent - 0x1C);
    if (it == gUnits.end() || !it->second.model) return;
    void* unit = fe9_p32(parent - 0x1C);
    float* m = (float*)((uint8_t*)actor + 0x10);
    memcpy(gUiMtx, m, sizeof gUiMtx);
    float k = fe9_unit_model_scale(unit);
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) m[r * 4 + c] *= k;
    gUi = (uint8_t*)actor;
    readPose(unit);
    riderScale(it->second, unit);
    hideParts(it->second, unit);
}
extern "C" void fe9_bm_ui_end(void* actor) {
    if (!gUi || gUi != (uint8_t*)actor) return;
    void* unit = fe9_p32(rd32(actor, 4) - 0x1C);
    fe9_bm_weapon_draw(unit);
    memcpy((uint8_t*)actor + 0x10, gUiMtx, sizeof gUiMtx);
    gUi = nullptr;
}

/* ---- model gallery (test aid; docs/port/MODS.md "Model gallery") ----
   FE9_BM_GALLERY=<file> lists pages of unit versions:
     P <name>                          a new page
     E <PID> <JID> <IID|-> [army]      a version: person, class (a transformed laguz: the
                                       transformed class), equipped item; army 0 player (default),
                                       1 enemy, 2 neutral, 3 ally: its textures and ring
   FE9_PAD_CTL commands (on a map, player phase):
     bmpage N     the first player units on the map become page N's versions (person, class,
                  item in slot 1 equipped; the unit model is reloaded) and stand in a row at
                  the map cursor, 'bmspace' tiles apart; every other unit is moved out of sight. The units' real records are changed: never save after it.
     bmyaw DEG    all page units face DEG (0 = as yaw 0 of the unit matrix, 90, 180, ...)
     bmwalk 0|1   stand (wait motion) or walk (move motion, in place); reloads the models
     bmspace F    distance between the versions (tiles, default 1.6)
     bmshift DX DY  move the row (tiles from the map cursor)
     bmscale F    the page's models F times their size (to look closer) */
namespace {
struct GalEntry { std::string pid, jid, iid; int army = 0; };
std::vector<std::vector<GalEntry>> gGal;
bool gGalLoaded;
int gGalPage = -1;
float gGalYaw;
bool gGalWalk;
float gGalPace;        /* bmslide: tiles a frame along the page's facing ... */
int gGalPath, gGalStep;   /* ... for this many frames, then from the start again */
float gGalSpace = 1.6f, gGalShift[2], gGalScale = 1.f;
std::unordered_map<uint32_t, int> gGalUnit;   /* unit -> index in the page (-1: hidden) */
std::unordered_map<uint32_t, void*> gGalItem; /* unit -> the page's item (nullptr: none) */
std::vector<uint8_t*> gGalPtrs;               /* the page's units */

float gGalFrom[2];     /* bmslide's start */
float gGalPos[3];      /* where the page's unit was drawn last */
extern "C" void fn_8004E9D8(void* unit, int32_t arg);
extern "C" void* fn_800951D0(void* unit, int32_t arg);
extern "C" void fn_80050C90(void* unit);
extern "C" void fn_80050C50(void* unit, float x, float y);   /* map position (tile + 0.5) and height */

void galLoad() {
    if (gGalLoaded) return;
    gGalLoaded = true;
    const char* p = getenv("FE9_BM_GALLERY");
    if (!p) return;
    std::ifstream f(p);
    std::string line;
    while (std::getline(f, line)) {
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;
        if (tag == "P") gGal.emplace_back();
        else if (tag == "E" && !gGal.empty()) {
            GalEntry e;
            ss >> e.pid >> e.jid >> e.iid;
            if (!(ss >> e.army) || e.army < 0 || e.army > 3) e.army = 0;
            gGal.back().push_back(e);
        }
    }
    fprintf(stderr, "fe9: bm gallery: %zu pages from %s\n", gGal.size(), p);
}

/* the army records (0xC each, the side at +8) that unit +0x190 points at */
uint32_t galArmy(int army) { return 0x802CA264u + (uint32_t)army * 0xC; }

uint8_t* galUnit(int i) { return (uint8_t*)fe9_win + 0x802B14E4u + (uint32_t)i * 0x280; }

void* lookup(const std::string& id) {
    static std::unordered_map<std::string, char*> names;
    char*& w = names[id];
    if (!w) w = winStr(id);
    return fn_8000D354((int8_t*)w);
}

/* the page's units in a row around the map cursor (+ bmshift), the others in the map's corner */
void galPlace() {
    float cx = (float)(int)*(float*)((uint8_t*)fe9_win + 0x80330708u + 0x524);
    float cy = (float)(int)*(float*)((uint8_t*)fe9_win + 0x80330708u + 0x528);
    int n = (int)gGalPtrs.size();
    for (int k = 0; k < n; k++)
        fn_80050C50(gGalPtrs[k], cx + 0.5f + gGalShift[0] + (k - (n - 1) * 0.5f) * gGalSpace, cy + 0.5f + gGalShift[1]);
    for (int i = 0; i < 159; i++) {
        auto it = gGalUnit.find((uint32_t)(uintptr_t)galUnit(i));
        if (it != gGalUnit.end() && it->second < 0) fn_80050C50(galUnit(i), 0.5f, 0.5f);
    }
}

void galReload() {
    for (uint8_t* u : gGalPtrs) {   /* as fn_8003C6BC after a class change */
        fn_800951D0(u, -1);
        /* the page's item equipped even without the weapon rank (the save unit's ranks): the
           equip pass left none, the map took the unarmed motions (wait_n: Nephenee's lance
           stayed slanted, round 5) */
        auto g = gGalItem.find((uint32_t)(uintptr_t)u);
        if (g != gGalItem.end() && g->second) {
            for (int s = 0; s < 4; s++) u[0x1CC + s * 8 + 5] &= 0x7F;
            wr32(u, 0x1CC, fe9_c32(g->second));
            u[0x1CC + 5] |= 0x80;
        }
        fn_8004E9D8(u, 0);
        fn_80050C90(u);
    }
    galPlace();
}

void galPage(int n) {
    galLoad();
    if (n < 0 || n >= (int)gGal.size()) { fprintf(stderr, "fe9: bm gallery: no page %d\n", n); return; }
    const auto& pg = gGal[n];
    for (uint8_t* u : gGalPtrs) wr32(u, 0x190, galArmy(0));   /* player units again */
    gGalUnit.clear();
    gGalItem.clear();
    gGalPtrs.clear();
    gGalPage = n;
    int k = 0;
    for (int i = 0; i < 159; i++) {
        uint8_t* u = galUnit(i);
        uint32_t person = rd32(u, 0x188), fac = rd32(u, 0x190);
        if (!person || fac < 0x80000000u || fac >= 0x81800000u) continue;
        if (!(u[3] & 2)) continue;   /* no model: not on the map */
        uint32_t key = (uint32_t)(uintptr_t)u;
        uint32_t al = rd32(fe9_p32(fac), 8);
        if (al != 0 || k >= (int)pg.size()) { gGalUnit[key] = -1; continue; }
        const GalEntry& e = pg[k];
        void* ps = lookup(e.pid);
        void* jb = lookup(e.jid);
        void* it = e.iid == "-" ? nullptr : lookup(e.iid);
        if (!ps || !jb) { fprintf(stderr, "fe9: bm gallery: %s %s not found\n", e.pid.c_str(), e.jid.c_str()); gGalUnit[key] = -1; continue; }
        /* as fn_8003C6BC (the game's own person / class change): the class's status bits
           (+0x1C..0x28: laguz 8, transformed 9, ...) move with it (fn_8003BE50) */
        void* old = fe9_p32(rd32(u, 0x18C));
        for (int w = 0; w < 4; w++) {
            uint32_t st = rd32(u, 0x1BC + w * 4);
            if (old) st &= ~rd32(old, 0x1C + w * 4);
            st |= rd32(jb, 0x1C + w * 4);
            wr32(u, 0x1BC + w * 4, st);
        }
        wr32(u, 0x188, fe9_c32(ps));
        wr32(u, 0x18C, fe9_c32(jb));
        wr32(u, 0x190, galArmy(e.army));
        u[3] &= (uint8_t)~4;
        wr32(u, 0x1A0, rd32(u, 0x1A0) & ~1u);   /* not greyed out (moved) */
        for (int s = 0; s < 4; s++) u[0x1CC + s * 8 + 5] &= 0x7F;
        /* only the page's item: the save unit's next weapon was equipped on the unarmed pages */
        for (int s = 0; s < 4; s++) wr32(u, 0x1CC + s * 8, 0);
        if (it) {
            wr32(u, 0x1CC, fe9_c32(it));
            u[0x1CC + 5] |= 0x80;
        }
        gGalUnit[key] = k;
        gGalItem[key] = it;
        gGalPtrs.push_back(u);
        fprintf(stderr, "fe9: bm gallery: page %d #%d %s %s %s army %d on unit %d (record %08x)\n", n, k, e.pid.c_str(), e.jid.c_str(), e.iid.c_str(), e.army, i + 1, fac);
        k++;
    }
    if (k < (int)pg.size()) fprintf(stderr, "fe9: bm gallery: only %d of %zu versions placed (too few player units)\n", k, pg.size());
    galReload();
}
}  // namespace
const void* fe9_bm_gallery_item(void* unit) {
    auto it = gGalUnit.find((uint32_t)(uintptr_t)unit);
    if (it == gGalUnit.end() || it->second < 0) return nullptr;
    /* the page's item as set, not slot 1: the reload's equip pass moved a weapon the save
       unit has no rank for out of it (Ashnard kept the iron sword, not Gurgurant, round 5) */
    auto g = gGalItem.find((uint32_t)(uintptr_t)unit);
    return g != gGalItem.end() && g->second ? g->second : fe9_p32(rd32(unit, 0x1CC));
}

bool fe9_bm_gallery_unarmed(void* unit) {
    auto it = gGalUnit.find((uint32_t)(uintptr_t)unit);
    if (it == gGalUnit.end() || it->second < 0) return false;
    auto g = gGalItem.find((uint32_t)(uintptr_t)unit);
    return g != gGalItem.end() && !g->second;
}

/* fn_8004E040: the gallery's place and facing of a unit (1 = changed) */
extern "C" int fe9_bm_gallery_xform(void* unit, float* pos, float* yaw) {
    if (static const bool log = getenv("FE9_BM_POS") != nullptr; log) {
        /* walking pace: every unit that moved since its last draw */
        static std::unordered_map<uint32_t, std::array<float, 3>> last;
        auto& l = last[(uint32_t)(uintptr_t)unit];
        if (l[0] != pos[0] || l[1] != pos[1]) {
            void* an = fe9_p32(rd32(unit, 0x1C + 0x44));
            fprintf(stderr, "fe9: bm pos %08x %.4f %.4f d %.4f z %.3f scale %d anim %d..%d at %.2f\n", (uint32_t)(uintptr_t)unit, pos[0], pos[1],
                    hypotf(pos[0] - l[0], pos[1] - l[1]), pos[2], *(int16_t*)((uint8_t*)unit + 0x15E),
                    an ? (int)rd32(an, 0x14) : -1, an ? (int)rd32(an, 0x18) : -1, *(float*)((uint8_t*)unit + 0x1C + 0x58));
        }
        l = {pos[0], pos[1], 0.f};
    }
    if (gGalPage < 0) return 0;
    auto it = gGalUnit.find((uint32_t)(uintptr_t)unit);
    if (it == gGalUnit.end()) return 0;
    if (it->second < 0) { pos[0] += 1000.f; pos[1] += 1000.f; return 1; }
    *yaw = gGalYaw * 0.017453292f;
    if (gGalPace != 0.f && gGalPath > 0) {
        float c = cosf(*yaw), s = sinf(*yaw), t = gGalPace * (float)(gGalStep % gGalPath);
        gGalStep++;
        /* yaw 0 faces the camera (+y), 90 the right; the unit's own place, so that its ring
           and shadow come along */
        fn_80050C50(unit, gGalFrom[0] + s * t, gGalFrom[1] + c * t);
        memcpy(pos, (uint8_t*)unit + 4, 12);
    }
    memcpy(gGalPos, pos, sizeof gGalPos);
    return 1;
}

float fe9_bm_gallery_scale(void* unit) {
    if (gGalPage < 0) return 1.f;
    auto it = gGalUnit.find((uint32_t)(uintptr_t)unit);
    return it != gGalUnit.end() && it->second >= 0 ? gGalScale : 1.f;
}

/* gallery: walk in place (wait -> move), for battle and map models alike (fn_8004AFD4) */
extern "C" int32_t fe9_bm_gallery_motion(int32_t motion) { return (motion == 0 && gGalPage >= 0 && gGalWalk) ? 1 : motion; }

/* bmshot W H FOOT PATH: W x H pixels of the frame round the page's unit, its feet FOOT of the
   way down; a walking unit stays in the middle and the ground runs past */
static void galShot(const std::string& key, const uint8_t* px, uint32_t w, uint32_t h) {
    float u, v, foot;
    int cw, ch, n = 0;
    if (sscanf(key.c_str(), "%f %f %d %d %f %n", &u, &v, &cw, &ch, &foot, &n) < 5) return;
    int x0 = (int)lroundf(u * w) - cw / 2, y0 = (int)lroundf(v * h - foot * ch);
    std::vector<uint8_t> out((size_t)cw * ch * 4, 0);
    for (int y = 0; y < ch; y++)
        for (int x = 0; x < cw; x++) {
            int sx = x0 + x, sy = y0 + y;
            uint8_t* o = &out[((size_t)y * cw + x) * 4];
            if (sx >= 0 && sy >= 0 && sx < (int)w && sy < (int)h) memcpy(o, px + ((size_t)sy * w + sx) * 4, 4);
            o[3] = 0xFF;
        }
    if (!fe9png::write(key.c_str() + n, out.data(), cw, ch, 4)) fprintf(stderr, "fe9: bm gallery: cannot write %s\n", key.c_str() + n);
}

/* FE9_PAD_CTL: bmpage / bmyaw / bmwalk / bmspace / bmshift / bmslide / bmhud / bmshot */
extern "C" int fe9_gfx_hide_2d;
extern "C" int fe9_mouse_point_uv(float x, float y, float h, float* u, float* v);
extern "C" int fe9_bm_gallery_cmd(const char* line) {
    if (!strncmp(line, "bmshot ", 7)) {
        float u, v;
        if (gGalPage < 0 || !fe9_mouse_point_uv(gGalPos[0], gGalPos[1], gGalPos[2], &u, &v)) return 0;
        char at[64];
        snprintf(at, sizeof at, "%.5f %.5f ", u, v);
        fe9_gfx_request_picture(at + std::string(line + 7), galShot);
        return 1;
    }
    char cmd[32] = {0};
    float a = 0, b = 0;
    int got = sscanf(line, "%31s %f %f", cmd, &a, &b);
    if (got < 2) return 0;
    if (!strcmp(cmd, "bmpage")) galPage((int)a);
    else if (!strcmp(cmd, "bmyaw")) gGalYaw = a;
    else if (!strcmp(cmd, "bmwalk")) { gGalWalk = a != 0; galReload(); }
    else if (!strcmp(cmd, "bmspace")) gGalSpace = a;
    else if (!strcmp(cmd, "bmshift")) { gGalShift[0] = a; gGalShift[1] = b; if (gGalPage >= 0) galPlace(); }
    else if (!strcmp(cmd, "bmscale")) gGalScale = a;
    else if (!strcmp(cmd, "bmslide")) {
        if (a != 0.f && !gGalPtrs.empty()) memcpy(gGalFrom, gGalPtrs[0] + 4, sizeof gGalFrom);
        else if (gGalPace != 0.f) gGalPace = 0.f, galPlace();
        gGalPace = a, gGalPath = (int)b, gGalStep = 0;
    }
    else if (!strcmp(cmd, "bmhud")) fe9_gfx_hide_2d = a == 0.f;
    else return 0;
    return 1;
}
