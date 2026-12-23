#ifndef GUARD_NUZLOCKE_H
#define GUARD_NUZLOCKE_H

bool32 IsNuzlockeLocationUsed(u32 mapSec);
bool32 IsNuzlockeDupe(enum Species species);
void NuzlockeTrackBattleStart(void);
void NuzlockeTrackSentOut(enum BattlerId battler);
void NuzlockeTrackFaint(enum BattlerId battler);
void NuzlockeTrackCatch(struct Pokemon *mon);

#endif // GUARD_NUZLOCKE_H
