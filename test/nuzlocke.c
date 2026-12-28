#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "daycare.h"
#include "item.h"
#include "mail.h"
#include "nuzlocke.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "test/test.h"

TEST("Nuzlocke: a species is a dupe if any stage of its evolution line was caught")
{
    enum Species caught, wild;
    bool32 isDupe;

    PARAMETRIZE { caught = SPECIES_MAREEP;   wild = SPECIES_MAREEP;    isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_AMPHAROS; wild = SPECIES_MAREEP;    isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_MAREEP;   wild = SPECIES_AMPHAROS;  isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_VAPOREON; wild = SPECIES_JOLTEON;   isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_PICHU;    wild = SPECIES_RAICHU;    isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_MAREEP;   wild = SPECIES_PAWMI;     isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_NONE;     wild = SPECIES_ZIGZAGOON; isDupe = FALSE; }

    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    if (caught != SPECIES_NONE)
        GetSetPokedexFlag(SpeciesToNationalPokedexNum(caught), FLAG_SET_CAUGHT);

    EXPECT_EQ(IsNuzlockeDupe(wild), isDupe);
}

static void CatchOnly(enum Species species)
{
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->nuzlockeCaughtFormLines, 0, sizeof(gSaveBlock1Ptr->nuzlockeCaughtFormLines));
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
    NuzlockeTrackObtainedSpecies(species);
}

TEST("Nuzlocke: a regional form is a line of its own, but its evolutions are dupes")
{
    enum Species caught, wild;
    bool32 isDupe;

    PARAMETRIZE { caught = SPECIES_RATTATA;         wild = SPECIES_RATTATA_ALOLA;   isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_RATTATA_ALOLA;   wild = SPECIES_RATTATA;         isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_RATTATA_ALOLA;   wild = SPECIES_RATTATA_ALOLA;   isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_WOOPER;          wild = SPECIES_WOOPER_PALDEA;   isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_WOOPER_PALDEA;   wild = SPECIES_CLODSIRE;        isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_CLODSIRE;        wild = SPECIES_WOOPER_PALDEA;   isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_CLODSIRE;        wild = SPECIES_QUAGSIRE;        isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_ZIGZAGOON_GALAR; wild = SPECIES_OBSTAGOON;       isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_LINOONE;         wild = SPECIES_ZIGZAGOON_GALAR; isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_MEOWTH_ALOLA;    wild = SPECIES_MEOWTH_GALAR;    isDupe = FALSE; }
    PARAMETRIZE { caught = SPECIES_PIKACHU;         wild = SPECIES_RAICHU_ALOLA;    isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_FARFETCHD;       wild = SPECIES_SIRFETCHD;       isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_CURSOLA;         wild = SPECIES_CORSOLA;         isDupe = TRUE; }
    PARAMETRIZE { caught = SPECIES_TAUROS;          wild = SPECIES_TAUROS_PALDEA_AQUA; isDupe = TRUE; }

    CatchOnly(caught);
    EXPECT_EQ(IsNuzlockeDupe(wild), isDupe);
}

static bool32 CanEvolveInto(enum Species species, enum Species target)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(species);

    if (species == target)
        return TRUE;

    for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (CanEvolveInto(SanitizeSpeciesId(evolutions[i].targetSpecies), target))
            return TRUE;
    }

    return FALSE;
}

// Fails if a regional form is added without its line in sFormLines.
TEST("Nuzlocke: every regional form is a dupe of the original only if it evolves from it")
{
    for (enum Species species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;

        const struct SpeciesInfo *info = &gSpeciesInfo[species];
        const u16 *forms = GetSpeciesFormTable(species);

        if (!info->isAlolanForm && !info->isGalarianForm && !info->isHisuianForm && !info->isPaldeanForm)
            continue;
        if (species == SPECIES_DARMANITAN_GALAR_ZEN) // Exists only during a battle
            continue;

        bool32 isSameLine = CanEvolveInto(GetEggSpecies(forms[0]), species);

        CatchOnly(species);
        EXPECT_EQ(IsNuzlockeDupe(species), TRUE);
        EXPECT_EQ(IsNuzlockeDupe(forms[0]), isSameLine);
        CatchOnly(forms[0]);
        EXPECT_EQ(IsNuzlockeDupe(species), isSameLine);
    }
}

