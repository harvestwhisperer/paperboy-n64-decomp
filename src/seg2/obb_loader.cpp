#include "common.h"
#include "src/seg2/obb_loader.h"
#include "types/compiled_script.h"
#include "types/object_behavior.h"
#include "types/gol_bin_parser.h"
#include "types/region.h"
#include "types/path.h"
#include "types/group_def.h"
#include "types/round_clock.h"
#include "types/behavior_state.h"
#include "types/route.h"
#include "types/effect_database.h"
#include "src/seg2/effect_database.h"
#include "src/main/name_utils.h"
#include "ids/tokens/obb.h"

// The keywords of the scripts (with their tokens), the first-letter index and the flag prepare() fills.
s32 gObbKeywordsReady = 0;

GolKeywordParser_Entry gObbKeywords[0x21C] = {
    { 0, OBB_Variables, "Variables" },
    { 0, OBB_Expressions, "Expressions" },
    { 0, OBB_Regions, "Regions" },
    { 0, OBB_Effects, "Effects" },
    { 0, OBB_Timers, "Timers" },
    { 0, OBB_Groups, "Groups" },
    { 0, OBB_Paths, "Paths" },
    { 0, OBB_BehaviorStates, "BehaviorStates" },
    { 0, OBB_MotionState, "MotionState" },
    { 0, OBB_MotionStates, "MotionStates" },
    { 0, OBB_AnimationState, "AnimationState" },
    { 0, OBB_TriggerScripts, "TriggerScripts" },
    { 0, OBB_Length, "Length" },
    { 0, OBB_Repeat, "Repeat" },
    { 0, OBB_Name, "Name" },
    { 0, OBB_Global, "Global" },
    { 0, OBB_Local, "Local" },
    { 0, OBB_Fixed, "Fixed" },
    { 0, OBB_Spline, "Spline" },
    { 0, OBB_Loose, "Loose" },
    { 0, OBB_Radius, "Radius" },
    { 0, OBB_Position, "Position" },
    { 0, OBB_Class, "Class" },
    { 0, OBB_IDs, "IDs" },
    { 0, OBB_VAR_ANGLE, "VAR_ANGLE" },
    { 0, OBB_VAR_ALTITUDE, "VAR_ALTITUDE" },
    { 0, OBB_VAR_ALWAYSACTIVE, "VAR_ALWAYSACTIVE" },
    { 0, OBB_VAR_ANGRY, "VAR_ANGRY" },
    { 0, OBB_VAR_ATTITUDE, "VAR_ATTITUDE" },
    { 0, OBB_VAR_NEAR, "VAR_NEAR" },
    { 0, OBB_VAR_PBDIST, "VAR_PBDIST" },
    { 0, OBB_VAR_PBOK, "VAR_PBOK" },
    { 0, OBB_VAR_PBKO, "VAR_PBKO" },
    { 0, OBB_VAR_SUBSCRIBING, "VAR_SUBSCRIBING" },
    { 0, OBB_VAR_SPEED, "VAR_SPEED" },
    { 0, OBB_VAR_ROTSPEED, "VAR_ROTSPEED" },
    { 0, OBB_VAR_GRAVITY, "VAR_GRAVITY" },
    { 0, OBB_VAR_MASS, "VAR_MASS" },
    { 0, OBB_VAR_ACCEL, "VAR_ACCEL" },
    { 0, OBB_VAR_BRAKE, "VAR_BRAKE" },
    { 0, OBB_VAR_QUADRANT, "VAR_QUADRANT" },
    { 0, OBB_VAR_PAPERS, "VAR_PAPERS" },
    { 0, OBB_VAR_MAXPAPERS, "VAR_MAXPAPERS" },
    { 0, OBB_VAR_RADIUS, "VAR_RADIUS" },
    { 0, OBB_VAR_POWERUP, "VAR_POWERUP" },
    { 0, OBB_VAR_PBDIST, "VAR_PBDIST" },
    { 0, OBB_VAR_GENERIC, "VAR_GENERIC" },
    { 0, OBB_VAR_FACEPATH, "VAR_FACEPATH" },
    { 0, OBB_VAR_HALFTURN, "VAR_HALFTURN" },
    { 0, OBB_VAR_FULLTURN, "VAR_FULLTURN" },
    { 0, OBB_VAR_BONUS, "VAR_BONUS" },
    { 0, OBB_VAR_SPITEFFECT, "VAR_SPITEFFECT" },
    { 0, OBB_VAR_LIVES, "VAR_LIVES" },
    { 0, OBB_VAR_DEATHENDSLEVEL, "VAR_DEATHENDSLEVEL" },
    { 0, OBB_VAR_BUMPDAMAGE, "VAR_BUMPDAMAGE" },
    { 0, OBB_VAR_HITDAMAGE, "VAR_HITDAMAGE" },
    { 0, OBB_VAR_SLAMDAMAGE, "VAR_SLAMDAMAGE" },
    { 0, OBB_VAR_SMASHDAMAGE, "VAR_SMASHDAMAGE" },
    { 0, OBB_VAR_RESETHEALTH, "VAR_RESETHEALTH" },
    { 0, OBB_VAR_RESETLIVES, "VAR_RESETLIVES" },
    { 0, OBB_VAR_HAPPY, "VAR_HAPPY" },
    { 0, OBB_VAR_HASARROW, "VAR_HASARROW" },
    { 0, OBB_BYTE, "BYTE" },
    { 0, OBB_IF, "IF" },
    { 0, OBB_IFN, "IFN" },
    { 0, OBB_IFE, "IFE" },
    { 0, OBB_IFNE, "IFNE" },
    { 0, OBB_IFL, "IFL" },
    { 0, OBB_IFLE, "IFLE" },
    { 0, OBB_IFG, "IFG" },
    { 0, OBB_IFGE, "IFGE" },
    { 0, OBB_IFIN, "IFIN" },
    { 0, OBB_IFNIN, "IFNIN" },
    { 0, OBB_ENDIF, "ENDIF" },
    { 0, OBB_ELSEIF, "ELSEIF" },
    { 0, OBB_ELSE, "ELSE" },
    { 0, OBB_MOV, "MOV" },
    { 0, OBB_SUB, "SUB" },
    { 0, OBB_ADD, "ADD" },
    { 0, OBB_MUL, "MUL" },
    { 0, OBB_INC, "INC" },
    { 0, OBB_DEC, "DEC" },
    { 0, OBB_NOT, "NOT" },
    { 0, OBB_B, "B" },
    { 0, OBB_P, "P" },
    { 0, OBB_R, "R" },
    { 0, OBB_E, "E" },
    { 0, OBB_F, "F" },
    { 0, OBB_V, "V" },
    { 0, OBB_I, "I" },
    { 0, OBB_S, "S" },
    { 0, OBB_T, "T" },
    { 0, OBB_G, "G" },
    { 0, OBB_EVENT, "EVENT" },
    { 0, OBB_RESET, "RESET" },
    { 0, OBB_JUMP, "JUMP" },
    { 0, OBB_TURBO, "TURBO" },
    { 0, OBB_STRAFE, "STRAFE" },
    { 0, OBB_CENTRALIZE, "CENTRALIZE" },
    { 0, OBB_SHOOT, "SHOOT" },
    { 0, OBB_POWERUP, "POWERUP" },
    { 0, OBB_ATTACK, "ATTACK" },
    { 0, OBB_BUMP, "BUMP" },
    { 0, OBB_RUMBLESTART, "RUMBLESTART" },
    { 0, OBB_RUMBLESTOP, "RUMBLESTOP" },
    { 0, OBB_STARTTIMER, "STARTTIMER" },
    { 0, OBB_ENDTIMER, "ENDTIMER" },
    { 0, OBB_STARTFX, "STARTFX" },
    { 0, OBB_ENDFX, "ENDFX" },
    { 0, OBB_SPITFX, "SPITFX" },
    { 0, OBB_STARTFXP, "STARTFXP" },
    { 0, OBB_ENDFXP, "ENDFXP" },
    { 0, OBB_SPITFXP, "SPITFXP" },
    { 0, OBB_Time, "Time" },
    { 0, OBB_LoopTime, "LoopTime" },
    { 0, OBB_LoopCount, "LoopCount" },
    { 0, OBB_CUSTOM, "CUSTOM" },
    { 0, OBB_GETSPEED, "GETSPEED" },
    { 0, OBB_GETDIFFICULTY, "GETDIFFICULTY" },
    { 0, OBB_GETSUBSCRIBERS, "GETSUBSCRIBERS" },
    { 0, OBB_SETPATHNODE, "SETPATHNODE" },
    { 0, OBB_DELETE, "DELETE" },
    { 0, OBB_DISAPPEAR, "DISAPPEAR" },
    { 0, OBB_APPEAR, "APPEAR" },
    { 0, OBB_VARIATION, "VARIATION" },
    { 0, OBB_GETQUADRANT, "GETQUADRANT" },
    { 0, OBB_GETLEFT, "GETLEFT" },
    { 0, OBB_GETFRONT, "GETFRONT" },
    { 0, OBB_TIG, "TIG" },
    { 0, OBB_BOUNCE, "BOUNCE" },
    { 0, OBB_RAND, "RAND" },
    { 0, OBB_REGION, "REGION" },
    { 0, OBB_UNTARGET, "UNTARGET" },
    { 0, OBB_TARGET, "TARGET" },
    { 0, OBB_TARGETPBOY, "TARGETPBOY" },
    { 0, OBB_TARGETSELF, "TARGETSELF" },
    { 0, OBB_TARGETINDEX, "TARGETINDEX" },
    { 0, OBB_TARGETRANDOM, "TARGETRANDOM" },
    { 0, OBB_TARGETNEAREST, "TARGETNEAREST" },
    { 0, OBB_TARGETFARTHEST, "TARGETFARTHEST" },
    { 0, OBB_BPREV, "BPREV" },
    { 0, OBB_AIM, "AIM" },
    { 0, OBB_FACE, "FACE" },
    { 0, OBB_VFACE, "VFACE" },
    { 0, OBB_AWAY, "AWAY" },
    { 0, OBB_VAWAY, "VAWAY" },
    { 0, OBB_REVERSE, "REVERSE" },
    { 0, OBB_PASSTHRU, "PASSTHRU" },
    { 0, OBB_PASSTHRUOFF, "PASSTHRUOFF" },
    { 0, OBB_ABORT, "ABORT" },
    { 0, OBB_PUBERTY, "PUBERTY" },
    { 0, OBB_NEAR, "NEAR" },
    { 0, OBB_HEADLINE, "HEADLINE" },
    { 0, OBB_ADDTIME, "ADDTIME" },
    { 0, OBB_ADDHEALTH, "ADDHEALTH" },
    { 0, OBB_ADDLIVES, "ADDLIVES" },
    { 0, OBB_GRAP, "GRAP" },
    { 0, OBB_FREEZE, "FREEZE" },
    { 0, OBB_UNFREEZE, "UNFREEZE" },
    { 0, OBB_FREEZETARGET, "FREEZETARGET" },
    { 0, OBB_UNFREEZETARGET, "UNFREEZETARGET" },
    { 0, OBB_TUTORIAL, "TUTORIAL" },
    { 0, OBB_S_Hit1, "S_Hit1" },
    { 0, OBB_S_Hit2, "S_Hit2" },
    { 0, OBB_S_Collide1, "S_Collide1" },
    { 0, OBB_S_Collide2, "S_Collide2" },
    { 0, OBB_S_Move, "S_Move" },
    { 0, OBB_S_Move2, "S_Move2" },
    { 0, OBB_S_Angry, "S_Angry" },
    { 0, OBB_S_Happy, "S_Happy" },
    { 0, OBB_S_Shoot, "S_Shoot" },
    { 0, OBB_S_Surprised, "S_Surprised" },
    { 0, OBB_S_Delivery, "S_Delivery" },
    { 0, OBB_S_Perfect, "S_Perfect" },
    { 0, OBB_S_Occ, "S_Occ" },
    { 0, OBB_S_Near, "S_Near" },
    { 0, OBB_S_Warn, "S_Warn" },
    { 0, OBB_S_Explode, "S_Explode" },
    { 0, OBB_S_Jump, "S_Jump" },
    { 0, OBB_S_LandSoft, "S_LandSoft" },
    { 0, OBB_S_LandHard, "S_LandHard" },
    { 0, OBB_S_On, "S_On" },
    { 0, OBB_S_GROUNDDIRT, "S_GROUNDDIRT" },
    { 0, OBB_S_GROUNDMUD, "S_GROUNDMUD" },
    { 0, OBB_S_GROUNDGRASS, "S_GROUNDGRASS" },
    { 0, OBB_S_GROUNDGRAVEL, "S_GROUNDGRAVEL" },
    { 0, OBB_S_GROUNDSAND, "S_GROUNDSAND" },
    { 0, OBB_S_GROUNDSTONE, "S_GROUNDSTONE" },
    { 0, OBB_S_GROUNDWATER, "S_GROUNDWATER" },
    { 0, OBB_S_GROUNDWOOD, "S_GROUNDWOOD" },
    { 0, OBB_S_GROUNDSIDE, "S_GROUNDSIDE" },
    { 0, OBB_S_SPLASH, "S_SPLASH" },
    { 0, OBB_S_POWRGT, "S_POWRGT" },
    { 0, OBB_S_ROCKET, "S_ROCKET" },
    { 0, OBB_S_SUPERJ, "S_SUPERJ" },
    { 0, OBB_S_PSPRAY, "S_PSPRAY" },
    { 0, OBB_S_MONSTR, "S_MONSTR" },
    { 0, OBB_S_EARTHQ, "S_EARTHQ" },
    { 0, OBB_S_HOMING, "S_HOMING" },
    { 0, OBB_S_FREEZE, "S_FREEZE" },
    { 0, OBB_S_POWOUT, "S_POWOUT" },
    { 0, OBB_S_STUNT, "S_STUNT" },
    { 0, OBB_S_SECRET, "S_SECRET" },
    { 0, OBB_S_DAMAGE, "S_DAMAGE" },
    { 0, OBB_S_ENDGOOD, "S_ENDGOOD" },
    { 0, OBB_S_ENDBAD, "S_ENDBAD" },
    { 0, OBB_S_DIE, "S_DIE" },
    { 0, OBB_S_PRESET, "S_PRESET" },
    { 0, OBB_S_HOMTRGT, "S_HOMTRGT" },
    { 0, OBB_S_ClassA, "S_ClassA" },
    { 0, OBB_S_ClassC, "S_ClassC" },
    { 0, OBB_S_Misc1, "S_Misc1" },
    { 0, OBB_S_Misc2, "S_Misc2" },
    { 0, OBB_S_Misc3, "S_Misc3" },
    { 0, OBB_S_QUIET, "S_QUIET" },
    { 0, OBB_S_QUIET_LOOPS, "S_QUIET_LOOPS" },
    { 0, OBB_S_BOYHIT, "S_BOYHIT" },
    { 0, OBB_S_BUNDLE, "S_BUNDLE" },
    { 0, OBB_S_COIN, "S_COIN" },
    { 0, OBB_S_CURSMOVE, "S_CURSMOVE" },
    { 0, OBB_S_CURSSELC, "S_CURSSELC" },
    { 0, OBB_S_JUMP, "S_JUMP" },
    { 0, OBB_S_LAND, "S_LAND" },
    { 0, OBB_S_PAPHIT, "S_PAPHIT" },
    { 0, OBB_S_POWER, "S_POWER" },
    { 0, OBB_S_THROW, "S_THROW" },
    { 0, OBB_S_TURBO, "S_TURBO" },
    { 0, OBB_S_WOBBLE, "S_WOBBLE" },
    { 0, OBB_S_BONTIM, "S_BONTIM" },
    { 0, OBB_S_BONLIF, "S_BONLIF" },
    { 0, OBB_S_BONHLT, "S_BONHLT" },
    { 0, OBB_S_BONGET, "S_BONGET" },
    { 0, OBB_S_BONHIT, "S_BONHIT" },
    { 0, OBB_S_POWRGT, "S_POWRGT" },
    { 0, OBB_S_STUNT, "S_STUNT" },
    { 0, OBB_S_PRESET, "S_PRESET" },
    { 0, OBB_S_DIE, "S_DIE" },
    { 0, OBB_S_SKID, "S_SKID" },
    { 0, OBB_S_LGJUMP, "S_LGJUMP" },
    { 0, OBB_DAMAGE, "DAMAGE" },
    { 0, OBB_DELIVERY, "DELIVERY" },
    { 0, OBB_PERFECT, "PERFECT" },
    { 0, OBB_STUNT, "STUNT" },
    { 0, OBB_BIGSTUNT, "BIGSTUNT" },
    { 0, OBB_GETPBOK, "GETPBOK" },
    { 0, OBB_GETPBDIST, "GETPBDIST" },
    { 0, OBB_GETPBSIDE, "GETPBSIDE" },
    { 0, OBB_ROTATE, "ROTATE" },
    { 0, OBB_BONUS, "BONUS" },
    { 0, OBB_SEND, "SEND" },
    { 0, OBB_SENDNEXT, "SENDNEXT" },
    { 0, OBB_SENDTARGET, "SENDTARGET" },
    { 0, OBB_SENDCHILD, "SENDCHILD" },
    { 0, OBB_SENDPARENT, "SENDPARENT" },
    { 0, OBB_STOP, "STOP" },
    { 0, OBB_TRANS, "TRANS" },
    { 0, OBB_AS_A0, "AS_A0" },
    { 0, OBB_AS_NONE, "AS_NONE" },
    { 0, OBB_AS_NONAME, "AS_NONAME" },
    { 0, OBB_AS_ANGRY, "AS_ANGRY" },
    { 0, OBB_AS_ATTACK, "AS_ATTACK" },
    { 0, OBB_AS_ATTACK2, "AS_ATTACK2" },
    { 0, OBB_AS_POSTATTACK, "AS_POSTATTACK" },
    { 0, OBB_AS_BEENHIT1, "AS_BEENHIT1" },
    { 0, OBB_AS_BEENHIT2, "AS_BEENHIT2" },
    { 0, OBB_AS_BEENHIT3, "AS_BEENHIT3" },
    { 0, OBB_AS_BEENHIT4, "AS_BEENHIT4" },
    { 0, OBB_AS_BACKHIT1, "AS_BACKHIT1" },
    { 0, OBB_AS_BACKHIT2, "AS_BACKHIT2" },
    { 0, OBB_AS_BEENBACKHIT1, "AS_BEENBACKHIT1" },
    { 0, OBB_AS_BEENBACKHIT2, "AS_BEENBACKHIT2" },
    { 0, OBB_AS_BEENCAUGHT, "AS_BEENCAUGHT" },
    { 0, OBB_AS_BEENJERKED, "AS_BEENJERKED" },
    { 0, OBB_AS_BEENSURPRISED, "AS_BEENSURPRISED" },
    { 0, OBB_AS_BEENSURPRISED2, "AS_BEENSURPRISED2" },
    { 0, OBB_AS_CATCH, "AS_CATCH" },
    { 0, OBB_AS_CAUGHT, "AS_CAUGHT" },
    { 0, OBB_AS_COLLISION, "AS_COLLISION" },
    { 0, OBB_AS_CPR, "AS_CPR" },
    { 0, OBB_AS_CRACKLE, "AS_CRACKLE" },
    { 0, OBB_AS_CREATED, "AS_CREATED" },
    { 0, OBB_AS_DELIVERED, "AS_DELIVERED" },
    { 0, OBB_AS_DELIVERY, "AS_DELIVERY" },
    { 0, OBB_AS_DEPERCH, "AS_DEPERCH" },
    { 0, OBB_AS_DOGDGE, "AS_DOGDGE" },
    { 0, OBB_AS_DOWN, "AS_DOWN" },
    { 0, OBB_AS_DROP, "AS_DROP" },
    { 0, OBB_AS_EAT, "AS_EAT" },
    { 0, OBB_AS_ENTER, "AS_ENTER" },
    { 0, OBB_AS_EXPLODE, "AS_EXPLODE" },
    { 0, OBB_AS_FROZEN, "AS_FROZEN" },
    { 0, OBB_AS_HAPPY, "AS_HAPPY" },
    { 0, OBB_AS_HIT1, "AS_HIT1" },
    { 0, OBB_AS_HIT2, "AS_HIT2" },
    { 0, OBB_AS_HIT3, "AS_HIT3" },
    { 0, OBB_AS_HIT4, "AS_HIT4" },
    { 0, OBB_AS_IDLE, "AS_IDLE" },
    { 0, OBB_AS_IDLE2, "AS_IDLE2" },
    { 0, OBB_AS_JERKED, "AS_JERKED" },
    { 0, OBB_AS_KO, "AS_KO" },
    { 0, OBB_AS_LAUNCHED, "AS_LAUNCHED" },
    { 0, OBB_AS_LIFT, "AS_LIFT" },
    { 0, OBB_AS_LIGHTNING, "AS_LIGHTNING" },
    { 0, OBB_AS_LOWER, "AS_LOWER" },
    { 0, OBB_AS_MOVE, "AS_MOVE" },
    { 0, OBB_AS_MOVE2, "AS_MOVE2" },
    { 0, OBB_AS_MOVE3, "AS_MOVE3" },
    { 0, OBB_AS_OCC, "AS_OCC" },
    { 0, OBB_AS_OCC2, "AS_OCC2" },
    { 0, OBB_AS_ON, "AS_ON" },
    { 0, OBB_AS_PARTICLE, "AS_PARTICLE" },
    { 0, OBB_AS_POUNCE, "AS_POUNCE" },
    { 0, OBB_AS_PERFECT, "AS_PERFECT" },
    { 0, OBB_AS_PREATT, "AS_PREATT" },
    { 0, OBB_AS_PREMOVE, "AS_PREMOVE" },
    { 0, OBB_AS_PRESHOOT, "AS_PRESHOOT" },
    { 0, OBB_AS_RESET, "AS_RESET" },
    { 0, OBB_AS_RETREAT, "AS_RETREAT" },
    { 0, OBB_AS_RISE, "AS_RISE" },
    { 0, OBB_AS_RIVAL, "AS_RIVAL" },
    { 0, OBB_AS_ROTATE, "AS_ROTATE" },
    { 0, OBB_AS_RUNSHOOT, "AS_RUNSHOOT" },
    { 0, OBB_AS_SHOOT, "AS_SHOOT" },
    { 0, OBB_AS_SHOOT2, "AS_SHOOT2" },
    { 0, OBB_AS_SIREN, "AS_SIREN" },
    { 0, OBB_AS_STALK, "AS_STALK" },
    { 0, OBB_AS_STOP, "AS_STOP" },
    { 0, OBB_AS_SURPRISED, "AS_SURPRISED" },
    { 0, OBB_AS_SURPRISED2, "AS_SURPRISED2" },
    { 0, OBB_AS_UP, "AS_UP" },
    { 0, OBB_AS_VICTORY, "AS_VICTORY" },
    { 0, OBB_AS_YELL, "AS_YELL" },
    { 0, OBB_AS_SITPED, "AS_SITPED" },
    { 0, OBB_AS_UPHILPED, "AS_UPHILPED" },
    { 0, OBB_AS_STANDPED, "AS_STANDPED" },
    { 0, OBB_AS_SKIDLEFT, "AS_SKIDLEFT" },
    { 0, OBB_AS_SKDLFPOP, "AS_SKDLFPOP" },
    { 0, OBB_AS_SKIDRT, "AS_SKIDRT" },
    { 0, OBB_AS_SKDRTPOP, "AS_SKDRTPOP" },
    { 0, OBB_AS_SMBNYHOP, "AS_SMBNYHOP" },
    { 0, OBB_AS_SMBNFALL, "AS_SMBNFALL" },
    { 0, OBB_AS_SMBNLAND, "AS_SMBNLAND" },
    { 0, OBB_AS_SITCOAST, "AS_SITCOAST" },
    { 0, OBB_AS_STNDCOST, "AS_STNDCOST" },
    { 0, OBB_AS_WHEELPOP, "AS_WHEELPOP" },
    { 0, OBB_AS_WHEELRID, "AS_WHEELRID" },
    { 0, OBB_AS_WHEELDWN, "AS_WHEELDWN" },
    { 0, OBB_AS_BGBNYHOP, "AS_BGBNYHOP" },
    { 0, OBB_AS_BGBNFALL, "AS_BGBNFALL" },
    { 0, OBB_AS_BGBNLAND, "AS_BGBNLAND" },
    { 0, OBB_AS_R1THRW, "AS_R1THRW" },
    { 0, OBB_AS_R1WINDUP, "AS_R1WINDUP" },
    { 0, OBB_AS_R1LOOP, "AS_R1LOOP" },
    { 0, OBB_AS_R1PWTHRW, "AS_R1PWTHRW" },
    { 0, OBB_AS_R2THRW, "AS_R2THRW" },
    { 0, OBB_AS_R2WINDUP, "AS_R2WINDUP" },
    { 0, OBB_AS_R2LOOP, "AS_R2LOOP" },
    { 0, OBB_AS_R2PWTHRW, "AS_R2PWTHRW" },
    { 0, OBB_AS_THR1UPRR, "AS_THR1UPRR" },
    { 0, OBB_AS_THR2UPRR, "AS_THR2UPRR" },
    { 0, OBB_AS_TURBO, "AS_TURBO" },
    { 0, OBB_AS_HOLDBRK, "AS_HOLDBRK" },
    { 0, OBB_AS_STOPR, "AS_STOPR" },
    { 0, OBB_AS_STOPTRNR, "AS_STOPTRNR" },
    { 0, OBB_AS_STOPL, "AS_STOPL" },
    { 0, OBB_AS_STOPTRNL, "AS_STOPTRNL" },
    { 0, OBB_AS_BCKFLP1, "AS_BCKFLP1" },
    { 0, OBB_AS_BCKFLP2, "AS_BCKFLP2" },
    { 0, OBB_AS_BCKFLP3, "AS_BCKFLP3" },
    { 0, OBB_AS_TBLTOP1, "AS_TBLTOP1" },
    { 0, OBB_AS_TBLTOP2, "AS_TBLTOP2" },
    { 0, OBB_AS_TBLTOP3, "AS_TBLTOP3" },
    { 0, OBB_AS_HNDSTND1, "AS_HNDSTND1" },
    { 0, OBB_AS_HNDSTND2, "AS_HNDSTND2" },
    { 0, OBB_AS_HNDSTND3, "AS_HNDSTND3" },
    { 0, OBB_AS_TAILWHP1, "AS_TAILWHP1" },
    { 0, OBB_AS_TAILWHP2, "AS_TAILWHP2" },
    { 0, OBB_AS_TAILWHP3, "AS_TAILWHP3" },
    { 0, OBB_AS_TRBOPDL, "AS_TRBOPDL" },
    { 0, OBB_AS_TRBOCOST, "AS_TRBOCOST" },
    { 0, OBB_AS_LANDFRNT, "AS_LANDFRNT" },
    { 0, OBB_AS_LANDBACK, "AS_LANDBACK" },
    { 0, OBB_AS_CRSHFRNT, "AS_CRSHFRNT" },
    { 0, OBB_AS_STUNCRSF, "AS_STUNCRSF" },
    { 0, OBB_AS_CRSHBACK, "AS_CRSHBACK" },
    { 0, OBB_AS_STUNCRSB, "AS_STUNCRSB" },
    { 0, OBB_AS_CRSHLEFT, "AS_CRSHLEFT" },
    { 0, OBB_AS_STUNCRSL, "AS_STUNCRSL" },
    { 0, OBB_AS_CRSHRGHT, "AS_CRSHRGHT" },
    { 0, OBB_AS_STUNCRSR, "AS_STUNCRSR" },
    { 0, OBB_AS_L1THRW, "AS_L1THRW" },
    { 0, OBB_AS_L1WINDUP, "AS_L1WINDUP" },
    { 0, OBB_AS_L1LOOP, "AS_L1LOOP" },
    { 0, OBB_AS_L1PWTHRW, "AS_L1PWTHRW" },
    { 0, OBB_AS_WOBBLE, "AS_WOBBLE" },
    { 0, OBB_AS_BRAKE, "AS_BRAKE" },
    { 0, OBB_AS_WOBLL2, "AS_WOBLL2" },
    { 0, OBB_AS_WOBLR2, "AS_WOBLR2" },
    { 0, OBB_AS_VIC1, "AS_VIC1" },
    { 0, OBB_AS_VIC1LP, "AS_VIC1LP" },
    { 0, OBB_AS_VIC2, "AS_VIC2" },
    { 0, OBB_AS_VIC2LP, "AS_VIC2LP" },
    { 0, OBB_MS_Stationary, "MS_Stationary" },
    { 0, OBB_MS_Rotating, "MS_Rotating" },
    { 0, OBB_MS_Aiming, "MS_Aiming" },
    { 0, OBB_MS_Attached, "MS_Attached" },
    { 0, OBB_MS_Animation, "MS_Animation" },
    { 0, OBB_MS_Circling, "MS_Circling" },
    { 0, OBB_MS_StrictPath, "MS_StrictPath" },
    { 0, OBB_MS_FlexiblePath, "MS_FlexiblePath" },
    { 0, OBB_MS_Wander, "MS_Wander" },
    { 0, OBB_MS_Flee, "MS_Flee" },
    { 0, OBB_MS_Chase, "MS_Chase" },
    { 0, OBB_MS_ChaseDumb, "MS_ChaseDumb" },
    { 0, OBB_MS_Homing, "MS_Homing" },
    { 0, OBB_MS_Slide, "MS_Slide" },
    { 0, OBB_MS_Goto, "MS_Goto" },
    { 0, OBB_MS_Flying, "MS_Flying" },
    { 0, OBB_MS_Forward, "MS_Forward" },
    { 0, OBB_MS_Falling, "MS_Falling" },
    { 0, OBB_MS_Driving, "MS_Driving" },
    { 0, OBB_MS_Rising, "MS_Rising" },
    { 0, OBB_MS_StrippedVel, "MS_StrippedVel" },
    { 0, OBB_MS_Riding, "MS_Riding" },
    { 0, OBB_MS_Airborn, "MS_Airborn" },
    { 0, OBB_MS_Wheelie, "MS_Wheelie" },
    { 0, OBB_MS_Skidding, "MS_Skidding" },
    { 0, OBB_MS_Wobbling, "MS_Wobbling" },
    { 0, OBB_MS_Crashing, "MS_Crashing" },
    { 0, OBB_MS_Smashing, "MS_Smashing" },
    { 0, OBB_EV_None, "EV_None" },
    { 0, OBB_EV_HitPaper, "EV_HitPaper" },
    { 0, OBB_EV_HitPPaper, "EV_HitPPaper" },
    { 0, OBB_EV_HitFriend, "EV_HitFriend" },
    { 0, OBB_EV_HitEnemy, "EV_HitEnemy" },
    { 0, OBB_EV_Bump, "EV_Bump" },
    { 0, OBB_EV_Hit, "EV_Hit" },
    { 0, OBB_EV_Slam, "EV_Slam" },
    { 0, OBB_EV_Smash, "EV_Smash" },
    { 0, OBB_EV_Active, "EV_Active" },
    { 0, OBB_EV_NotActive, "EV_NotActive" },
    { 0, OBB_EV_Timer, "EV_Timer" },
    { 0, OBB_EV_Near, "EV_Near" },
    { 0, OBB_EV_AnimOver, "EV_AnimOver" },
    { 0, OBB_EV_AnimLooped, "EV_AnimLooped" },
    { 0, OBB_EV_LevelOver, "EV_LevelOver" },
    { 0, OBB_EV_Unpause, "EV_Unpause" },
    { 0, OBB_EV_EnterRegion, "EV_EnterRegion" },
    { 0, OBB_EV_LeaveRegion, "EV_LeaveRegion" },
    { 0, OBB_EV_AnimFrame, "EV_AnimFrame" },
    { 0, OBB_EV_Register1, "EV_Register1" },
    { 0, OBB_EV_Register2, "EV_Register2" },
    { 0, OBB_EV_PathComplete, "EV_PathComplete" },
    { 0, OBB_EV_PathLoop, "EV_PathLoop" },
    { 0, OBB_EV_PathNode0, "EV_PathNode0" },
    { 0, OBB_EV_PathNode1, "EV_PathNode1" },
    { 0, OBB_EV_PathNode2, "EV_PathNode2" },
    { 0, OBB_EV_PathNode3, "EV_PathNode3" },
    { 0, OBB_EV_PathNode4, "EV_PathNode4" },
    { 0, OBB_EV_PathNode5, "EV_PathNode5" },
    { 0, OBB_EV_PathNode6, "EV_PathNode6" },
    { 0, OBB_EV_PathNode7, "EV_PathNode7" },
    { 0, OBB_EV_Delivery, "EV_Delivery" },
    { 0, OBB_EV_Perfect, "EV_Perfect" },
    { 0, OBB_EV_Damage, "EV_Damage" },
    { 0, OBB_EV_InitBehavior, "EV_InitBehavior" },
    { 0, OBB_EV_ExitBehavior, "EV_ExitBehavior" },
    { 0, OBB_EV_Stunt, "EV_Stunt" },
    { 0, OBB_EV_BigStunt, "EV_BigStunt" },
    { 0, OBB_EV_Happy, "EV_Happy" },
    { 0, OBB_EV_Neutral, "EV_Neutral" },
    { 0, OBB_EV_Unhappy, "EV_Unhappy" },
    { 0, OBB_EV_Created, "EV_Created" },
    { 0, OBB_EV_Timer0, "EV_Timer0" },
    { 0, OBB_EV_Timer1, "EV_Timer1" },
    { 0, OBB_EV_Timer2, "EV_Timer2" },
    { 0, OBB_EV_Timer3, "EV_Timer3" },
    { 0, OBB_EV_Timer4, "EV_Timer4" },
    { 0, OBB_EV_Timer5, "EV_Timer5" },
    { 0, OBB_EV_Timer6, "EV_Timer6" },
    { 0, OBB_EV_Timer7, "EV_Timer7" },
    { 0, OBB_EV_T0, "EV_T0" },
    { 0, OBB_EV_T1, "EV_T1" },
    { 0, OBB_EV_T2, "EV_T2" },
    { 0, OBB_EV_T3, "EV_T3" },
    { 0, OBB_EV_T4, "EV_T4" },
    { 0, OBB_EV_T5, "EV_T5" },
    { 0, OBB_EV_T6, "EV_T6" },
    { 0, OBB_EV_T7, "EV_T7" },
    { 0, OBB_EV_Send0, "EV_Send0" },
    { 0, OBB_EV_Send1, "EV_Send1" },
    { 0, OBB_EV_Send2, "EV_Send2" },
    { 0, OBB_EV_Send3, "EV_Send3" },
    { 0, OBB_EV_Send4, "EV_Send4" },
    { 0, OBB_EV_Send5, "EV_Send5" },
    { 0, OBB_EV_Send6, "EV_Send6" },
    { 0, OBB_EV_Send7, "EV_Send7" },
    { 0, OBB_EV_Accelerate, "EV_Accelerate" },
    { 0, OBB_EV_NoAccelerate, "EV_NoAccelerate" },
    { 0, OBB_EV_Brake, "EV_Brake" },
    { 0, OBB_EV_NoBrake, "EV_NoBrake" },
    { 0, OBB_EV_TurnLeft, "EV_TurnLeft" },
    { 0, OBB_EV_NoTurnLeft, "EV_NoTurnLeft" },
    { 0, OBB_EV_TurnRight, "EV_TurnRight" },
    { 0, OBB_EV_NoTurnRight, "EV_NoTurnRight" },
    { 0, OBB_EV_SkidTurnLeft, "EV_SkidTurnLeft" },
    { 0, OBB_EV_NoSkidTurnLeft, "EV_NoSkidTurnLeft" },
    { 0, OBB_EV_SkidTurnRight, "EV_SkidTurnRight" },
    { 0, OBB_EV_NoSkidTurnRight, "EV_NoSkidTurnRight" },
    { 0, OBB_EV_BunnyHopWindup, "EV_BunnyHopWindup" },
    { 0, OBB_EV_ShortBunnyHop, "EV_ShortBunnyHop" },
    { 0, OBB_EV_FullBunnyHop, "EV_FullBunnyHop" },
    { 0, OBB_EV_LeanForward, "EV_LeanForward" },
    { 0, OBB_EV_NoLeanForward, "EV_NoLeanForward" },
    { 0, OBB_EV_LeanBackward, "EV_LeanBackward" },
    { 0, OBB_EV_NoLeanBackward, "EV_NoLeanBackward" },
    { 0, OBB_EV_Wheelie, "EV_Wheelie" },
    { 0, OBB_EV_PowerupWindup, "EV_PowerupWindup" },
    { 0, OBB_EV_ActivatePowerup, "EV_ActivatePowerup" },
    { 0, OBB_EV_ThrowPaperLeftWindup, "EV_ThrowPaperLeftWindup" },
    { 0, OBB_EV_ThrowPaperLeft, "EV_ThrowPaperLeft" },
    { 0, OBB_EV_ThrowPowerPaperLeft, "EV_ThrowPowerPaperLeft" },
    { 0, OBB_EV_ThrowPaperRightWindup, "EV_ThrowPaperRightWindup" },
    { 0, OBB_EV_ThrowPaperRight, "EV_ThrowPaperRight" },
    { 0, OBB_EV_ThrowPowerPaperRight, "EV_ThrowPowerPaperRight" },
    { 0, OBB_EV_Pose1, "EV_Pose1" },
    { 0, OBB_EV_NoPose1, "EV_NoPose1" },
    { 0, OBB_EV_Pose2, "EV_Pose2" },
    { 0, OBB_EV_NoPose2, "EV_NoPose2" },
    { 0, OBB_EV_Pose3, "EV_Pose3" },
    { 0, OBB_EV_NoPose3, "EV_NoPose3" },
    { 0, OBB_EV_Pose4, "EV_Pose4" },
    { 0, OBB_EV_NoPose4, "EV_NoPose4" },
    { 0, OBB_EV_Launched, "EV_Launched" },
    { 0, OBB_EV_LandHard, "EV_LandHard" },
    { 0, OBB_EV_LandSoft, "EV_LandSoft" },
    { 0, OBB_EV_LandFront, "EV_LandFront" },
    { 0, OBB_EV_LandBack, "EV_LandBack" },
    { 0, OBB_EV_Stand, "EV_Stand" },
    { 0, OBB_EV_Sit, "EV_Sit" },
};

