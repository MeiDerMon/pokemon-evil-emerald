#include "global.h"
#include "battle.h"
#include "battle_controllers.h"
#include "battle_script_commands.h"
#include "battle_util.h"
#include "daycare.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "item.h"
#include "item_use.h"
#include "main.h"
#include "mail.h"
#include "new_game.h"
#include "nuzlocke.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save.h"
#include "string_util.h"

// Tracks how the player keeps to the Nuzlocke rules. This runs from New Game on, even while FLAG_NUZLOCKE is off,
// because the NPC in Oldale Town checks the run so far before he activates the mode. The rules are only enforced while
// FLAG_NUZLOCKE is on.
// A location is a map section, the same unit as the met location of a caught Pokémon.

// Whether the current wild battle is one in which the rules allow a catch.
static EWRAM_DATA bool8 sIsEncounterOpen = FALSE;

// FALSE after a reset, so that Pokémon that fainted before the mode was activated are found too.
static EWRAM_DATA bool8 sIsGraveyardUpToDate = FALSE;

// Regional forms count as evolution lines of their own, but share the Pokédex entry of the original Pokémon. The first
// stage of every line that shares an entry with another line is listed here, and catching one is saved as a bit.
// Forms that only evolve from an original Pokémon (such as Alolan Raichu) belong to its line and are not listed.
// Forms that a regional stone makes from an unevolved original (such as Galarian Corsola) count as the original's line
// (see GetFirstStage), so their own bits are unused.
// The position is the bit in the save: add new lines at the end.
static const enum Species sFormLines[] =
{
    SPECIES_RATTATA,
    SPECIES_RATTATA_ALOLA,
    SPECIES_SANDSHREW,
    SPECIES_SANDSHREW_ALOLA,
    SPECIES_VULPIX,
    SPECIES_VULPIX_ALOLA,
    SPECIES_DIGLETT,
    SPECIES_DIGLETT_ALOLA,
    SPECIES_MEOWTH,
    SPECIES_MEOWTH_ALOLA,
    SPECIES_MEOWTH_GALAR,
    SPECIES_GEODUDE,
    SPECIES_GEODUDE_ALOLA,
    SPECIES_GRIMER,
    SPECIES_GRIMER_ALOLA,
    SPECIES_PONYTA,
    SPECIES_PONYTA_GALAR,
    SPECIES_SLOWPOKE,
    SPECIES_SLOWPOKE_GALAR,
    SPECIES_FARFETCHD,
    SPECIES_FARFETCHD_GALAR,
    SPECIES_ARTICUNO,
    SPECIES_ARTICUNO_GALAR,
    SPECIES_ZAPDOS,
    SPECIES_ZAPDOS_GALAR,
    SPECIES_MOLTRES,
    SPECIES_MOLTRES_GALAR,
    SPECIES_CORSOLA,
    SPECIES_CORSOLA_GALAR,
    SPECIES_ZIGZAGOON,
    SPECIES_ZIGZAGOON_GALAR,
    SPECIES_DARUMAKA,
    SPECIES_DARUMAKA_GALAR,
    SPECIES_YAMASK,
    SPECIES_YAMASK_GALAR,
    SPECIES_STUNFISK,
    SPECIES_STUNFISK_GALAR,
    SPECIES_GROWLITHE,
    SPECIES_GROWLITHE_HISUI,
    SPECIES_VOLTORB,
    SPECIES_VOLTORB_HISUI,
    SPECIES_QWILFISH,
    SPECIES_QWILFISH_HISUI,
    SPECIES_SNEASEL,
    SPECIES_SNEASEL_HISUI,
    SPECIES_ZORUA,
    SPECIES_ZORUA_HISUI,
    SPECIES_TAUROS,
    SPECIES_TAUROS_PALDEA_COMBAT,
    SPECIES_TAUROS_PALDEA_BLAZE,
    SPECIES_TAUROS_PALDEA_AQUA,
    SPECIES_WOOPER,
    SPECIES_WOOPER_PALDEA,
};

