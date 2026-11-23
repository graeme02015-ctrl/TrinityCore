/*
 * Forever: player-wide combo points
 *
 * One switch for the whole change. true: combo points stay on the player and carry to any target (modern style).
 * false: Forever's Classic 1.60 rule (game rule 112), where combo points belong to one target.
 * Warriors are never affected (their combo point is the Overpower window).
 */

#ifndef FOREVER_COMBO_POINTS_H
#define FOREVER_COMBO_POINTS_H

#include "CombatPackets.h"
#include "ObjectAccessor.h"
#include "Player.h"

constexpr bool FOREVER_PLAYER_WIDE_COMBO_POINTS = true;

// Points the combo target field at the player's selection (while the player holds points). The client reads the points on "target"
// from that field, and a field change raises no power event, so an addon would keep showing 0. Hence a combo point power update is
// sent a moment later, after the field update has reached the client (field updates go out at the end of the map tick).
inline void ForeverSyncComboTarget(Player* player)
{
    if (!FOREVER_PLAYER_WIDE_COMBO_POINTS || player->GetClass() == CLASS_WARRIOR || !player->IsInWorld())
        return;

    if (player->GetPower(POWER_COMBO_POINTS) <= 0)
        return;

    ObjectGuid const selection = player->GetTarget();
    if (selection.IsEmpty() || selection == player->GetClassicComboTarget())
        return;

    Unit const* selected = ObjectAccessor::GetUnit(*player, selection);
    if (!selected || selected == player || !selected->IsAlive())
        return;

    player->SetClassicComboTarget(selection);

    player->m_Events.AddEventAtOffset([player]()
    {
        if (!player->IsInWorld())
            return;
        WorldPackets::Combat::PowerUpdate packet;
        packet.Guid = player->GetGUID();
        packet.Powers.emplace_back(player->GetPower(POWER_COMBO_POINTS), uint8(POWER_COMBO_POINTS));
        player->SendDirectMessage(packet.Write());
    }, Milliseconds(150));
}

#endif // FOREVER_COMBO_POINTS_H