TEST("Nuzlocke: the fainted mark survives healing and the PC")
{
    struct Pokemon mon, fromBox;
    bool8 fainted = TRUE;

    CreateMon(&mon, SPECIES_MAREEP, 5, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_NUZLOCKE_FAINTED), FALSE);
    SetMonData(&mon, MON_DATA_NUZLOCKE_FAINTED, &fainted);
    HealPokemon(&mon);
    BoxMonToMon(&mon.box, &fromBox);

    EXPECT_EQ(GetMonData(&fromBox, MON_DATA_NUZLOCKE_FAINTED), TRUE);
    EXPECT_EQ(GetMonData(&fromBox, MON_DATA_HP), GetMonData(&fromBox, MON_DATA_MAX_HP));
    EXPECT_EQ(GetMonData(&fromBox, MON_DATA_SPECIES), SPECIES_MAREEP);
}

static void MarkFainted(struct Pokemon *mon)
{
    bool8 fainted = TRUE;
    u32 hp = 0;

    SetMonData(mon, MON_DATA_HP, &hp);
    SetMonData(mon, MON_DATA_NUZLOCKE_FAINTED, &fainted);
}

// The graveyard only updates after a faint in battle. Without one, an earlier test in the same process that already
// updated it would turn TryUpdateNuzlockeGraveyard into a no-op. Call it before creating the party: it marks a party slot.
static void RequestGraveyardUpdate(void)
{
    gBattleTypeFlags = 0;
    NuzlockeTrackFaint(B_BATTLER_0);
}

TEST("Nuzlocke: only dead Pokémon are not healed while the mode is on")
{
    struct Pokemon mon;
    bool32 isNuzlocke, isDead;
    u32 hp = 1;

    PARAMETRIZE { isNuzlocke = FALSE; isDead = FALSE; }
    PARAMETRIZE { isNuzlocke = FALSE; isDead = TRUE; }
    PARAMETRIZE { isNuzlocke = TRUE;  isDead = FALSE; }
    PARAMETRIZE { isNuzlocke = TRUE;  isDead = TRUE; }

    if (isNuzlocke)
        FlagSet(FLAG_NUZLOCKE);
    CreateMon(&mon, SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&mon);
    SetMonData(&mon, MON_DATA_HP, &hp);
    if (isDead)
        MarkFainted(&mon);

    HealBoxPokemon(&mon.box);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP_LOST) == 0, !(isNuzlocke && isDead));
    HealPokemon(&mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP) == GetMonData(&mon, MON_DATA_MAX_HP), !(isNuzlocke && isDead));
    FlagClear(FLAG_NUZLOCKE);
}

TEST("Nuzlocke: Revives do not work on dead Pokémon while the mode is on")
{
    struct Pokemon mon;
    bool32 isNuzlocke;
    enum Item item;

    PARAMETRIZE { isNuzlocke = FALSE; item = ITEM_REVIVE; }
    PARAMETRIZE { isNuzlocke = TRUE;  item = ITEM_REVIVE; }
    PARAMETRIZE { isNuzlocke = TRUE;  item = ITEM_MAX_REVIVE; }
    PARAMETRIZE { isNuzlocke = TRUE;  item = ITEM_SACRED_ASH; }

    if (isNuzlocke)
        FlagSet(FLAG_NUZLOCKE);
    CreateMon(&mon, SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&mon);
    MarkFainted(&mon);

    EXPECT_EQ(ExecuteTableBasedItemEffect(&mon, item, PARTY_SLOT_0, 0), isNuzlocke);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP) == 0, isNuzlocke);
    FlagClear(FLAG_NUZLOCKE);
}

