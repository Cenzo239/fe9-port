/* fe9/checkpoints.h: checkpoints of the running chapter (port/dol-extra/checkpoints.cpp, the
   windows in checkpointmenu.cpp, docs/port/MODS.md "Checkpoints"). Game thread only. */
#ifndef FE9_CHECKPOINTS_H
#define FE9_CHECKPOINTS_H

#include <cstdint>
#include <string>
#include <vector>

struct Checkpoint {
    std::string path;
    std::string title;   /* "Ch.12: A Strange Land" */
    std::string action;  /* the newest action: "Ike defeated Soldier", "start" (of the turn), "" = not known */
    int chapter = 0, turn = 0;
    int64_t time = 0;    /* seconds since 1970 */
};
std::string fe9_checkpoint_dir();
const std::vector<Checkpoint>& fe9_checkpoints(bool rescan = false);   /* newest first */
std::string fe9_checkpoint_label(const Checkpoint& c);                 /* "Ch.12, Turn 5: Ike defeated Soldier" */
std::string fe9_checkpoint_when(const Checkpoint& c);                  /* "12/24/26 15:32" */
int fe9_checkpoint_save(int replace);      /* index of the new one, -1 = failed; replace: this one goes */
bool fe9_checkpoint_load(int i);           /* the map is left and comes back as it was then */
bool fe9_checkpoint_delete(int i);
/* the small picture of the map (PNG), added to the file a moment after saving; none: false */
bool fe9_checkpoint_picture(const std::string& path, std::vector<uint8_t>& png);
bool fe9_checkpoint_set_picture(const std::string& path, const std::vector<uint8_t>& png);
/* checkpointmenu.cpp (Aurora build): a new checkpoint was written, take the picture */
__attribute__((weak)) void fe9_checkpoint_take_picture(const std::string& path);
std::string fe9_checkpoint_import(const std::string& path, bool* known);   /* "" = ok; known: it was there already */

/* whole files; written through a temporary name */
bool fe9_file_read(const std::string& path, std::vector<uint8_t>& out, size_t limit);
bool fe9_file_write(const std::string& path, const std::vector<uint8_t>& d);

#endif
