/* fe9/hdpack.h: does a folder hold HD textures for this game? (hdpack.cpp, docs/port/MODS.md) */
#ifndef FE9_HDPACK_H
#define FE9_HDPACK_H

#include <string>

struct HdPack {
    int files = 0;   /* different textures in the folder and below (tex1_*.png / .dds) */
    int game = 0;    /* of these, the ones Path of Radiance has */
    /* a pack for this game. Games share a few textures, so a pack for another one can have some
       that match: at least a tenth must */
    bool ok() const { return game > 0 && game >= files / 10; }
};
HdPack fe9_hdpack_scan(const std::string& dir);      /* reads the folder tree: not on the game thread */
std::string fe9_hdpack_text(const HdPack& p);        /* for the player: how many, or what is wrong */

/* the folder in use (mods.hd_folder), looked at once in the background; false = not known yet */
bool fe9_hdpack_status(const std::string& dir, HdPack& out);
void fe9_hdpack_known(const std::string& dir, const HdPack& p);   /* the folder chooser has just looked */

/* modbuild.cpp: why the folder chosen last was not taken, "" = it was */
std::string fe9_modbuild_hd_error(void);
#endif
