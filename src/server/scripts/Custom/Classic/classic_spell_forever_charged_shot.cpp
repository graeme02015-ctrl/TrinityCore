// Forever charged Aimed Shot TEST (empower spell). Untested draft, written 2026-11-20.
// Two scripts:
//  1) spell_forever_charged_shot : on the charge (empower) spell. When released, prints the stage reached and casts the
//     hunter's highest known rank of Aimed Shot as a triggered cast, carrying a damage percent (50/75/100).
//  2) spell_forever_charged_shot_damage : on every Aimed Shot rank spell. If the cast carries a percent, scales the hit damage.
//
// BEFORE USE: set FOREVER_CHARGED_SHOT below to your charge spell ID, and add spell_script_names rows (see the .sql file).

#include "Chat.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "WorldSession.h"
#include <any>

static constexpr bool CHARGED_SHOT_DEBUG = true;   // set false once it works

enum ForeverChargedShot : uint32
{
    SPELL_FOREVER_AIMED_SHOT_RANK_1 = 19434
};

// percent of normal Aimed Shot damage per completed stage (index = stages completed - 1)
static constexpr int32 ChargedShotPct[] = { 50, 75, 100 };

struct ChargedShotData
{
    int32 DamagePct;
};

// charge spell: the empower cast on the action bar
class spell_forever_charged_shot : public SpellScript
{
    void OnComplete(int32 completedStages) const
    {
        Player* caster = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        Unit* target = GetExplTargetUnit();
        if (!caster)
            return;
        // an empower spell with self-only effects may have no explicit target, so fall back to the caster's selected target
        if (!target || target == caster)
            target = ObjectAccessor::GetUnit(*caster, caster->GetTarget());

        int32 const stage = std::clamp(completedStages, 1, 3);
        int32 const pct = ChargedShotPct[stage - 1];
        uint32 const aimed = caster->ResolveSupersededRank(SPELL_FOREVER_AIMED_SHOT_RANK_1);

        if (CHARGED_SHOT_DEBUG)
            ChatHandler(caster->GetSession()).PSendSysMessage("Charged Shot: stages completed %d, damage %d%%, Aimed Shot rank %u, target %s",
                completedStages, pct, aimed, target ? target->GetName().c_str() : "none");

        if (!aimed || !target)
            return;

        caster->CastSpell(target, aimed, CastSpellExtraArgs()
            .SetTriggeringSpell(GetSpell())
            .SetTriggerFlags(TRIGGERED_FULL_MASK)   // ignores cast time, cooldown, cost, range/facing checks
            .SetCustomArg(ChargedShotData{ .DamagePct = pct }));
    }

    void Register() override
    {
        OnEmpowerCompleted += SpellOnEmpowerStageCompletedFn(spell_forever_charged_shot::OnComplete);
    }
};

// Aimed Shot (all ranks): scale damage when cast by the charge spell
class spell_forever_charged_shot_damage : public SpellScript
{
    void ScaleDamage(SpellEffIndex /*effIndex*/)
    {
        ChargedShotData const* data = std::any_cast<ChargedShotData>(&GetSpell()->m_customArg);
        if (!data)
            return;   // normal Aimed Shot cast, leave alone
        SetHitDamage(CalculatePct(GetHitDamage(), data->DamagePct));
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_forever_charged_shot_damage::ScaleDamage, EFFECT_FIRST_FOUND, SPELL_EFFECT_ANY);
    }
};

void AddSC_classic_spell_forever_charged_shot()
{
    RegisterSpellScript(spell_forever_charged_shot);
    RegisterSpellScript(spell_forever_charged_shot_damage);
}
