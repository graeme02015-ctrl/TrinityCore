/*
 * Forever: retail-style open-world scaling (world DB table `forever_world_scaling`).
 *
 * A creature spawned in a listed area (or any child area of it) keeps its own level as a floor and scales up to the
 * area's max_level for each player who fights it: a level 5 boar is level 5 to a level 3 player and level 40 to a level 40
 * player. Its health pool stays at its own level; damage both ways is scaled per player (Creature::Get*MultiplierForTarget),
 * as retail does it. Quests whose zone (QuestSortID) is listed with scale_quests = 1 work the same way: their own level is
 * the floor, the player's level (up to max_level) is the quest level, for XP, money and the grey check.
 * Dungeons, raids and battlegrounds are never scaled.
 *
 * Switch: Forever.WorldScaling.Enable (worldserver.conf, default 1). The table is read once, at the first spawn.
 */

#ifndef FOREVER_WORLD_SCALING_H
#define FOREVER_WORLD_SCALING_H

#include "Define.h"
#include <unordered_map>

class Creature;
class Quest;

struct ForeverWorldScalingArea
{
    uint32 AreaId = 0;
    uint8 MaxLevel = 60;
    int32 ContentTuningId = 0;
    bool ScaleQuests = true;
};

namespace ForeverWorldScaling
{
    // The listed area that holds this area (itself or the nearest parent), nullptr when none or the feature is off
    TC_GAME_API ForeverWorldScalingArea const* FindArea(uint32 areaId);

    // The scaling entry for a quest (by its zone, QuestSortID > 0) when quests scale there, otherwise nullptr
    TC_GAME_API ForeverWorldScalingArea const* FindForQuest(Quest const* quest);
}

#endif