u32 gObbKeywordIndex[27] = { 0 };

// The name of the keyword with value `value` that starts with `name`, NULL if none.
const char* Obb_FindKeywordName(s32 value, const char* name) {
    for (u32 i = 0; i < 0x21C; i++) {
        if (gObbKeywords[i].value == value) {
            s32 len = strlen(name);
            if (strncmp(name, gObbKeywords[i].name, len) == 0) {
                return gObbKeywords[i].name;
            }
        }
    }
    return NULL;
}

char* ObbParser::getExtension() {
    return ".OBB";
}

ObbParser::ObbParser() {
    alphaIndex = gObbKeywordIndex;
    entries = gObbKeywords;
    count = 0x21C;
    readyFlag = &gObbKeywordsReady;
    prepare();
}

void* func_800C6338(void* p) {
    return p;
}

void* func_800C6330(void* p) {
    return p;
}

void* func_800C6328(void* p) {
    return p;
}

void* func_800C6320(void* p) {
    return p;
}

void* func_800C6318(void* p) {
    return p;
}

// Reads the next token as a string (a virtual call: the parser is reached through a pointer).
static inline u8* nextString(GolFileParser* parser) {
    parser->nextToken();
    return parser->stringValue;
}

static inline void setGlobal(Path* path, s32 global) {
    path->global = global;
}

