#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ref_vr.h"
#include "vr_menu.h"
#include "vrlog.h"

/*
 * The screens, in SiN's menu language (as base\locale\en\menus\main.mnu writes
 * it): a slideritem is "cvar low high default notches", a listitem sets its cvar
 * to the number of the line chosen, localdata says what to show on opening,
 * helpdata is the box at the bottom ("... lines"), actionitem runs a command.
 */
#define LIST_LOOK(label, chars) \
	"\"fc 0.7 0.7 0.7 0.7 oxl 130 string \\\"" label "\\\" oxl 330 drawlist \\\"numchars " #chars \
	" red 0.2 green 0.2 blue 0.2\\\"\"\r\n"
#define LIST_SEL(label, chars) \
	"selitem \"fc 1 1 1 1 oxl 130 cursor string \\\"" label "\\\" oxl 330 drawlist \\\"numchars " #chars \
	" red 0.25 green 0.25 blue 0.56\\\"\"\r\n"
#define HELP(text, lines) "helpdata \"jcx yv -160 boxtext \\\"" text "\\\"\" " #lines "\r\n"

#define ONOFF(cvar, label, help, lines) \
	"listitem " cvar " 0 " LIST_LOOK(label, 5) \
	"numitems 2\r\n\" Off\"\r\n\" On\"\r\n" \
	LIST_SEL(label, 5) HELP(help, lines) \
	"localdata \"cvarclamp 0 1 " cvar "\"\r\nenditem\r\n\r\n"

#define SLIDER(cvar, range, label, help, lines) \
	"slideritem " cvar " " range " \"fc 0.7 0.7 0.7 0.7 oxl 130 string \\\"" label \
	"\\\" fc 1 1 1 1 oxl 330 drawslider\"\r\n" \
	"selitem \"fc 1 1 1 1 oxl 130 cursor string \\\"" label "\\\" fc 1 1 1 1 oxl 330 drawslider\"\r\n" \
	HELP(help, lines) "localdata \"cvar " cvar "\"\r\nenditem\r\n\r\n"

#define ACTION(label, help, lines, action) \
	"menuitem \"fc 0.7 0.7 0.7 0.7 oxl 130 string \\\"" label "\\\"\"\r\n" \
	"selitem \"fc 1 1 1 1 oxl 130 cursor string \\\"" label "\\\"\"\r\n" \
	HELP(help, lines) "actionitem \"" action "\"\r\nenditem\r\n\r\n"

#define HEADER(title) \
	"headeritem \"fade 0.5 jcx oyt -128 box 27 1\"\r\nenditem\r\n" \
	"headeritem \"fc 1 1 1 1 jcx oyt -120 string \\\"" title "\\\"\"\r\nenditem\r\n\r\n" \
	"autoheight oyt -140\r\npadding 2\r\n\r\n"

#define RETURN \
	ACTION("Return to Previous Menu...", "This option will take you\\nback to the previous menu.", 3, "popmenu")

/* The line added to Game Options, lined up with its own. */
static const char entry[] =
	"\r\n// SiN Gold VR\r\n"
	"menuitem \"fc 0.7 0.7 0.7 0.7 oxl 150 string \\\"VR Settings...\\\"\"\r\n"
	"selitem \"fc 1 1 1 1 oxl 150 cursor string \\\"VR Settings...\\\"\"\r\n"
	HELP("Turning, comfort, roomscale, handedness,\\nweapons and hands for VR.", 5)
	"actionitem \"pushmenu vrsettings\"\r\nenditem\r\n\r\n";

