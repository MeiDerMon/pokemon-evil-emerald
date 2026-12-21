#include "global.h"
#include "caps.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/opponents.h"

static bool32 MonKnowsMove(struct Pokemon *mon, enum Move move)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

TEST("GetScaledLevel maps the upstream anchors onto the level cap curve")
{
    ASSUME(B_LEVEL_SCALING == TRUE);
    EXPECT_EQ(GetScaledLevel(0), 0);
    EXPECT_EQ(GetScaledLevel(1), 1);
    EXPECT_EQ(GetScaledLevel(8), 8);
    EXPECT_EQ(GetScaledLevel(15), 19);
    EXPECT_EQ(GetScaledLevel(16), 20);
    EXPECT_EQ(GetScaledLevel(29), 36);
    EXPECT_EQ(GetScaledLevel(42), 71);
    EXPECT_EQ(GetScaledLevel(58), 96);
    EXPECT_EQ(GetScaledLevel(100), 100);
}

TEST("GetScaledLevel never decreases, so learnsets stay sorted")
{
    ASSUME(B_LEVEL_SCALING == TRUE);
    for (u32 level = 1; level <= MAX_LEVEL; level++)
        EXPECT_LE(GetScaledLevel(level - 1), GetScaledLevel(level));
}

TEST("Level evolutions use the scaled level")
{
    struct Pokemon mon;
    ASSUME(B_LEVEL_SCALING == TRUE);
    ASSUME(GetSpeciesEvolutions(SPECIES_TREECKO)[0].method == EVO_LEVEL);
    ASSUME(GetSpeciesEvolutions(SPECIES_TREECKO)[0].param == 16);

    CreateMon(&mon, SPECIES_TREECKO, 19, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_NONE);
    CreateMon(&mon, SPECIES_TREECKO, 20, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_EQ(GetEvolutionTargetSpecies(&mon, EVO_MODE_NORMAL, ITEM_NONE, NULL, NULL, CHECK_EVO), SPECIES_GROVYLE);
}

TEST("Initial movesets use the scaled level")
{
    struct Pokemon mon;
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(SPECIES_GARDEVOIR);
    u32 i;
    ASSUME(B_LEVEL_SCALING == TRUE);
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END && learnset[i].move != MOVE_PSYCHIC; i++)
        ;
    ASSUME(learnset[i].move == MOVE_PSYCHIC);
    ASSUME(learnset[i].level == 42);

    CreateMon(&mon, SPECIES_GARDEVOIR, 70, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&mon);
    EXPECT(!MonKnowsMove(&mon, MOVE_PSYCHIC));
    CreateMon(&mon, SPECIES_GARDEVOIR, 71, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&mon);
    EXPECT(MonKnowsMove(&mon, MOVE_PSYCHIC));
}

TEST("Level cap follows the last milestone beaten, even if one before it was skipped")
{
    ASSUME(B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST);
    FlagClear(FLAG_DEFEATED_RIVAL_ROUTE103);
    FlagClear(FLAG_BADGE01_GET);
    FlagClear(FLAG_BADGE02_GET);
    FlagClear(FLAG_BADGE03_GET);
    FlagClear(FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY);
    FlagClear(FLAG_BADGE04_GET);
    FlagClear(FLAG_BADGE05_GET);
    FlagClear(TRAINER_FLAGS_START + TRAINER_SHELLY_WEATHER_INSTITUTE);
    EXPECT_EQ(GetCurrentLevelCap(), 8);

    FlagSet(FLAG_DEFEATED_RIVAL_ROUTE103);
    EXPECT_EQ(GetCurrentLevelCap(), 15);

    FlagSet(FLAG_BADGE03_GET);
    EXPECT_EQ(GetCurrentLevelCap(), 33);

    FlagSet(FLAG_BADGE05_GET);
    EXPECT_EQ(GetCurrentLevelCap(), 48);

    FlagSet(TRAINER_FLAGS_START + TRAINER_SHELLY_WEATHER_INSTITUTE);
    EXPECT_EQ(GetCurrentLevelCap(), 52);
}

TEST("Level-up moves are learned at the scaled level")
{
    struct Pokemon mon;
    enum Move none = MOVE_NONE;
    ASSUME(B_LEVEL_SCALING == TRUE);

    CreateMon(&mon, SPECIES_GARDEVOIR, 42, 0, OTID_STRUCT_PLAYER_ID);
    EXPECT_NE(MonTryLearningNewMove(&mon, TRUE), MOVE_PSYCHIC);
    CreateMon(&mon, SPECIES_GARDEVOIR, 71, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&mon, MON_DATA_MOVE1 + i, &none);
    EXPECT_EQ(MonTryLearningNewMove(&mon, TRUE), MOVE_PSYCHIC);
}
