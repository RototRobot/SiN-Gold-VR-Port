/*
 * SiN Gold VR: what the game copies (SiN's and Wages of Sin's) call in the shared
 * game code, vr_game.cpp. Game headers come first: this uses their types.
 */
#ifndef VR_GAME_H
#define VR_GAME_H

/* How hard the blow Fists::Strike is landing is, against the button's: a
   swung punch lands harder the faster the fist was going. 1 otherwise. */
extern float vr_strike_scale;

/* The view weapon's idle animation is to be held still (the renderer says so):
   Weapon::ForceIdle takes the idle pose once and keeps it, and comes back
   every VR_IDLE_BEAT seconds in place of the animation's end. */
#define VR_IDLE_BEAT 0.5f
qboolean VR_HoldWeaponStill(Sentient *owner);

/* Which way to steer a guided missile, as world angles: where the hand
   holding the weapon points (vr_missile_steer 1, the default) or where the
   head looks (2), telling the renderer so that it does not turn the picture
   twice. fallback when that is not tracked, or the game runs without the VR
   renderer, or vr_missile_steer is 0. */
class Player;
Vector VR_MissileSteering(Player *player, Vector fallback);

/* "use <name>" for an inventory item the player carries - Wages of Sin's
   flashlight and goggles, the powerups - uses it as invuse would, so that a
   controller button can name one; "select:<name>" only makes it the current
   item. Returns false for anything else (weapons go on as before). */
qboolean VR_UseInventoryItem(Player *player, const char *name);

/* Where the player's head is and the way it looks, in the world, when the
   renderer is tracking it - for things the head points, like Wages of Sin's
   flashlight. yaw is the player's view yaw (v_angle's). Returns false
   otherwise, leaving start and forward alone. */
qboolean VR_HeadView(Player *player, float yaw, Vector *start, Vector *forward);

/* The dual magnums held akimbo (DualMagnum::ReadyWeapon and Shoot,
   Weapon::MuzzleOffset). VR_AkimboModel, as they are drawn, gives them the single
   magnum's view model for the renderer to draw in each hand, or their own back.
   VR_AkimboShoot is asked before each shot - true to fire it (false is not used
   now) - from the magnum in the hand that pulled: GunPosition and MuzzleOffset
   (VR_AkimboBarrel) follow that hand until VR_AkimboShotDone. Without akimbo
   they change nothing. */
class Weapon;
void VR_AkimboModel(Weapon *weapon, Sentient *owner);
qboolean VR_AkimboShoot(Weapon *weapon, Sentient *owner);
void VR_AkimboShotDone(void);
void VR_AkimboBarrel(float offset[3]);

#endif /* VR_GAME_H */
