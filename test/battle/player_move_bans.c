#include "global.h"
#include "caps.h"
#include "test/battle.h"

static bool32 MonKnowsMove(struct Pokemon *mon, enum Move move)
{
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
    {
        if (GetMonData(mon, MON_DATA_MOVE1 + i) == move)
            return TRUE;
    }
    return FALSE;
}

static u32 GetLearnsetLevel(enum Species species, enum Move move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return GetScaledLevel(learnset[i].level);
    }
    return 0;
}

TEST("Player bans cover setup and weather moves, but not attacks with a boost or partner boosts")
{
    EXPECT(IsMoveBannedForPlayer(MOVE_SWORDS_DANCE));
    EXPECT(IsMoveBannedForPlayer(MOVE_DRAGON_DANCE));
    EXPECT(IsMoveBannedForPlayer(MOVE_CURSE));
    EXPECT(IsMoveBannedForPlayer(MOVE_RAIN_DANCE));
    EXPECT(IsMoveBannedForPlayer(MOVE_CHILLY_RECEPTION));
    EXPECT(!IsMoveBannedForPlayer(MOVE_POWER_UP_PUNCH));
    EXPECT(!IsMoveBannedForPlayer(MOVE_COACHING));
    EXPECT(!IsMoveBannedForPlayer(MOVE_TAILWIND));
    EXPECT(!IsMoveBannedForPlayer(MOVE_PSYCH_UP));
}

TEST("Banned moves cannot be taught by TM or tutor")
{
    const u16 *teachable = GetSpeciesTeachableLearnset(SPECIES_SCYTHER);
    bool32 inData = FALSE;
    for (u32 i = 0; teachable[i] != MOVE_UNAVAILABLE; i++)
    {
        if (teachable[i] == MOVE_SWORDS_DANCE)
            inData = TRUE;
    }
    ASSUME(inData);
    EXPECT(!CanLearnTeachableMove(SPECIES_SCYTHER, MOVE_SWORDS_DANCE));
    EXPECT(CanLearnTeachableMove(SPECIES_SCYTHER, MOVE_PROTECT));
}

TEST("Initial movesets skip banned moves, trainer movesets keep them")
{
    struct Pokemon mon;
    u32 level = GetLearnsetLevel(SPECIES_GYARADOS, MOVE_DRAGON_DANCE);
    ASSUME(level != 0);

    CreateMon(&mon, SPECIES_GYARADOS, level, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonInitialMoveset(&mon);
    EXPECT(!MonKnowsMove(&mon, MOVE_DRAGON_DANCE));
    EXPECT(!MonKnowsMove(&mon, MOVE_NONE));

    CreateMon(&mon, SPECIES_GYARADOS, level, 0, OTID_STRUCT_PLAYER_ID);
    GiveMonTrainerInitialMoveset(&mon);
    EXPECT(MonKnowsMove(&mon, MOVE_DRAGON_DANCE));
}

TEST("Level-up skips banned moves")
{
    struct Pokemon mon;
    enum Move none = MOVE_NONE;
    u32 level = GetLearnsetLevel(SPECIES_GYARADOS, MOVE_DRAGON_DANCE);
    ASSUME(level != 0);

    CreateMon(&mon, SPECIES_GYARADOS, level, 0, OTID_STRUCT_PLAYER_ID);
    for (u32 i = 0; i < MAX_MON_MOVES; i++)
        SetMonData(&mon, MON_DATA_MOVE1 + i, &none);
    enum Move learned = MonTryLearningNewMove(&mon, TRUE);
    while (learned == MON_ALREADY_KNOWS_MOVE)
        learned = MonTryLearningNewMove(&mon, FALSE);
    EXPECT_NE(learned, MOVE_DRAGON_DANCE);
    EXPECT(!MonKnowsMove(&mon, MOVE_DRAGON_DANCE));
}

SINGLE_BATTLE_TEST("Sketch fails on a banned move for the player, but not for an opponent")
{
    u32 sketcher;
    PARAMETRIZE { sketcher = B_POSITION_PLAYER_LEFT; }
    PARAMETRIZE { sketcher = B_POSITION_OPPONENT_LEFT; }
    GIVEN {
        if (sketcher == B_POSITION_PLAYER_LEFT) {
            PLAYER(SPECIES_SMEARGLE) { Moves(MOVE_SKETCH); Speed(1); }
            OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_SWORDS_DANCE); Speed(100); }
        } else {
            PLAYER(SPECIES_SMEARGLE) { Moves(MOVE_SWORDS_DANCE); Speed(100); }
            OPPONENT(SPECIES_SMEARGLE) { Moves(MOVE_SKETCH); Speed(1); }
        }
    } WHEN {
        if (sketcher == B_POSITION_PLAYER_LEFT)
            TURN { MOVE(opponent, MOVE_SWORDS_DANCE); MOVE(player, MOVE_SKETCH); }
        else
            TURN { MOVE(player, MOVE_SWORDS_DANCE); MOVE(opponent, MOVE_SKETCH); }
    } SCENE {
        if (sketcher == B_POSITION_PLAYER_LEFT)
            MESSAGE("But it failed!");
        else
            NOT MESSAGE("But it failed!");
    }
}
