#include "global.h"
#include "nuzlocke.h"
#include "pokedex.h"
#include "pokemon.h"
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
