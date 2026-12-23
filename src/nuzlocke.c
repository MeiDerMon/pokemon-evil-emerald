#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_util.h"
#include "daycare.h"
#include "event_data.h"
#include "nuzlocke.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"

// Tracks how the player keeps to the Nuzlocke rules. This runs from New Game on, even while FLAG_NUZLOCKE is off,
// because the NPC in Oldale Town checks the run so far before he activates the mode. It never changes gameplay.
// A location is a map section, the same unit as the met location of a caught Pokémon.

// Whether the current wild battle is one in which the rules allow a catch.
static EWRAM_DATA bool8 sIsEncounterOpen = FALSE;

static bool32 IsTrackedBattle(void)
{
    return !HasAnyBattleFlags(BATTLE_TYPE_LINK
                            | BATTLE_TYPE_RECORDED
                            | BATTLE_TYPE_RECORDED_LINK
                            | BATTLE_TYPE_FIRST_BATTLE // The rules start with the first Poké Balls
                            | BATTLE_TYPE_CATCH_TUTORIAL
                            | BATTLE_TYPE_EREADER_TRAINER
                            | BATTLE_TYPE_TRAINER_HILL
                            | BATTLE_TYPE_FRONTIER);
}

bool32 IsNuzlockeLocationUsed(u32 mapSec)
{
    return (gSaveBlock1Ptr->nuzlockeUsedLocations[mapSec / 8] >> (mapSec % 8)) & 1;
}

static void SetNuzlockeLocationUsed(u32 mapSec)
{
    gSaveBlock1Ptr->nuzlockeUsedLocations[mapSec / 8] |= 1 << (mapSec % 8);
}

static bool32 HasCaughtEvolutionOf(enum Species species)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);

    if (GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT))
        return TRUE;

    if (evolutions == NULL)
        return FALSE;

    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (HasCaughtEvolutionOf(SanitizeSpeciesId(evolutions[i].targetSpecies)))
            return TRUE;
    }

    return FALSE;
}

bool32 IsNuzlockeDupe(enum Species species)
{
    return HasCaughtEvolutionOf(GetEggSpecies(species));
}

void NuzlockeTrackSentOut(enum BattlerId battler)
{
    if (IsTrackedBattle()
     && GetBattlerTrainer(battler) == B_TRAINER_PLAYER
     && GetMonData(GetBattlerMon(battler), MON_DATA_NUZLOCKE_FAINTED))
        FlagSet(FLAG_NUZLOCKE_BROKEN_FAINT);
}

void NuzlockeTrackFaint(enum BattlerId battler)
{
    bool8 fainted = TRUE;

    if (IsTrackedBattle() && GetBattlerTrainer(battler) == B_TRAINER_PLAYER)
        SetMonData(GetBattlerMon(battler), MON_DATA_NUZLOCKE_FAINTED, &fainted);
}

// Any wild battle uses up its location, however it ends. The dupes and shiny clauses are the exception: the location
// stays open if every wild Pokémon is shiny or of an evolution line the player has caught before.
void NuzlockeTrackBattleStart(void)
{
    u32 mapSec = GetCurrentRegionMapSectionId();

    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
        NuzlockeTrackSentOut(battler);

    if (!IsTrackedBattle() || HasAnyBattleFlags(BATTLE_TYPE_TRAINER))
        return;

    sIsEncounterOpen = !IsNuzlockeLocationUsed(mapSec);
    if (!sIsEncounterOpen)
        return;

    for (enum BattlerId battler = 0; battler < gBattlersCount; battler++)
    {
        struct Pokemon *mon = GetBattlerMon(battler);

        if (!IsOnPlayerSide(battler) && !IsMonShiny(mon) && !IsNuzlockeDupe(GetMonData(mon, MON_DATA_SPECIES)))
        {
            SetNuzlockeLocationUsed(mapSec);
            break;
        }
    }
}

void NuzlockeTrackCatch(struct Pokemon *mon)
{
    if (!IsTrackedBattle() || IsMonShiny(mon))
        return;

    if (sIsEncounterOpen)
        SetNuzlockeLocationUsed(GetCurrentRegionMapSectionId()); // A dupe the player caught anyway
    else
        FlagSet(FLAG_NUZLOCKE_BROKEN_CATCH);
}
