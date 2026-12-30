#ifndef GUARD_TRAINER_H
#define GUARD_TRAINER_H

#include "constants/global.h"
#include "constants/trainers.h"
#include "link.h"

enum TrainerPicID GetPlayerTrainerPic(enum Gender gender, enum GameVersion version);


static inline u16 GetTrainerPicTag(enum TrainerPicID trainerPicId, bool32 isFrontPic)
{
    return isFrontPic ? trainerPicId : TRAINER_PIC_COUNT + trainerPicId;
}

static inline u16 GetPlayerClothesPicTag(enum TrainerPicID trainerPicId, bool32 isFrontPic)
{
    return isFrontPic ? TRAINER_PIC_COUNT * 2 : TRAINER_PIC_COUNT * 2 + 1;
}

// any two link trainers may have the same trainer pic IDs but different color palettes, so all link players'
// pic tags are defined like so:
static inline u16 GetLinkTrainerPicTag(enum TrainerPicID trainerPicId, bool32 isFrontPic, s32 linkBattlerId)
{
    assertf(linkBattlerId >= 0 && linkBattlerId < MAX_LINK_PLAYERS, "invalid link player id %d", linkBattlerId);
    s32 offset = linkBattlerId + 1;
    return isFrontPic ? TRAINER_PIC_COUNT * 2 + offset : TRAINER_PIC_COUNT * 2 + offset + 1;
}

static inline u16 GetLinkTrainerClothesPicTag(enum TrainerPicID trainerPicId, bool32 isFrontPic, s32 linkBattlerId)
{
    assertf(linkBattlerId >= 0 && linkBattlerId < MAX_LINK_PLAYERS, "invalid link player id %d", linkBattlerId);
    s32 offset = linkBattlerId + MAX_LINK_PLAYERS + 1;
    return isFrontPic ? TRAINER_PIC_COUNT * 2 + offset : TRAINER_PIC_COUNT * 2 + offset + 1;
}

#endif // GUARD_TRAINER_H