static const char screens[] =
	"\r\n//===========================================================================\r\n"
	"// SiN Gold VR: the VR settings (written by ref_vr.dll from this game's own menu)\r\n"
	"//===========================================================================\r\n"
	"menulevel vrsettings\r\n\r\n"
	HEADER("VR SETTINGS")
	"listitem vr_snap_turn 0 " LIST_LOOK("Turning:", 8)
	"numitems 2\r\n\" Smooth\"\r\n\" Snap\"\r\n"
	LIST_SEL("Turning:", 8)
	HELP("Smooth turns you as long as the stick is held;\\nsnap turns you a step at a time.", 5)
	"localdata \"cvarclamp 0 1 vr_snap_turn\"\r\nenditem\r\n\r\n"
	SLIDER("vr_snap_angle", "15 90 45 5", "Snap Turn Angle:",
		"How far each snap turn turns you:\\n15 to 90 degrees.", 5)
	"listitem vr_move_dir 1 " LIST_LOOK("Move Towards:", 6)
	"numitems 3\r\n\" Body\"\r\n\" Head\"\r\n\" Hand\"\r\n"
	LIST_SEL("Move Towards:", 6)
	HELP("Which way the stick's forward is: where you\\nfaced when you recentred, where you look,\\n"
		"or where the moving hand points.", 6)
	"localdata \"cvarclamp 0 2 vr_move_dir\"\r\nenditem\r\n\r\n"
	SLIDER("vr_vignette", "0 1 0 10", "Comfort Vignette:",
		"Darkens the edge of the view while the stick\\nmoves or turns you. Leftmost is off.", 5)
	ONOFF("vr_roomscale", "Walk In Your Room:", "Walking in your room moves you in the game.", 4)
	ONOFF("vr_crouch", "Crouch In Your Room:", "Crouching for real crouches in the game.\\n"
		"Recentre standing up straight.", 5)
	ONOFF("vr_ladder_assist", "Ladder Helper:", "Pushing at a ladder climbs straight up it.", 4)
	ONOFF("vr_left_handed", "Left Handed:", "The weapon in your left hand, and the buttons\\n"
		"swapped. Apply it below.", 5)
	ONOFF("vr_swap_sticks", "Swap Sticks:", "Move with the right stick and turn with the\\n"
		"left (jump and crouch swap too). Apply below.", 5)
	ACTION("Apply Left Handed / Swap Sticks", "Restarts the video so the controllers take\\n"
		"the hands and sticks set above.", 5, "stuffcmd \\\"vid_restart\\\"")
	ACTION("Recentre The View", "Forward and your standing height are measured\\nfrom here. Stand up straight.", 5,
		"stuffcmd \\\"vr_recenter 1\\\"")
	ACTION("Weapons And Hands...", "Weapon buttons, akimbo, the holster menus,\\nhaptics and your other hand.", 5,
		"pushmenu vrhands")
	RETURN
	"\r\n"
	"menulevel vrhands\r\n\r\n"
	HEADER("VR WEAPONS AND HANDS")
	ONOFF("vr_weapon_buttons", "Weapon Buttons:", "On: B and Y change weapon.\\n"
		"Off: B is weapon mode, Y the selected item.", 5)
	ONOFF("vr_akimbo", "Akimbo Magnums:", "With the dual magnums, each trigger fires\\nthe magnum in its own hand.", 5)
	"listitem vr_holster_invert 0 " LIST_LOOK("Holster Menus Pick:", 15)
	"numitems 2\r\n\" On Hand Out\"\r\n\" On Letting Go\"\r\n"
	LIST_SEL("Holster Menus Pick:", 15)
	HELP("The weapon and inventory menus pick when\\nyour hand leaves the holster, or when you\\n"
		"let go of the grip there.", 6)
	"localdata \"cvarclamp 0 1 vr_holster_invert\"\r\nenditem\r\n\r\n"
	ONOFF("vr_two_hand", "Two Handed Guns:", "Your other hand takes a long gun's\\nfore-end with its grip.", 5)
	ONOFF("vr_gestures", "Body Holsters:", "Grips at your shoulders and hips change\\nweapon and use the inventory.", 5)
	ONOFF("vr_haptics", "Vibration:", "The controllers buzz for shots, hits\\nand holsters.", 5)
	SLIDER("vr_other_hand_scale", "0.5 2 1 6", "Other Hand Size:",
		"The size of the hand beside your gun.\\nYou can also hold the grip and use the stick.", 5)
	ONOFF("vr_other_hand_follow", "Other Hand Follows Gun:", "Grows and shrinks your other hand\\nwith the gun.", 5)
	ACTION("Reset This Weapon's Grip", "Puts the weapon in your hand back where\\nit first sat.", 5,
		"stuffcmd \\\"vr_weapon_reset 1\\\"")
	RETURN;

