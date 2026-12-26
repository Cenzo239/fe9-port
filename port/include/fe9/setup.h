/* fe9/setup.h: the setup pages before the game starts (setup.cpp) and the look they share with
   the mod builder's window (modbuild.cpp). docs/port/RELEASE.md "First start". */
#ifndef FE9_SETUP_H
#define FE9_SETUP_H

#include <string>

/* app_mac.cpp: file / folder dialog for the disc, then the check. Blocks: call it off the main
   thread. 1 = usable (root), 0 = cancelled, -1 = not usable (err, for the player) */
int fe9_app_pick_disc(bool folder, std::string& root, std::string& err);
const char* fe9_app_use_disc(const std::string& root);   /* stores it; the files root */
const char* fe9_app_disc_error(void);    /* why the stored disc is not usable; "" = none stored */
std::string fe9_choose_error(void);      /* why no file dialog could be opened; "" = fine */

/* modbuild.cpp */
bool fe9_modbuild_setup_page(void);      /* draws the page; true = go on with the game */
bool fe9_modbuild_outdated(void);        /* built mods that this version makes better */
bool fe9_modbuild_outdated_page(void);   /* as fe9_modbuild_setup_page */
extern "C" void fe9_modbuild_stop(void); /* the window was closed: stop a running build (weak default: os_dol.cpp) */
void fe9_modbuild_folder_row(void);      /* the mod folder: heading, path, buttons, what is wrong with it */
extern "C" int fe9_modbuild_choosing(void);   /* its dialog is open, or the check runs */
std::string fe9_modbuild_font(void);     /* a font file of the package or "" */

namespace fe9ui {
enum Font { Body, Small, Heading, Title, kFonts };

void initFonts(void);      /* inside Aurora's ImGui init callback */
float scale(void);         /* window units per layout unit (Windows / Linux display scaling) */
float testScale(void);   /* FE9_SETUP_SCALE=1.5: the pages as at 150 % display scale (tests), else 0 */

/* the light look of the setup pages, for the lifetime of the object */
class Look {
public:
    Look();
    ~Look();
    Look(const Look&) = delete;
    Look& operator=(const Look&) = delete;
private:
    void* old;
};

/* centred panel with a title, scrolling content and a footer for the buttons:
     beginPanel(); content; beginFooter(); buttons; endPanel(); */
void beginPanel(const char* title, bool wholeWindow);
void beginFooter(void);
void endPanel(void);

void text(const char* s);       /* wrapped */
void path(const char* s);       /* one line; a long one loses its beginning */
void hint(const char* s);       /* small, grey, wrapped */
void heading(const char* s);
void error(const char* s);      /* boxed */
void gap(float units);
void progress(const char* name, float f, const char* state, bool failed);
enum ButtonKind { Primary, Secondary, Blue, Found };   /* Blue: Primary without the focus; Found: green, with a tick */
bool button(const char* label, ButtonKind kind);       /* at the cursor */
/* footer buttons, placed from the right edge inwards (first call = rightmost) */
bool footerButton(const char* label, ButtonKind kind);
bool footerLeft(const char* label);

/* test hook (no mouse needed): FE9_MODBUILD_AUTO=word[,word...] presses the button `what` once it
   has been shown for FE9_MODBUILD_AUTO_DELAY frames (default 300), so that a screenshot can be
   taken first. FE9_CHOOSE_DISC / FE9_CHOOSE_FOLDER: the path a file dialog would return.
   Words: disc, start, hd, build, skip and retry (first start), cancel, go, again, open, outdated, later */
bool autoPress(const char* what);
}

#endif
