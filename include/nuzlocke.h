#ifndef GUARD_NUZLOCKE_H
#define GUARD_NUZLOCKE_H

#include "pokemon_storage_system.h"

#define NUZLOCKE_GRAVEYARD_BOX (TOTAL_BOXES_COUNT - 1)

bool32 IsNuzlockeLocationUsed(u32 mapSec);
bool32 IsNuzlockeDupe(enum Species species);
void NuzlockeTrackObtainedSpecies(enum Species species);
void NuzlockeTrackBattleStart(void);
void NuzlockeTrackSentOut(enum BattlerId battler);
void NuzlockeTrackFaint(enum BattlerId battler);
void NuzlockeTrackCatch(struct Pokemon *mon);
u32 GetNuzlockeBallThrowableState(void);
bool32 IsNuzlockeDead(struct BoxPokemon *boxMon);
void TryUpdateNuzlockeGraveyard(void);
bool32 IsNuzlockeGameOver(void);
void TrySaveNuzlockeGameOver(void);

#endif // GUARD_NUZLOCKE_H
