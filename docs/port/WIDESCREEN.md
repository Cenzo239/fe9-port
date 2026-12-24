# 16:9 widescreen

`graphics.aspect = 16:9` (menu: "16:9", live). It is the default
(`fe9_aspect`); a saved 4:3 or stretch stays and takes the old path. The app saves the value only when the
player picks one in the menu. `regress.py` and `dolphin_ref.py` run in 4:3
(`FE9_REGRESS_ASPECT=default`: the suite in the port's default, without comparing pictures).
A window opened with this setting has a 16:9 shape. Code: `port/dol-extra/gx_aurora.cpp`, section "graphics.aspect = 16:9".

## How it works
* The logical EFB stays 608x448 but covers a 16:9 picture. The game's own 2D space ("4:3 space") lies
  in the middle: X = 76 + 0.75 x.
* Full-screen perspective: camera aspect x 4/3 (`fe9_wide_aspect` in fn_80067DA4 / fn_80067984),
  viewport x 4/3. The vertical field of view is unchanged, culling follows the camera matrices.
* 2D: undistorted, in the middle 4:3 area, except the HUD, which keeps its margin to the edge of the
  picture. The anchor is a byte (+6, `enum WideSide`) of the 2D draw list's nodes, set from the owner
  of the element (`fe9_wide_hook`, `fe9_wide_node_draw`):
  - left on the map: terrain, clear condition, turn; right: button help, command plate; narrow menus
    and the forecast by the side they are on;
  - battle: HP / weapon / name panels by their half;
  - talks (for the border of their window see below) with their portraits, full-screen menus, dialogs: the middle, as a block.
  `fe9_wide_shift()` gives mouse.cpp the same offset for targets, hand and windows.
* Full-screen 2D uses the whole picture as viewport and puts the 4:3 space in place through the
  projection (a 4:3 viewport would clip portraits and icons at the old edge). Over a painted
  background (`gW.painted`) everything is cut at the 4:3 edge.
* Quads as wide as the 4:3 picture that are a plain colour or a full EFB copy (fades, tints) are
  stretched over the whole width; so is the light of a spell, a quad model of 800x600 under the 2D
  camera (`fe9_GXCallDisplayList`), and the haze of a sandstorm or snowstorm (a repeated 128x128 texture). A fade over a painted 4:3 picture with black sides stays 4:3 (white over the black
  sides would be grey); in a frame with neither a picture nor a drawn 3D scene it keeps its width
  (`gW.veilWide`, `gW.drawn3d`). Quads wholly outside the 16:9 picture are dropped.
* World to screen (fn_8005A1E8), silhouettes (fn_8004DC54 and others), projected textures
  (C_MTXLightPerspective) and the mouse are adapted.
* Movies, title, Game Over, credits with their last page and the pictures of the epilogue keep black
  sides (the sides show the EFB clear colour).
* A talk before a painted picture (story scenes, talks in the base), the maps of the narration and the
  other pictures of a story scene (`E_Event`: places such as "Phoenicis Hall") keep the 4:3 picture and get an
  ornament at both sides, in the manner of Radiant Dawn: dark stone with a vine pressed into it.
  `side_pattern.cpp` draws it at the first use (own design, no game data); `sidePattern()` puts it beside
  the picture with the picture's own quad (texture 608x296, up to 48 pixels off when it shakes; 608x448 and larger), so it
  has the same colour and blending and fades with it. It stays still when the picture shakes. Mod menu,
  Graphics, "Side pattern" (`graphics.side_pattern`, default on, live) turns it off. Fades over
  such a frame cover the whole width. Portraits are still cut at the 4:3 edge.
* The window of a talk (`window/talk2.tpl`) keeps its place and size, but its painted wooden border ended
  hard at the 4:3 edge. Over a 3D scene the carving goes on beside it and fades out (`talkBorder`,
  gx_aurora.cpp): the outer 20 pixels of the texture three times at each side, mirrored in turn. Under a
  painted picture (side pattern or black sides) the window is the original one. Tried and dropped: a
  window as wide as the picture (the text fills little more than half of it), the carving up to the
  picture's edges, a window without the wood. The see-through form (chapter 7, after the battle) and the
  small windows with a head beside the text are closed frames and stay as they are.
* Menu backgrounds are drawn larger, so they fill the width and lose about a quarter of the height:
  the cloth of status, options, lists and file menu together with the handwriting on it (`E_BackDraw`,
  `E_BackLetter`; 4/3, around the middle) and the tent of the base and its shops (1.37, from the bottom
  right). The tent keeps its bottom so that the chest stays; its fade to black at the top is redrawn with
  vertex colours, because the base's menu column ends in black there. The rooms of the other chapters' bases (stone room, kitchen, ship, hall, tent with a
  curtain, castle) are placed the same way: they lose the top quarter. A base picture is told from story
  pictures, which the same function draws, by a running `Bases...` process and its grey tint (0xDB..0xFF
  by chapter; with 0xFF only when no `E_Event` runs). Title bars (two mirrored halves) go on mirrored to the picture
  edges. Windows, text and portraits keep their place and size, so the mouse needs nothing.
  Mirrored sides were tried for the backgrounds too: the light spot of the cloth and the swords in the
  tent showed the mirror line.
* The help balloon (`E_Help`) goes with the menu window drawn last, over the map and in the base.
* The base's main menu (window 26,0 148x448) goes to the left edge with its 4:3 margin, and with it the
  small menu of Manage (`menuSide`); the mouse follows through
  `fe9_wide_menu_shift`. What it opens (Outfit, Support, Info, Save, "Leave base?") stays in the middle.
  The menu covers the dark doorway painted at the left of the stone room (chapters 8 and 9).

## Map edges
fn_80018B24 (camera shift at the edges) is unchanged. Cursor at all four edges / corners, one save
per chapter, `FE9_TEST_VOID=1` (clear colour magenta; it also hides some walls and roofs, so judge
the look without it). Chapters 1..29 checked; prologue only at its start.
* Undrawn area only in chapters 7, 10 and 16 (up to 5.5 / 4 / 11 % of the picture, 4:3: 0.2 / 3 / 2 %).
  These are indoor maps with black surroundings: it is black on black and cannot be told apart.
* Under the sea of chapters 9, 11, 12, 13 and 23 the ground ends; the water goes on, as in 4:3.

## Chapter openings
The cameras of the openings look at other places than the map cursor does. Base -> talks -> opening ->
Fight -> first turn of chapters 8..29, the prologue and chapters 1 and 4 up to their first turn, and the
scenes after chapters 1, 2, 5, 6 and 7, a picture
every 8 (12) reads at speed 6..10 with `FE9_TEST_VOID=1` in 16:9 (the openings from a base also in 4:3):
* Chapter 25, first camera move: the scenery ends at the top left, 2 % of the picture for 3.3 s (4:3:
  0.05 %). Neither culling nor the far plane: without both it is the same. Everything beyond 80 units
  there has the colour of the fog, so `fogBackdrop` (gx_aurora.cpp) clears the background to that colour
  before the map is drawn. Only in 16:9, only on this map (chapter byte 26): on other maps with fog
  the background shows on purpose (the dark gateway of chapter 18) or through the sea (chapter 3).
  `FE9_TEST_VOID` still shows the gap.
* Chapter 23, bridge view: the sea ended at the top right, up to 0.3 % for 5 s. The sea is one flat sheet
  over the empty background with texture coordinates made from the position, so `seaBeyondEdge`
  (gx_aurora.cpp) draws the same sheet on beyond its far edge, right after the game's own draw and with
  its state: same waves, tint and transparency. It starts at the edge's own two corners (no seam, no
  overlap). Only in 16:9, only on this map (chapter byte 24); the size is read from the loaded mesh.