typedef struct
{
	char *text;
	size_t length;
} text_t;

static int read_all(const char *path, text_t *out)
{
	HANDLE file = CreateFileA(path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	DWORD size, got = 0;

	out->text = NULL;
	out->length = 0;
	if (file == INVALID_HANDLE_VALUE)
	{
		return 0;
	}
	size = GetFileSize(file, NULL);
	if (size == INVALID_FILE_SIZE || size > 8 * 1024 * 1024)
	{
		CloseHandle(file);
		return 0;
	}
	out->text = (char *)malloc(size + 1);
	if (!out->text || !ReadFile(file, out->text, size, &got, NULL) || got != size)
	{
		CloseHandle(file);
		free(out->text);
		out->text = NULL;
		return 0;
	}
	CloseHandle(file);
	out->text[size] = '\0';
	out->length = size;
	return 1;
}

/* Writes it only if it is not there already as it is, so the file is not
   touched on every start. */
static int write_all(const char *path, const char *first, size_t first_length, const char *second,
	size_t second_length, const char *third, size_t third_length)
{
	text_t old;
	HANDLE file;
	DWORD put;
	int ok;

	if (read_all(path, &old))
	{
		int same = old.length == first_length + second_length + third_length &&
			memcmp(old.text, first, first_length) == 0 &&
			memcmp(old.text + first_length, second, second_length) == 0 &&
			memcmp(old.text + first_length + second_length, third, third_length) == 0;

		free(old.text);
		if (same)
		{
			return 1;
		}
	}

	file = CreateFileA(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	if (file == INVALID_HANDLE_VALUE)
	{
		return 0;
	}
	ok = WriteFile(file, first, (DWORD)first_length, &put, NULL) && put == first_length &&
		WriteFile(file, second, (DWORD)second_length, &put, NULL) && put == second_length &&
		WriteFile(file, third, (DWORD)third_length, &put, NULL) && put == third_length;
	CloseHandle(file);
	return ok;
}

/* Whether a folder that exists is a link (a junction) - into the game's own. */
static int is_link(const char *path)
{
	DWORD attributes = GetFileAttributesA(path);

	return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_REPARSE_POINT);
}

/* Makes a folder that is the mod's own, or says why not. */
static int own_folder(const char *path)
{
	if (is_link(path))
	{
		return 0;
	}
	CreateDirectoryA(path, NULL);
	return (GetFileAttributesA(path) & FILE_ATTRIBUTE_DIRECTORY) && !is_link(path);
}

/* Where Game Options' list begins: after its "padding" line. */
static const char *entry_point(const char *text)
{
	const char *level = strstr(text, "menulevel gameoptions");
	const char *padding, *end;

	if (!level)
	{
		return NULL;
	}
	padding = strstr(level, "\npadding");
	end = strstr(level + 1, "\nmenulevel");
	if (!padding || (end && padding > end))
	{
		return NULL;
	}
	padding = strchr(padding + 1, '\n');
	return padding ? padding + 1 : NULL;
}

static int write_menu(const char *from, const char *to)
{
	text_t source;
	const char *at;
	char *combined;
	size_t before, total;
	int ok;

	if (!read_all(from, &source))
	{
		return 0;
	}
	if (strstr(source.text, "menulevel vrsettings"))
	{
		free(source.text); /* someone's own already has it */
		return 0;
	}

	at = entry_point(source.text);
	if (!at)
	{
		vrlog("VR: %s has no Game Options list to put the VR settings in", from);
		free(source.text);
		return 0;
	}

	before = (size_t)(at - source.text);
	total = source.length + sizeof(entry) - 1;
	combined = (char *)malloc(total);
	if (!combined)
	{
		free(source.text);
		return 0;
	}
	memcpy(combined, source.text, before);
	memcpy(combined + before, entry, sizeof(entry) - 1);
	memcpy(combined + before + sizeof(entry) - 1, at, source.length - before);

	ok = write_all(to, combined, total, screens, sizeof(screens) - 1, "", 0);
	free(combined);
	free(source.text);
	return ok;
}

/* Copies a folder's files, and its folders', as they are (Wages of Sin's other
   menus, beside the written one). */
static void copy_tree(const char *from, const char *to, int depth)
{
	WIN32_FIND_DATAA found;
	char pattern[MAX_PATH], source[MAX_PATH], target[MAX_PATH];
	HANDLE search;

	if (depth > 4 || !own_folder(to))
	{
		return;
	}
	_snprintf(pattern, sizeof(pattern), "%s\\*", from);
	pattern[sizeof(pattern) - 1] = '\0';
	search = FindFirstFileA(pattern, &found);
	if (search == INVALID_HANDLE_VALUE)
	{
		return;
	}
	do
	{
		if (strcmp(found.cFileName, ".") == 0 || strcmp(found.cFileName, "..") == 0 ||
			_stricmp(found.cFileName, "main.mnu") == 0 || _stricmp(found.cFileName, "main_alt.mnu") == 0)
		{
			continue;
		}
		_snprintf(source, sizeof(source), "%s\\%s", from, found.cFileName);
		_snprintf(target, sizeof(target), "%s\\%s", to, found.cFileName);
		source[sizeof(source) - 1] = target[sizeof(target) - 1] = '\0';
		if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			copy_tree(source, target, depth + 1);
		}
		else
		{
			CopyFileA(source, target, FALSE);
		}
	} while (FindNextFileA(search, &found));
	FindClose(search);
}