STATIC_ASSERT(ARRAY_COUNT(sFormLines) <= NUZLOCKE_FORM_LINE_BYTES * 8, NuzlockeFormLinesFitInSave);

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

// Returns ARRAY_COUNT(sFormLines) if the line shares no Pokédex entry with another one.
static u32 GetFormLineId(enum Species firstStage)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sFormLines); i++)
    {
        if (sFormLines[i] == firstStage)
            break;
    }

    return i;
}

static enum Species GetFirstStage(enum Species species)
{
    enum Species firstStage = GetEggSpecies(species);
    enum Species original = GetBaseSpecies(firstStage);
    const struct Evolution *evolutions = GetSpeciesEvolutions(original);

    if (evolutions == NULL)
        return firstStage;

    for (u32 i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (IsRegionalStoneEvolution(original, evolutions[i].targetSpecies))
            return original;
    }

    return firstStage;
}

// Call it wherever the player gets a Pokémon.
void NuzlockeTrackObtainedSpecies(enum Species species)
{
    u32 formLine = GetFormLineId(GetFirstStage(species));

    if (formLine < ARRAY_COUNT(sFormLines))
        gSaveBlock1Ptr->nuzlockeCaughtFormLines[formLine / 8] |= 1 << (formLine % 8);
}

bool32 IsNuzlockeDupe(enum Species species)
{
    enum Species firstStage = GetFirstStage(species);
    u32 formLine = GetFormLineId(firstStage);

    if (formLine < ARRAY_COUNT(sFormLines))
        return (gSaveBlock1Ptr->nuzlockeCaughtFormLines[formLine / 8] >> (formLine % 8)) & 1;

    return HasCaughtEvolutionOf(firstStage);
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
    {
        SetMonData(GetBattlerMon(battler), MON_DATA_NUZLOCKE_FAINTED, &fainted);
        sIsGraveyardUpToDate = FALSE;
    }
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
    NuzlockeTrackObtainedSpecies(GetMonData(mon, MON_DATA_SPECIES));

    if (!IsTrackedBattle() || IsMonShiny(mon))
        return;

    if (sIsEncounterOpen)
        SetNuzlockeLocationUsed(GetCurrentRegionMapSectionId()); // A dupe the player caught anyway
    else
        FlagSet(FLAG_NUZLOCKE_BROKEN_CATCH);
}

u32 GetNuzlockeBallThrowableState(void)
{
    struct Pokemon *mon = GetBattlerMon(GetCatchingBattler());

    if (!FlagGet(FLAG_NUZLOCKE) || !IsTrackedBattle() || IsMonShiny(mon))
        return BALL_THROW_ABLE;
    if (!sIsEncounterOpen)
        return BALL_THROW_UNABLE_NUZLOCKE_LOCATION;
    if (IsNuzlockeDupe(GetMonData(mon, MON_DATA_SPECIES)))
        return BALL_THROW_UNABLE_NUZLOCKE_DUPE;

    return BALL_THROW_ABLE;
}

bool32 IsNuzlockeDead(struct BoxPokemon *boxMon)
{
    return FlagGet(FLAG_NUZLOCKE) && GetBoxMonData(boxMon, MON_DATA_NUZLOCKE_FAINTED);
}

// Mail goes to the PC's mailbox, because the Bag would not keep its message. If the Bag is full, the Pokémon keeps
// the item. It can still be taken from it in the PC.
static void ReturnHeldItem(struct Pokemon *mon)
{
    enum Item item = GetMonData(mon, MON_DATA_HELD_ITEM);
    u32 none = ITEM_NONE;

    if (MonHasMail(mon) && TakeMailFromMonAndSave(mon) != MAIL_NONE)
        return;
    if (item == ITEM_NONE || !AddBagItem(item, 1))
        return;

    TakeMailFromMon(mon);
    SetMonData(mon, MON_DATA_HELD_ITEM, &none);
    TryBoxMonFormChange(&mon->box, FORM_CHANGE_ITEM_HOLD);
}

