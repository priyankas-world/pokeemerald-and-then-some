// adapted from berry_pouch.h in pokefirered-expansion (https://github.com/cawtds/pokefirered-expansion)
#ifndef GUARD_BERRY_POUCH_H
#define GUARD_BERRY_POUCH_H

#include "task.h"
#include "main.h"

enum BerryPouchType
{
    BERRYPOUCH_FROMFIELD,
    BERRYPOUCH_FROMPARTYGIVE,
    BERRYPOUCH_FROMMARTSELL,
    BERRYPOUCH_FROMPOKEMONSTORAGEPC,
    BERRYPOUCH_FROMBATTLE,
    BERRYPOUCH_FROMBERRYCRUSH,
    BERRYPOUCH_FROMBERRYTREE,
    BERRYPOUCH_NA
};

struct BerryPouchMenu
{
    MainCallback newScreenCallback;
    u16 indicatorOffset;
    u8 indicatorTaskId;
    u8 listMenuNumItems;
    u8 listMenuMaxShown;
    u8 itemMenuIconId;
    u8 itemSpriteIds[2];
    u8 ALIGNED(4) bg1TilemapBuffer[BG_SCREEN_SIZE];
    s16 data[4];
};

extern struct BerryPouchMenu *gBerryPouchMenu;

struct BerryPouchPosition
{
    MainCallback savedCallback;
    u8 type;
    u8 allowSelect;
    u8 unused_06;
    u16 listMenuSelectedRow;
    u16 listMenuScrollOffset;
};

extern struct BerryPouchPosition sBerryPouchPosition;

void BerryPouch_StartFadeToExitCallback(u8 taskId);
void BerryPouch_SetExitCallback(void (*newScreenCallback)(void));
void InitBerryPouch(enum BerryPouchType type, void (*savedCallback)(void), u8 allowSelect);
void DisplayItemMessageInBerryPouch(u8 taskId, u8 fontId, const u8 *str, TaskFunc followUpFunc);
void Task_BerryPouch_DestroyDialogueWindowAndRefreshListMenu(u8 taskId);
void BerryPouch_CursorResetToTop(void);

#endif //GUARD_BERRY_POUCH_H
