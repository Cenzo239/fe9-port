/* fe9/update.h: updates of the game itself (update.cpp, docs/port/UPDATE.md) */
#ifndef FE9_UPDATE_H
#define FE9_UPDATE_H

#ifdef __cplusplus
extern "C" {
#endif
const char* fe9_version(void);        /* port/version.txt (host_main.cpp) */
/* before anything else in main(): a new version that did not get through its first start is
   replaced by the old one (does not return then). Weak default: os_dol.cpp */
void fe9_update_boot(void);
/* the program ends or restarts because the player wanted it: no failed first start */
void fe9_update_clean_exit(void);
void fe9_update_frame(int frame);     /* game thread, every frame (mods.cpp) */
#ifdef __cplusplus
}
#include <string>
void fe9_update_menu(void);           /* the Advanced View part */
std::string fe9_update_value(void);   /* main page: value of the entry "Updates", "" = nothing new */
std::string fe9_update_note(void);    /* title screen: one line, "" = nothing to say */

/* modbuild.cpp: the bundled Python and the folder of its scripts; false = no package (a checkout) */
bool fe9_modbuild_tools(std::string& python, std::string& scripts);
#endif
#endif
