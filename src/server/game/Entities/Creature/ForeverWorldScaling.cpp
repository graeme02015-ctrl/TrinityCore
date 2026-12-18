/*
 * Forever: retail-style open-world scaling, see ForeverWorldScaling.h
 */

#include "ForeverWorldScaling.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "DB2Stores.h"
#include "Log.h"
#include "QuestDef.h"
#include <mutex>

namespace
{
    std::unordered_map<uint32, ForeverWorldScalingArea> s_areas;
    std::once_flag s_loadOnce;

    void LoadOnce()
    {
        if (!sConfigMgr->GetBoolDefault("Forever.WorldScaling.Enable", true))
        {
            TC_LOG_INFO("server.loading", ">> Forever world scaling is off (Forever.WorldScaling.Enable = 0)");
            return;
        }

        QueryResult result = WorldDatabase.Query("SELECT area_id, max_level, content_tuning_id, scale_quests FROM forever_world_scaling");
        if (!result)
        {
            TC_LOG_INFO("server.loading", ">> Loaded 0 Forever world scaling areas (table `forever_world_scaling` empty or missing)");
            return;
        }

        do
        {
            Field* fields = result->Fetch();
            ForeverWorldScalingArea area;
            area.AreaId = fields[0].GetUInt32();
            area.MaxLevel = fields[1].GetUInt8();
            area.ContentTuningId = int32(fields[2].GetUInt32());
            area.ScaleQuests = fields[3].GetUInt8() != 0;

            if (!sAreaTableStore.LookupEntry(area.AreaId))
            {
                TC_LOG_ERROR("sql.sql", "Table `forever_world_scaling` has unknown area {}, skipped", area.AreaId);
                continue;
            }
            if (area.ContentTuningId && !sContentTuningStore.LookupEntry(area.ContentTuningId))
            {
                TC_LOG_ERROR("sql.sql", "Table `forever_world_scaling` area {} has unknown content_tuning_id {}, skipped", area.AreaId, area.ContentTuningId);
                continue;
            }
            if (!area.ContentTuningId)
            {
                TC_LOG_ERROR("sql.sql", "Table `forever_world_scaling` area {} needs a content_tuning_id (the core only scales creatures that have one), skipped", area.AreaId);
                continue;
            }
            if (area.MaxLevel < 1)
                area.MaxLevel = 60;

            s_areas[area.AreaId] = area;
        } while (result->NextRow());

        TC_LOG_INFO("server.loading", ">> Loaded {} Forever world scaling areas", s_areas.size());
    }
}

ForeverWorldScalingArea const* ForeverWorldScaling::FindArea(uint32 areaId)
{
    std::call_once(s_loadOnce, LoadOnce);
    if (s_areas.empty())
        return nullptr;

    // walk up to the zone; the depth guard stops a bad ParentAreaID loop
    for (int depth = 0; areaId && depth < 8; ++depth)
    {
        auto itr = s_areas.find(areaId);
        if (itr != s_areas.end())
            return &itr->second;

        AreaTableEntry const* area = sAreaTableStore.LookupEntry(areaId);
        if (!area)
            break;
        areaId = area->ParentAreaID;
    }
    return nullptr;
}

ForeverWorldScalingArea const* ForeverWorldScaling::FindForQuest(Quest const* quest)
{
    if (!quest || quest->GetZoneOrSort() <= 0)
        return nullptr;

    ForeverWorldScalingArea const* area = FindArea(uint32(quest->GetZoneOrSort()));
    return area && area->ScaleQuests ? area : nullptr;
}