* Chapters 7, 10, 16 and the map table after chapter 5: black surroundings, black on black.
* Chapters 1, 4, 11 and 14 and the prologue: nothing missing. For chapters 1, 4 and 14 a save of another
  chapter was set to that chapter, for the talk before turn 1 the preparations save was used.

## Known faults
* With the side pattern off, a white fade from a painted picture to a 3D scene (or back) changes from 4:3 to the whole width at
  full white.
* A patch of plain sky beside a building in the battle scenery of chapter 29 (top right): the scenery
  ends there. In 4:3 the same camera has it just outside the picture. Not patched.

## Checked
Offscreen, in a real window and in fullscreen (3024x1701), with the mouse: map, menus, forecast, battles with Thoron and Shine,
status, base, mod menu, rewind and restart windows, scenes after eight chapters, ending and all
of the credits, HD textures, sharp font, battle models, button icons, status effects over units at the
far edges. 60 fps in both; CPU 38 % (4:3), 47 % (16:9)
on chapter 29. 4:3 and stretch against the build before (bf8fbf7): two runs of the SAME build differ
by up to 8 % (map) / 29 % (status) of the pixels, nearly all by a hair (0.3 % by more than 16/255);
pairs that hit the same animation frame are pixel-identical between old and new.

Fog was switched on by hand (byte 0x80367289 = 1) on maps of chapters 12, 19 and 29: enemies out of
sight disappear, the picture is right.

## Not tested
A map that has fog by itself; displays wider than 16:9; Windows and Linux (only built and
run on macOS).

## Test helpers
Pad script command `set KEY=VALUE` changes a setting live; `FE9_TRACE_WIDE=FRAME` lists wide quads;
`FE9_FULLSCREEN=1` allows fullscreen in a scripted run.