void vr_menu_write(void)
{
	char exe[MAX_PATH], base[MAX_PATH], from[MAX_PATH], to[MAX_PATH], path[MAX_PATH];
	const char *game, *lang, *source_game;
	cvar_t *game_cvar = vr_cvar("game", "", 0), *locale_cvar = vr_cvar("locale", "en", 0);
	char *slash;
	int written = 0, i;
	static const char *const names[] = { "main.mnu", "main_alt.mnu" };

	game = game_cvar && game_cvar->string ? game_cvar->string : "";
	lang = locale_cvar && locale_cvar->string && locale_cvar->string[0] ? locale_cvar->string : "en";
	if (!game[0] || strchr(game, '\\') || strchr(game, '/') || strchr(lang, '\\') || strchr(lang, '/') ||
		_stricmp(game, "base") == 0 || _stricmp(game, "2015") == 0)
	{
		return; /* not the mod's folder: nothing of the game's is written to */
	}

	if (!GetModuleFileNameA(NULL, exe, sizeof(exe)) || !(slash = strrchr(exe, '\\')))
	{
		return;
	}
	*slash = '\0';
	strcpy(base, exe);

	/* Wages of Sin's menus, for a folder like sinvr2015; SiN's otherwise */
	source_game = strstr(game, "2015") ? "2015" : "base";
	_snprintf(from, sizeof(from), "%s\\%s\\locale\\%s\\menus", base, source_game, lang);
	from[sizeof(from) - 1] = '\0';

	/* the mod's own folders, every step of the way */
	_snprintf(path, sizeof(path), "%s\\%s\\locale", base, game);
	path[sizeof(path) - 1] = '\0';
	if (!own_folder(path))
	{
		vrlog("VR: %s is a link into the game's own files - the VR settings menu is not written "
			"(start the game with its SiN VR launcher once)", path);
		return;
	}
	_snprintf(path, sizeof(path), "%s\\%s\\locale\\%s", base, game, lang);
	path[sizeof(path) - 1] = '\0';
	_snprintf(to, sizeof(to), "%s\\menus", path);
	to[sizeof(to) - 1] = '\0';
	if (!own_folder(path) || !own_folder(to))
	{
		vrlog("VR: %s cannot be the mod's own - the VR settings menu is not written", to);
		return;
	}

	if (strcmp(source_game, "2015") == 0)
	{
		copy_tree(from, to, 0);
	}

	for (i = 0; i < 2; ++i)
	{
		char source[MAX_PATH], target[MAX_PATH];

		_snprintf(source, sizeof(source), "%s\\%s", from, names[i]);
		_snprintf(target, sizeof(target), "%s\\%s", to, names[i]);
		source[sizeof(source) - 1] = target[sizeof(target) - 1] = '\0';
		written += write_menu(source, target);
	}
	vrlog("VR: the VR settings are in %d of the game's menus (%s\\locale\\%s\\menus)", written, game, lang);
}