static inline void setType(Path* path, s32 type) {
    path->type = type;
}

static inline void markEffectUsed(EffectDatabase* db, const char* name) {
    db->findByName(name)->unk4 = 1;
}

// The statement form ends the compiler's common-subexpression block after the call: the next
// call takes the parser's address anew.
#define EXPECT_TOKEN(token) do { parser.expectToken(token); } while (0)

// Loads `<name>.OBB` into obj: Variables (keyword token and initial value each), Expressions and
// TriggerScripts compiled by Obb_CompileScript, Regions, Effects to keep loaded, Timers, Groups,
// Paths, BehaviorStates and MotionStates (motion state tokens). An object without variables gets
// VAR_ATTITUDE = 50 and VAR_SUBSCRIBING = 0.
void Obb_Load(ObjectBehavior* obj, const char* name) {
    char path[0x18];
    u32 token;

    obj->setName(name);
    obj->makeVariableSet();
    GolBinParser parser;
    Name8_MakeFileName(path, name, "OBB");
    parser.selectDriver(path);
    while ((token = parser.nextToken()) != 0) {
        switch (token) {
            case OBB_Regions: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                Region* region = NULL;
                obj->regionCount = count;
                if (count != 0) {
                    obj->allocRegions(count);
                    region = obj->regions;
                }
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Radius:
                                region->radius = parser.readFloat();
                                break;
                            case OBB_Position: {
                                Vec3f pos;
                                pos.x = parser.readFloat();
                                pos.y = parser.readFloat();
                                pos.z = parser.readFloat();
                                region->setWorldPos(&pos);
                                break;
                            }
                            case OBB_Global:
                                region->setAttached(0);
                                break;
                            case OBB_Local:
                                region->setAttached(1);
                                break;
                        }
                    }
                    region++;
                }
                break;
            }
            case OBB_Effects: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                obj->effectCount = count;
                obj->effectNames = (char(*)[8]) new char[count * 8];
                EffectDatabase* db = gEffectDatabase;
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        if (token == OBB_Name) {
                            Name8_Copy(obj->effectNames[i], (char*)nextString(&parser));
                            markEffectUsed(db, obj->effectNames[i]);
                        }
                    }
                }
                break;
            }
            case OBB_Timers: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocTimers(count);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Time:
                                obj->timers[i].time = parser.readInt() * 0x21;
                                break;
                            case OBB_EVENT:
                                obj->timers[i].kind = parser.nextToken();
                                break;
                            case OBB_LoopTime:
                                obj->timers[i].period = parser.readInt() * 0x21;
                                break;
                            case OBB_LoopCount:
                                obj->timers[i].repeat = parser.readInt();
                                break;
                        }
                    }
                }
                break;
            }
            case OBB_Groups: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocGroups(count);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_G:
                                obj->groups[i].index = parser.readInt();
                                break;
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Class: {
                                char groupName[8];
                                Name8_Copy(groupName, (char*)nextString(&parser));
                                obj->groups[i].setName(groupName);
                                break;
                            }
                            case OBB_IDs: {
                                parser.expectToken(TOKEN_OPEN_BRACKET);
                                u32 n = parser.readInt();
                                parser.expectToken(TOKEN_CLOSE_BRACKET);
                                obj->groups[i].alloc(n);
                                for (u32 j = 0; j < n; j++) {
                                    u8 id = parser.readInt();
                                    obj->groups[i].data[j] = id;
                                }
                                break;
                            }
                        }
                    }
                }
                break;
            }
            case OBB_Paths: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                obj->allocPaths(count);
                Path* path = obj->paths;
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    while ((token = parser.nextToken()) != TOKEN_CLOSE_BRACE) {
                        switch (token) {
                            case OBB_Name:
                                nextString(&parser);
                                break;
                            case OBB_Global:
                                setGlobal(path, 1);
                                break;
                            case OBB_Local:
                                setGlobal(path, 0);
                                break;
                            case OBB_Fixed:
                                setType(path, 1);
                                break;
                            case OBB_Spline:
                                setType(path, 2);
                                break;
                            case OBB_Loose:
                                setType(path, 3);
                                break;
                        }
                    }
                    path++;
                }
                break;
            }
            case OBB_Variables: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocVariables(count);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                if (obj->varCount != 0) {
                    obj->varIds->alloc(count);
                } else {
                    obj->varValues = NULL;
                }
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    token = parser.nextToken();
                    obj->varNames[i] = (s32)Obb_FindKeywordName(token, "VAR_");
                    ByteSet_SetAt(obj->varIds, token, i);
                    obj->varValues[i] = parser.readInt();
                }
                break;
            }
            case OBB_MotionStates: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                obj->allocMotionStates(count);
                u8* states = obj->motionStates;
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    u8 state = parser.nextToken();
                    *states++ = state;
                }
                break;
            }
            case OBB_BehaviorStates: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocBehaviorStates(count);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    EXPECT_TOKEN(TOKEN_OPEN_BRACE);
                    EXPECT_TOKEN(OBB_MotionState);
                    s32 id = parser.readInt();
                    parser.expectToken(OBB_AnimationState);
                    obj->behaviors[i].set(id, parser.nextToken());
                    parser.expectToken(TOKEN_CLOSE_BRACE);
                }
                break;
            }
            case OBB_Expressions: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                obj->allocExpressions(count);
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsB[i], &parser);
                }
                break;
            }
            case OBB_TriggerScripts: {
                EXPECT_TOKEN(TOKEN_OPEN_BRACKET);
                u32 count = parser.readInt();
                parser.expectToken(TOKEN_CLOSE_BRACKET);
                obj->allocTriggerScripts(count);
                if (count == 0) {
                    obj->scriptsA = NULL;
                }
                parser.expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < count; i++) {
                    Obb_CompileScript(&obj->scriptsA[i], &parser);
                }
                break;
            }
            case 0x2E:
            case OBB_MotionState:
            case OBB_AnimationState:
                continue;
            default:
                continue;
        }
        parser.expectToken(TOKEN_CLOSE_BRACE);
    }
    parser.close();
    if (obj->varCount == 0) {
        obj->allocVariables(2);
        obj->varIds->alloc(2);
        obj->varNames[0] = (s32) "VAR_ATTITUDE";
        ByteSet_SetAt(obj->varIds, OBB_VAR_ATTITUDE, 0);
        obj->varValues[0] = 0x32;
        obj->varNames[1] = (s32) "VAR_SUBSCRIBING";
        ByteSet_SetAt(obj->varIds, OBB_VAR_SUBSCRIBING, 1);
        obj->varValues[1] = 0;
    }
}