static bool32 TryBuryMon(struct Pokemon *mon)
{
    // Falls back to the other boxes when the graveyard is full. The mark keeps the Pokémon locked in any box.
    for (s32 boxId = NUZLOCKE_GRAVEYARD_BOX; boxId >= 0; boxId--)
    {
        s32 boxPos = GetFirstFreeBoxSpot(boxId);

        if (boxPos != -1)
        {
            ReturnHeldItem(mon);
            StringCopy(GetBoxNamePtr(NUZLOCKE_GRAVEYARD_BOX), COMPOUND_STRING("GRAVES"));
            SetBoxMonAt(boxId, boxPos, &mon->box);
            ZeroMonData(mon);
            return TRUE;
        }
    }

    return FALSE;
}

static void MoveDeadBoxMonsToGraveyard(void)
{
    for (u32 boxId = 0; boxId < NUZLOCKE_GRAVEYARD_BOX; boxId++)
    {
        for (u32 boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
        {
            struct Pokemon mon;

            if (!IsNuzlockeDead(GetBoxedMonPtr(boxId, boxPos)))
                continue;
            if (GetFirstFreeBoxSpot(NUZLOCKE_GRAVEYARD_BOX) == -1)
                return;

            BoxMonAtToMon(boxId, boxPos, &mon);
            ZeroBoxMonAt(boxId, boxPos);
            TryBuryMon(&mon);
        }
    }
}

// The party can be left without a living Pokémon although the battle was won, for example next to a partner Trainer.
static bool32 TryWithdrawLivingMon(void)
{
    for (u32 boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (u32 boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
        {
            struct BoxPokemon *boxMon = GetBoxedMonPtr(boxId, boxPos);

            if (GetBoxMonData(boxMon, MON_DATA_SPECIES) == SPECIES_NONE
             || GetBoxMonData(boxMon, MON_DATA_IS_EGG)
             || IsNuzlockeDead(boxMon))
                continue;

            BoxMonAtToMon(boxId, boxPos, &gParties[B_TRAINER_PLAYER][CalculatePlayerPartyCount()]);
            ZeroBoxMonAt(boxId, boxPos);
            CalculatePlayerPartyCount();
            return TRUE;
        }
    }

    return FALSE;
}

// Runs when the player gets control back, not right after the battle: only then every script that restores
// a reduced party (such as multi battles) is done.
void TryUpdateNuzlockeGraveyard(void)
{
    bool32 anyBuried = FALSE;

    if (sIsGraveyardUpToDate || !FlagGet(FLAG_NUZLOCKE))
        return;

    sIsGraveyardUpToDate = TRUE;
    for (enum PartySlot slot = 0; slot < PARTY_SIZE; slot++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][slot];

        if (IsNuzlockeDead(&mon->box))
            anyBuried |= TryBuryMon(mon);
    }
    MoveDeadBoxMonsToGraveyard();

    // Newly caught Pokémon go to the current box
    if (StorageGetCurrentBox() == NUZLOCKE_GRAVEYARD_BOX)
    {
        gPokemonStoragePtr->currentBox = 0;
        VarSet(VAR_PC_BOX_TO_SEND_MON, 0);
    }

    if (!anyBuried)
        return;

    CompactPartySlots();
    CalculatePlayerPartyCount();
    if (CountPartyAliveNonEggMonsExcept(PARTY_SIZE) == 0 && !TryWithdrawLivingMon())
        SetMainCallback2(CB2_WhiteOut);
    else
        UpdateFollowingPokemon();
}

bool32 IsNuzlockeGameOver(void)
{
    return FlagGet(FLAG_NUZLOCKE) && FlagGet(FLAG_NUZLOCKE_BROKEN_WHITEOUT);
}

// The main menu does not offer to continue this save anymore. A run that was never saved has nothing to lock,
// and saving it would overwrite the save file of another run.
void TrySaveNuzlockeGameOver(void)
{
    if (IsNuzlockeGameOver() && !gDifferentSaveFile)
        TrySavingData(SAVE_NORMAL);
}
