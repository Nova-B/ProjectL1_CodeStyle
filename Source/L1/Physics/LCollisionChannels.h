#pragma once


/**
 * when you modify this, please note that this information can be saved with instances
 * also DefaultEngine.ini [/Script/Engine.CollisionProfile] should match with this list
 **/

// Trace used by weapons, will hit physics assets instead of capsules
#define L_TraceChannel_Weapon						ECC_GameTraceChannel2