// Compiles a script block `{ Length size ... }` into obj's byte code: G and R set its group and
// region, EVENT its event token; Repeat emits an opcode and an int; BYTE an opcode, `[n]` and n
// operand bytes (S an inline string, EVENT a token, the tags B E V I T F G P R an int).
void Obb_CompileScript(CompiledScript* obj, GolFileParser* parser) {
    u8* code = NULL;
    u32 pos = 0;
    parser->expectToken(TOKEN_OPEN_BRACE);
    parser->expectToken(OBB_Length);
    u32 size = parser->readInt();
    obj->allocCode(size);
    u8* str = parser->stringValue;
    if (size != 0) {
        code = obj->code;
    }
    u32 token;
    while (pos < size) {
        token = parser->nextToken();
        switch (token) {
            case OBB_R:
                obj->region = parser->readInt();
                break;
            case OBB_G:
                obj->group = parser->readInt();
                break;
            case OBB_EVENT:
                obj->event = (u8)parser->nextToken();
                break;
            case OBB_Repeat:
                code[pos++] = token;
                code[pos++] = parser->readInt();
                break;
            case OBB_BYTE: {
                code[pos++] = token;
                parser->expectToken(TOKEN_OPEN_BRACKET);
                s32 v = parser->readInt();
                u32 n = (u8)v;
                code[pos++] = v;
                parser->expectToken(TOKEN_CLOSE_BRACKET);
                parser->expectToken(TOKEN_OPEN_BRACE);
                for (u32 i = 0; i < n; i++) {
                    token = parser->nextToken();
                    code[pos++] = token;
                    switch (token) {
                        case OBB_B:
                        case OBB_E:
                        case OBB_V:
                        case OBB_I:
                        case OBB_T:
                        case OBB_F:
                        case OBB_G:
                        case OBB_P:
                        case OBB_R:
                            code[pos++] = parser->readInt();
                            i++;
                            break;
                        case OBB_EVENT:
                            i++;
                            code[pos++] = parser->nextToken();
                            break;
                        case OBB_S: {
                            parser->nextToken();
                            u32 len = strlen((char*)str);
                            memcpy(&code[pos], str, len + 1);
                            pos += len + 1;
                            i += len + 1;
                            break;
                        }
                    }
                }
                parser->expectToken(TOKEN_CLOSE_BRACE);
                break;
            }
        }
    }
    parser->expectToken(TOKEN_CLOSE_BRACE);
}
