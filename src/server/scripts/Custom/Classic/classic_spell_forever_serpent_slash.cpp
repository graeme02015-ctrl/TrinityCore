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

// Forever custom spell 1500020 "Serpent Slash" (hunter, cloned from Whirlwind 1680 with the spell editor).
// Every enemy the slash actually hits also gets the hunter's highest known rank of Serpent Sting.
//
// The sting is applied as an aura (AddAura) instead of being cast, because a real Serpent Sting cast would fail
// its minimum range and facing checks on targets standing in melee range around the hunter. Immunities still apply.
// If the hunter knows no rank of Serpent Sting, nothing extra happens.
//
// Needs the world DB row in World_SerpentSlash_Script.sql (spell_script_names).

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"

enum ForeverSerpentSlash : uint32
{
    SPELL_FOREVER_SERPENT_STING_RANK_1 = 1978
};

// 1500020 - Serpent Slash
class spell_forever_serpent_slash : public SpellScript
{
    bool Validate(SpellInfo const* /*spellInfo*/) override
    {
        return ValidateSpellInfo({ SPELL_FOREVER_SERPENT_STING_RANK_1 });
    }

    void HandleHit(SpellEffIndex /*effIndex*/)
    {
        Player* caster = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        Unit* target = GetHitUnit();
        if (!caster || !target || target == caster || !target->IsAlive())
            return;

        // walks the rank chain from rank 1 and returns the character's highest known rank
        uint32 const sting = caster->ResolveSupersededRank(SPELL_FOREVER_SERPENT_STING_RANK_1);
        if (!sting || !caster->HasActiveSpell(sting))
            return;

        caster->AddAura(sting, target);
    }

    void Register() override
    {
        // effect 0 = NORMALIZED_WEAPON_DMG; runs once per enemy actually hit (misses and dodges are skipped)
        OnEffectHitTarget += SpellEffectFn(spell_forever_serpent_slash::HandleHit, EFFECT_0, SPELL_EFFECT_NORMALIZED_WEAPON_DMG);
    }
};

void AddSC_classic_spell_forever_serpent_slash()
{
    RegisterSpellScript(spell_forever_serpent_slash);
}