TEST("Nuzlocke: dead Pokémon move to the graveyard box and their items to the Bag")
{
    enum Item item = ITEM_LEFTOVERS;
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ResetPokemonStorageSystem();
    ZeroPlayerPartyMons();
    RequestGraveyardUpdate();
    ClearBag();
    CreateMon(&party[0], SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[0]);
    CreateMon(&party[1], SPECIES_ARON, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[1]);
    CreateMon(&party[2], SPECIES_WEEDLE, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[2]);
    SetMonData(&party[0], MON_DATA_HELD_ITEM, &item);
    MarkFainted(&party[0]);
    MarkFainted(&party[2]);
    SetBoxMonAt(3, 4, &party[2].box);

    TryUpdateNuzlockeGraveyard();
    EXPECT_EQ(CalculatePlayerPartyCount(), 3); // Nothing happens while the mode is off

    FlagSet(FLAG_NUZLOCKE);
    TryUpdateNuzlockeGraveyard();
    FlagClear(FLAG_NUZLOCKE);

    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(GetMonData(&party[0], MON_DATA_SPECIES), SPECIES_ARON);
    EXPECT_EQ(CountMonsInBox(3), 0);
    EXPECT_EQ(CountMonsInBox(NUZLOCKE_GRAVEYARD_BOX), 3);
    EXPECT_EQ(GetBoxMonDataAt(NUZLOCKE_GRAVEYARD_BOX, 0, MON_DATA_SPECIES), SPECIES_MAREEP);
    EXPECT_EQ(GetBoxMonDataAt(NUZLOCKE_GRAVEYARD_BOX, 0, MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT(CheckBagHasItem(ITEM_LEFTOVERS, 1));
}

TEST("Nuzlocke: a living boxed Pokémon joins the party if a won battle left none alive")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ResetPokemonStorageSystem();
    ZeroPlayerPartyMons();
    RequestGraveyardUpdate();
    CreateMon(&party[0], SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[0]);
    SetBoxMonAt(2, 5, &party[0].box);
    MarkFainted(&party[0]);

    FlagSet(FLAG_NUZLOCKE);
    TryUpdateNuzlockeGraveyard();
    FlagClear(FLAG_NUZLOCKE);

    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_NE(GetMonData(&party[0], MON_DATA_HP), 0);
    EXPECT_EQ(CountMonsInBox(2), 0);
    EXPECT_EQ(CountMonsInBox(NUZLOCKE_GRAVEYARD_BOX), 1);
}

TEST("Nuzlocke: a full graveyard and a full Bag lose neither the dead Pokémon nor its item")
{
    enum Item item = ITEM_LEFTOVERS;
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ResetPokemonStorageSystem();
    ZeroPlayerPartyMons();
    RequestGraveyardUpdate();
    ClearBag();
    CreateMon(&party[0], SPECIES_ARON, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[0]);
    CreateMon(&party[1], SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[1]);
    for (u32 boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
        SetBoxMonAt(NUZLOCKE_GRAVEYARD_BOX, boxPos, &party[0].box);
    gPokemonStoragePtr->currentBox = NUZLOCKE_GRAVEYARD_BOX;
    for (item = ITEM_POTION; CheckBagHasSpace(ITEM_LEFTOVERS, 1); item++)
        AddBagItem(item, 1);
    item = ITEM_LEFTOVERS;
    SetMonData(&party[1], MON_DATA_HELD_ITEM, &item);
    MarkFainted(&party[1]);

    FlagSet(FLAG_NUZLOCKE);
    TryUpdateNuzlockeGraveyard();
    FlagClear(FLAG_NUZLOCKE);

    EXPECT_EQ(CalculatePlayerPartyCount(), 1);
    EXPECT_EQ(CountMonsInBox(NUZLOCKE_GRAVEYARD_BOX), IN_BOX_COUNT);
    EXPECT_EQ(GetBoxMonDataAt(NUZLOCKE_GRAVEYARD_BOX - 1, 0, MON_DATA_SPECIES), SPECIES_MAREEP);
    EXPECT_EQ(GetBoxMonDataAt(NUZLOCKE_GRAVEYARD_BOX - 1, 0, MON_DATA_HELD_ITEM), ITEM_LEFTOVERS);
    EXPECT_EQ(StorageGetCurrentBox(), 0);
    ClearBag();
}

TEST("Nuzlocke: the mail of a dead Pokémon goes to the PC with its message")
{
    struct Pokemon *party = gParties[B_TRAINER_PLAYER];

    ResetPokemonStorageSystem();
    ZeroPlayerPartyMons();
    RequestGraveyardUpdate();
    ClearBag();
    ClearAllMail();
    CreateMon(&party[0], SPECIES_ARON, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[0]);
    CreateMon(&party[1], SPECIES_MAREEP, 20, 0, OTID_STRUCT_PLAYER_ID);
    CalculateMonStats(&party[1]);
    gSaveBlock1Ptr->mail[GiveMailToMonByItemId(&party[1], ITEM_ORANGE_MAIL)].words[0] = 123;
    MarkFainted(&party[1]);

    FlagSet(FLAG_NUZLOCKE);
    TryUpdateNuzlockeGraveyard();
    FlagClear(FLAG_NUZLOCKE);

    EXPECT_EQ(GetBoxMonDataAt(NUZLOCKE_GRAVEYARD_BOX, 0, MON_DATA_HELD_ITEM), ITEM_NONE);
    EXPECT_EQ(gSaveBlock1Ptr->mail[PARTY_SIZE].itemId, ITEM_ORANGE_MAIL);
    EXPECT_EQ(gSaveBlock1Ptr->mail[PARTY_SIZE].words[0], 123);
    EXPECT_EQ(gSaveBlock1Ptr->mail[0].itemId, ITEM_NONE);
    EXPECT(!CheckBagHasItem(ITEM_ORANGE_MAIL, 1));
    ClearAllMail();
}
