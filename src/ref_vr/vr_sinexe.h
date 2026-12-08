#ifndef VR_SINEXE_H
#define VR_SINEXE_H

#include <windows.h>

/*
 * The places inside sin.exe the mod hooks or reads, for each build of it there
 * is: Steam's and GOG's SiN Gold differ only in sin.exe (ref_gl.dll, the game
 * modules and the paks are the same files), compiled from the same source with
 * the code moved a little. A build is told by its PE timestamp. Every hook still
 * checks the instruction it was given before it changes anything, so a build
 * not listed here gets Steam's places and is left alone, as it always was.
 * docs/ENGINE_NOTES.md has how each was found; GOG's were matched to Steam's by
 * the code round them.
 */
typedef struct
{
	const char *name;
	DWORD timestamp;              /* IMAGE_FILE_HEADER.TimeDateStamp */

	DWORD finish_move_call;       /* CL_SendCmd's call of CL_FinishMove */
	DWORD finish_move;            /* CL_FinishMove */
	DWORD predict_pmove_call;     /* CL_PredictMovement's call of Pmove */
	DWORD pmove;                  /* Pmove */
	DWORD joystick_adds_yaw;      /* addss xmm0, [cl.viewangles + 4] */
	DWORD joystick_stores_yaw;    /* movss [cl.viewangles + 4], xmm0 */
	DWORD add_view_weapon_call;   /* CL_AddViewWeapon's call of V_AddEntity */
	DWORD add_entity;             /* V_AddEntity */
	DWORD shoot_bullets_call;     /* the shootbullets command's call of CL_ShootBullets */
	DWORD shoot_bullets;          /* CL_ShootBullets */
	DWORD uses_vieworg;           /* addss xmm1, [cl.refdef.vieworg] */
	DWORD uses_viewyaw;           /* addss xmm1, [cl.refdef.viewangles + 4] */
	DWORD sets_command_entity;    /* mov [the entity running commands], eax */
	DWORD reads_bone_scale;       /* movss xmm0, [0.3], in the attach command */
	DWORD view_commands_call;     /* CL_AddViewWeapon's call of the command processor */
	DWORD process_commands;       /* CL_CMDS_ProcessCommands */
} sin_build_t;

/* The build of sin.exe this is running in - Steam's places for one not known. */
const sin_build_t *vr_sin_build(void);

#endif /* VR_SINEXE_H */
