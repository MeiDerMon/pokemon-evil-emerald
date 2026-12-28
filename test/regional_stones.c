#include "global.h"
#include "daycare.h"
#include "pokemon.h"
#include "test/test.h"

static enum Species UseStone(enum Species species, enum Item stone)
{
    struct Pokemon mon;

    CreateMon(&mon, species, 50, 0, OTID_STRUCT_PLAYER_ID);
    return GetEvolutionTargetSpecies(&mon, EVO_MODE_ITEM_USE, stone, NULL, NULL, CHECK_EVO);
}

TEST("Regional stones: an original Pokémon becomes its regional form")
{
    enum Species species, target;
    enum Item stone;

    PARAMETRIZE { species = SPECIES_RAICHU;     stone = ITEM_ALOLA_STONE;  target = SPECIES_RAICHU_ALOLA; }
    PARAMETRIZE { species = SPECIES_EXEGGUTOR;  stone = ITEM_ALOLA_STONE;  target = SPECIES_EXEGGUTOR_ALOLA; }
    PARAMETRIZE { species = SPECIES_MAROWAK;    stone = ITEM_ALOLA_STONE;  target = SPECIES_MAROWAK_ALOLA; }
    PARAMETRIZE { species = SPECIES_WEEZING;    stone = ITEM_GALAR_STONE;  target = SPECIES_WEEZING_GALAR; }
    PARAMETRIZE { species = SPECIES_MR_MIME;    stone = ITEM_GALAR_STONE;  target = SPECIES_MR_MIME_GALAR; }
    PARAMETRIZE { species = SPECIES_FARFETCHD;  stone = ITEM_GALAR_STONE;  target = SPECIES_FARFETCHD_GALAR; }
    PARAMETRIZE { species = SPECIES_CORSOLA;    stone = ITEM_GALAR_STONE;  target = SPECIES_CORSOLA_GALAR; }
    PARAMETRIZE { species = SPECIES_STUNFISK;   stone = ITEM_GALAR_STONE;  target = SPECIES_STUNFISK_GALAR; }
    PARAMETRIZE { species = SPECIES_ARTICUNO;   stone = ITEM_GALAR_STONE;  target = SPECIES_ARTICUNO_GALAR; }
    PARAMETRIZE { species = SPECIES_ZAPDOS;     stone = ITEM_GALAR_STONE;  target = SPECIES_ZAPDOS_GALAR; }
    PARAMETRIZE { species = SPECIES_MOLTRES;    stone = ITEM_GALAR_STONE;  target = SPECIES_MOLTRES_GALAR; }
    PARAMETRIZE { species = SPECIES_TYPHLOSION; stone = ITEM_HISUI_STONE;  target = SPECIES_TYPHLOSION_HISUI; }
    PARAMETRIZE { species = SPECIES_SAMUROTT;   stone = ITEM_HISUI_STONE;  target = SPECIES_SAMUROTT_HISUI; }
    PARAMETRIZE { species = SPECIES_DECIDUEYE;  stone = ITEM_HISUI_STONE;  target = SPECIES_DECIDUEYE_HISUI; }
    PARAMETRIZE { species = SPECIES_LILLIGANT;  stone = ITEM_HISUI_STONE;  target = SPECIES_LILLIGANT_HISUI; }
    PARAMETRIZE { species = SPECIES_BRAVIARY;   stone = ITEM_HISUI_STONE;  target = SPECIES_BRAVIARY_HISUI; }
    PARAMETRIZE { species = SPECIES_SLIGGOO;    stone = ITEM_HISUI_STONE;  target = SPECIES_SLIGGOO_HISUI; }
    PARAMETRIZE { species = SPECIES_GOODRA;     stone = ITEM_HISUI_STONE;  target = SPECIES_GOODRA_HISUI; }
    PARAMETRIZE { species = SPECIES_AVALUGG;    stone = ITEM_HISUI_STONE;  target = SPECIES_AVALUGG_HISUI; }
    PARAMETRIZE { species = SPECIES_QWILFISH;   stone = ITEM_HISUI_STONE;  target = SPECIES_QWILFISH_HISUI; }
    PARAMETRIZE { species = SPECIES_TAUROS;     stone = ITEM_PALDEA_STONE; target = SPECIES_TAUROS_PALDEA_COMBAT; }
    PARAMETRIZE { species = SPECIES_TAUROS_PALDEA_COMBAT; stone = ITEM_WATER_STONE; target = SPECIES_TAUROS_PALDEA_AQUA; }
    PARAMETRIZE { species = SPECIES_TAUROS_PALDEA_COMBAT; stone = ITEM_FIRE_STONE;  target = SPECIES_TAUROS_PALDEA_BLAZE; }

    EXPECT_EQ(UseStone(species, stone), target);
}

TEST("Regional stones: they do nothing on earlier stages, complete regional lines and regional forms")
{
    enum Species species;
    enum Item stone;

    PARAMETRIZE { species = SPECIES_QUILAVA;              stone = ITEM_HISUI_STONE; }
    PARAMETRIZE { species = SPECIES_PIKACHU;              stone = ITEM_ALOLA_STONE; }
    PARAMETRIZE { species = SPECIES_GROWLITHE;            stone = ITEM_HISUI_STONE; }
    PARAMETRIZE { species = SPECIES_ARCANINE;             stone = ITEM_HISUI_STONE; }
    PARAMETRIZE { species = SPECIES_TYPHLOSION;           stone = ITEM_GALAR_STONE; }
    PARAMETRIZE { species = SPECIES_TYPHLOSION_HISUI;     stone = ITEM_HISUI_STONE; }
    PARAMETRIZE { species = SPECIES_TAUROS;               stone = ITEM_WATER_STONE; }
    PARAMETRIZE { species = SPECIES_TAUROS_PALDEA_AQUA;   stone = ITEM_FIRE_STONE; }
    PARAMETRIZE { species = SPECIES_TAUROS_PALDEA_BLAZE;  stone = ITEM_WATER_STONE; }

    EXPECT_EQ(UseStone(species, stone), SPECIES_NONE);
}

TEST("Regional stones: the original is not a pre-evolution of the regional form")
{
    EXPECT_EQ(GetSpeciesPreEvolution(SPECIES_TYPHLOSION_HISUI), SPECIES_QUILAVA);
    EXPECT_EQ(GetSpeciesPreEvolution(SPECIES_GOODRA_HISUI), SPECIES_SLIGGOO_HISUI);
    EXPECT_EQ(GetSpeciesPreEvolution(SPECIES_CORSOLA_GALAR), SPECIES_NONE);
    EXPECT_EQ(GetEggSpecies(SPECIES_SIRFETCHD), SPECIES_FARFETCHD_GALAR);
}

// The stones are the only evolutions that keep the Pokédex number. IsRegionalStoneEvolution relies on this.
TEST("Regional stones: every evolution within a species uses a stone")
{
    for (enum Species species = SPECIES_NONE + 1; species < NUM_SPECIES; species++)
    {
        if (!IsSpeciesEnabled(species))
            continue;

        const struct Evolution *evolutions = GetSpeciesEvolutions(species);

        for (u32 i = 0; evolutions != NULL && evolutions[i].method != EVOLUTIONS_END; i++)
        {
            if (IsRegionalStoneEvolution(species, evolutions[i].targetSpecies))
                EXPECT_EQ(evolutions[i].method, EVO_ITEM);
        }
    }
}
