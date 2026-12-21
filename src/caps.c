#include "global.h"
#include "battle.h"
#include "event_data.h"
#include "caps.h"
#include "pokemon.h"


u32 GetCurrentLevelCap(void)
{
    // Chronological. Boss battles that are not badges stand between them, so a skipped one must not hold the cap down.
    static const u32 sLevelCapFlagMap[][2] =
    {
        {FLAG_DEFEATED_RIVAL_ROUTE103, 8},
        {FLAG_BADGE01_GET, 15},
        {FLAG_BADGE02_GET, 19},
        {FLAG_BADGE03_GET, 24},
        {FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, 33},
        {FLAG_BADGE04_GET, 36},
        {FLAG_BADGE05_GET, 43},
        {TRAINER_FLAGS_START + TRAINER_SHELLY_WEATHER_INSTITUTE, 48},
        {FLAG_RECEIVED_HM_FLY, 52}, // Set right after the rival battle on Route 119
        {FLAG_BADGE06_GET, 57},
        {TRAINER_FLAGS_START + TRAINER_MAXIE_MAGMA_HIDEOUT, 64},
        {TRAINER_FLAGS_START + TRAINER_MATT, 67},
        {FLAG_BADGE07_GET, 71},
        {FLAG_DEFEATED_MAGMA_SPACE_CENTER, 77},
        {TRAINER_FLAGS_START + TRAINER_ARCHIE, 81},
        {FLAG_BADGE08_GET, 86},
        {FLAG_DEFEATED_WALLY_VICTORY_ROAD, 93},
        {FLAG_IS_CHAMPION, 100},
    };

    s32 i;

    if (B_LEVEL_CAP_TYPE == LEVEL_CAP_FLAG_LIST)
    {
        for (i = ARRAY_COUNT(sLevelCapFlagMap) - 1; i >= 0; i--)
        {
            if (FlagGet(sLevelCapFlagMap[i][0]))
                break;
        }
        if (i + 1 < (s32)ARRAY_COUNT(sLevelCapFlagMap))
            return sLevelCapFlagMap[i + 1][1];
    }
    else if (B_LEVEL_CAP_TYPE == LEVEL_CAP_VARIABLE)
    {
        return VarGet(B_LEVEL_CAP_VARIABLE);
    }

    return MAX_LEVEL;
}

// Maps a level from the upstream evolution and learnset data onto the level cap curve, piecewise linearly.
// The data stays upstream so expansion updates merge cleanly.
u32 GetScaledLevel(u32 level)
{
    // {upstream level, new level}: upstream levels of vanilla story points and where these points are now
    static const u8 sLevelScaling[][2] =
    {
        {1, 1},
        {8, 8},
        {15, 19},
        {19, 24},
        {24, 30},
        {29, 36},
        {42, 71},
        {46, 86},
        {58, 96},
        {MAX_LEVEL, MAX_LEVEL},
    };

    u32 i;

    if (!B_LEVEL_SCALING || level <= 1)
        return level;

    for (i = 1; i < ARRAY_COUNT(sLevelScaling); i++)
    {
        u32 oldLow = sLevelScaling[i - 1][0], oldHigh = sLevelScaling[i][0];
        u32 newLow = sLevelScaling[i - 1][1], newHigh = sLevelScaling[i][1];

        if (level <= oldHigh)
            return newLow + ((level - oldLow) * (newHigh - newLow) * 2 + (oldHigh - oldLow)) / (2 * (oldHigh - oldLow));
    }

    return MAX_LEVEL;
}

u32 GetSoftLevelCapExpValue(u32 level, u32 expValue)
{
    static const u32 sExpScalingDown[5] = { 4, 8, 16, 32, 64 };
    static const u32 sExpScalingUp[5]   = { 16, 8, 4, 2, 1 };

    u32 levelDifference;
    u32 currentLevelCap = GetCurrentLevelCap();

    if (B_EXP_CAP_TYPE == EXP_CAP_NONE)
        return expValue;

    if (level < currentLevelCap)
    {
        if (B_LEVEL_CAP_EXP_UP)
        {
            levelDifference = currentLevelCap - level;
            if (levelDifference > ARRAY_COUNT(sExpScalingUp) - 1)
                return expValue + (expValue / sExpScalingUp[ARRAY_COUNT(sExpScalingUp) - 1]);
            else
                return expValue + (expValue / sExpScalingUp[levelDifference]);
        }
        else
        {
            return expValue;
        }
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_HARD)
    {
        return 0;
    }
    else if (B_EXP_CAP_TYPE == EXP_CAP_SOFT)
    {
        levelDifference = level - currentLevelCap;
        if (levelDifference > ARRAY_COUNT(sExpScalingDown) - 1)
            return expValue / sExpScalingDown[ARRAY_COUNT(sExpScalingDown) - 1];
        else
            return expValue / sExpScalingDown[levelDifference];
    }
    else
    {
       return expValue;
    }
}

u32 GetCurrentEVCap(void)
{
    static const u16 sEvCapFlagMap[][2] = {
        // Define EV caps for each milestone
        {FLAG_BADGE01_GET, MAX_TOTAL_EVS *  1 / 17},
        {FLAG_BADGE02_GET, MAX_TOTAL_EVS *  3 / 17},
        {FLAG_BADGE03_GET, MAX_TOTAL_EVS *  5 / 17},
        {FLAG_BADGE04_GET, MAX_TOTAL_EVS *  7 / 17},
        {FLAG_BADGE05_GET, MAX_TOTAL_EVS *  9 / 17},
        {FLAG_BADGE06_GET, MAX_TOTAL_EVS * 11 / 17},
        {FLAG_BADGE07_GET, MAX_TOTAL_EVS * 13 / 17},
        {FLAG_BADGE08_GET, MAX_TOTAL_EVS * 15 / 17},
        {FLAG_IS_CHAMPION, MAX_TOTAL_EVS},
    };

    if (B_EV_CAP_TYPE == EV_CAP_FLAG_LIST)
    {
        for (u32 evCap = 0; evCap < ARRAY_COUNT(sEvCapFlagMap); evCap++)
        {
            if (!FlagGet(sEvCapFlagMap[evCap][0]))
                return sEvCapFlagMap[evCap][1];
        }
    }
    else if (B_EV_CAP_TYPE == EV_CAP_VARIABLE)
    {
        return VarGet(B_EV_CAP_VARIABLE);
    }
    else if (B_EV_CAP_TYPE == EV_CAP_NO_GAIN)
    {
        return 0;
    }

    return MAX_TOTAL_EVS;
}
