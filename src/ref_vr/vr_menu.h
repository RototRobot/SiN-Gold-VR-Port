#ifndef VR_MENU_H
#define VR_MENU_H

/*
 * The VR settings in SiN's own menus. SiN's menus are text files - menus/main.mnu
 * and main_alt.mnu, under the game's locale folder - whose sliders and lists are
 * bound to console variables, and the engine looks for them in the game folder's
 * own locale folder first. So at start-up the player's own main.mnu is read, a
 * "VR settings..." line is added to Game Options and the VR screens after it, and
 * the result is written into the mod's folder (sinvr\locale\<lang>\menus, or
 * sinvr2015's): nothing of the game's is changed or shipped. Wages of Sin's other
 * menus are copied beside it, since its locale folder is the mod's own now (the
 * launcher links in the rest). Nothing is written through a link into the game's
 * folders.
 */
void vr_menu_write(void);

#endif /* VR_MENU_H */
