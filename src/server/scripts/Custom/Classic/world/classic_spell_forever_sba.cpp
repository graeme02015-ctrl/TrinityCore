/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Forever single button (ForeverSingleButton.h): ".sba" casts the next rotation spell at the selected unit, so a macro whose
// only line is ".sba" works as the button without the client knowing spell 1500000, 1500001 or 1500002. ".sba debug" also names the picked spell.

#include "Chat.h"
#include "ChatCommand.h"
#include "ChatPackets.h"
#include "ForeverSingleButton.h"
#include "Player.h"
#include "RBAC.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "World.h"
#include "WorldSession.h"
#include <map>
#include <string>

using namespace Trinity::ChatCommands;

class classic_forever_sba_commandscript : public CommandScript
{
public:
    classic_forever_sba_commandscript() : CommandScript("classic_forever_sba_commandscript") { }

    std::span<ChatCommandBuilder const> GetCommands() const override
    {
        static ChatCommandTable commandTable =
        {
            { "sba", HandleSingleButtonCommand, rbac::RBAC_PERM_COMMAND_CAST, Console::No },
        };
        return commandTable;
    }

    static bool HandleSingleButtonCommand(ChatHandler* handler, Optional<std::string_view> mode, Optional<std::string_view> mode2)
    {
        Player* player = handler->GetPlayer();
        bool const debug = (mode && *mode == "debug") || (mode2 && *mode2 == "debug");
        // ".sba fury" forces the Fury warrior list (plain ".sba" goes by the warrior's talents: Protection list or Fury list)
        bool const fury = (mode && *mode == "fury") || (mode2 && *mode2 == "fury");

        if (ForeverSingleButton::Channeling(player))
            return true;

        Unit* target = player->GetSelectedUnit();
        if (!target)
        {
            if (debug)
                handler->SendSysMessage("Single button: no unit selected.");
            return true;
        }

        uint32 const picked = ForeverSingleButton::Pick(player, target, fury ? ForeverSingleButton::FuryWarriorSpellId : 0);
        SpellInfo const* spellInfo = picked ? sSpellMgr->GetSpellInfo(picked, DIFFICULTY_NONE) : nullptr;
        if (!spellInfo)
        {
            if (debug)
                handler->SendSysMessage("Single button: nothing on this class's list is usable now.");
            return true;
        }

        ForeverSingleButton::BeforeCast(player, spellInfo, target);
        SpellCastResult const result = ForeverSingleButton::IsGroundSpell(spellInfo)
            ? player->CastSpell(target->GetPosition(), picked)
            : player->CastSpell(target, picked);
        if (debug)
            handler->PSendSysMessage("Single button: %s (%u), cast result %u.", (*spellInfo->SpellName)[handler->GetSessionDbcLocale()], picked, uint32(result));
        return true;
    }
};

// Forever single button icon: a few times a second, for every player who knows a button spell, run the same Pick() the button
// press runs and send the result to the ForeverSBAIcon addon as a hidden addon message (prefix "FSBA", text
// "<button>=<spell>;<button>=<spell>;"). The addon draws that spell's icon over the button, so the icon always matches the cast.
// Only sent when the answer changes (and once a second as a keep-alive). Runs from World::Update after the maps have updated.
class classic_forever_sba_icon_worldscript : public WorldScript
{
public:
    classic_forever_sba_icon_worldscript() : WorldScript("classic_forever_sba_icon_worldscript") { }

    void OnUpdate(uint32 diff) override
    {
        _timer += diff;
        if (_timer < UpdateInterval)
            return;
        _timer = 0;
        _keepAlive += UpdateInterval;
        bool const keepAlive = _keepAlive >= KeepAliveInterval;
        if (keepAlive)
            _keepAlive = 0;

        for (auto const& [accountId, session] : sWorld->GetAllSessions())
        {
            Player* player = session ? session->GetPlayer() : nullptr;
            if (!player || !player->IsInWorld())
                continue;

            std::string text;
            for (uint32 button : { ForeverSingleButton::SpellId, ForeverSingleButton::WarriorSpellId, ForeverSingleButton::HunterSpellId,
                                   ForeverSingleButton::MageSpellId, ForeverSingleButton::RogueSpellId, ForeverSingleButton::FuryWarriorSpellId,
                                   ForeverSingleButton::BalanceDruidSpellId, ForeverSingleButton::CatDruidSpellId, ForeverSingleButton::BearDruidSpellId,
                                   ForeverSingleButton::UniversalSpellId })
            {
                if (!player->HasSpell(button))
                    continue;

                uint32 picked = 0;
                Unit* target = player->GetSelectedUnit();
                if (target && target->IsAlive() && !ForeverSingleButton::Channeling(player))
                    picked = ForeverSingleButton::Pick(player, target, button);
                text += std::to_string(button) + "=" + std::to_string(picked) + ";";
            }

            ObjectGuid const guid = player->GetGUID();
            if (text.empty())
            {
                _lastSent.erase(guid);
                continue;
            }

            std::string& last = _lastSent[guid];
            if (text == last && !keepAlive)
                continue;
            last = text;

            WorldPackets::Chat::Chat packet;
            packet.Initialize(CHAT_MSG_WHISPER, LANG_ADDON, player, player, text, 0, "", DEFAULT_LOCALE, "FSBA");
            player->SendDirectMessage(packet.Write());
        }
    }

private:
    static constexpr uint32 UpdateInterval = 200;
    static constexpr uint32 KeepAliveInterval = 1000;
    uint32 _timer = 0;
    uint32 _keepAlive = 0;
    std::map<ObjectGuid, std::string> _lastSent;
};

void AddSC_classic_spell_forever_sba()
{
    new classic_forever_sba_commandscript();
    new classic_forever_sba_icon_worldscript();
}
