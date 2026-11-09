#include "global.h"
#include "bg.h"
#include "field_player_avatar.h"
#include "field_screen_effect.h"
#include "event_object_movement.h"
#include "gpu_regs.h"
#include "main.h"
#include "malloc.h"
#include "menu_helpers.h"
#include "menu.h"
#include "overworld.h"
#include "palette.h"
#include "constants/rgb.h"
#include "scanline_effect.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text_window.h"
#include "gba/m4a_internal.h"

// Menu items
enum
{
    MENUITEM_SKINTONE = 0,
    MENUITEM_HAIRCOLOR,
    MENUITEM_OUTFIT,
    MENUITEM_CANCEL,
    MENUITEM_COUNT
};

// Window Ids
enum
{
    WIN_TEXT_APPEARANCE,
    WIN_OPTIONS
};

// RAM symbols
struct AppearanceMenu
{
    u16 option[MENUITEM_COUNT];
    u16 cursorPos;
    u8 loadState;
    u8 state;
    u8 loadPaletteState;
};

u8 spriteId;
u8 clothesSpriteId;

static EWRAM_DATA struct AppearanceMenu *sAppearanceMenuPtr = NULL;

//Function Declarataions
static void MainCB2(void);
static void VBlankCB(void);
static void AppearanceMenu_InitCallbacks(void);
static void AppearanceMenu_SetVBlankCallback(void);
static void CB2_AppearanceMenu(void);
static void SetAppearanceMenuTask(void);
static void InitAppearanceMenuBg(void);
static void AppearanceMenu_PickSwitchCancel(void);
static void AppearanceMenu_ResetSpriteData(void);
static bool8 LoadAppearanceMenuPalette(void);
static void Task_AppearanceMenu(u8 taskId);
static u8 AppearanceMenu_ProcessInput(void);
static void DisplayAppearanceMenuString(u8 selection);
static void CloseAndSaveAppearanceMenu(u8 taskId);
static void PrintAppearanceMenuHeader(void);
static void DrawAppearanceMenuBg(void);
static void LoadAppearanceMenuItemNames(void);
static void UpdateSettingSelectionDisplay(u16 selection);
static void DisplayPlayerIcon(u8 skinTone, u8 hairColor);

// Data Definitions
static const struct WindowTemplate sAppearanceMenuWinTemplates[] =
{
    {
        .bg = 1,
        .tilemapLeft = 2,
        .tilemapTop = 3,
        .width = 26,
        .height = 2,
        .paletteNum = 1,
        .baseBlock = 2
    },
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 7,
        .width = 26,
        .height = 12,
        .paletteNum = 1,
        .baseBlock = 0x36
    },
    {
        .bg = 2,
        .tilemapLeft = 0,
        .tilemapTop = 0,
        .width = 30,
        .height = 2,
        .paletteNum = 15,
        .baseBlock = 0x16e
    },
    DUMMY_WIN_TEMPLATE
};

static const struct BgTemplate sAppearanceMenuBgTemplates[] =
{
   {
       .bg = 1,
       .charBaseIndex = 1,
       .mapBaseIndex = 30,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 0,
       .baseTile = 0
   },
   {
       .bg = 0,
       .charBaseIndex = 1,
       .mapBaseIndex = 31,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 1,
       .baseTile = 0
   },
   {
       .bg = 2,
       .charBaseIndex = 1,
       .mapBaseIndex = 29,
       .screenSize = 0,
       .paletteMode = 0,
       .priority = 2,
       .baseTile = 0
   },
};

// using same palette as option menu
static const u16 sAppearanceMenuPalette[] = INCGFX_U16("graphics/interface/option_menu_text.pal", ".gbapal");

static const u8 *const sAppearanceMenuItemsNames[MENUITEM_COUNT] =
{
    [MENUITEM_SKINTONE]    = gText_SkinTone,
    [MENUITEM_HAIRCOLOR]   = gText_HairColor,
    [MENUITEM_OUTFIT]      = gText_Outfit,
    [MENUITEM_CANCEL]      = gText_OptionMenuCancel,
};

static const u8 *const sSkinToneOptions[SKIN_TONE_COUNT] =
{
    gText_SkinToneLight,
    gText_SkinToneLightMedium,
    gText_SkinToneMedium,
    gText_SkinToneMediumDeep,
    gText_SkinToneDeep
};

static const u8 *const sHairColorOptions[HAIR_COLOR_COUNT] =
{
    gText_HairColorPewter,
    gText_HairColorBlackthorn,
    gText_HairColorNewBark,
    gText_HairColorMahogany,
    gText_HairColorDefault,
    gText_HairColorAshBrown,
    gText_HairColorGoldenrod,
    gText_HairColorEcruteak,
    gText_HairColorAshBlonde,
    gText_HairColorSaffron,
    gText_HairColorVermilion,
    gText_HairColorCerulean,
    gText_HairColorFuchsia,
    gText_HairColorViridian,
    gText_HairColorLavender,
    gText_HairColorCinnabar,
    gText_HairColorCeladon
};

static const u8 *const sOutfits[] =
{
    gText_Outfit1,
    gText_Outfit2,
    gText_Outfit3
};

static const u16 sAppearanceMenuItemCounts[MENUITEM_COUNT] = {SKIN_TONE_COUNT, HAIR_COLOR_COUNT, OUTFIT_COUNT, 0};

static const u8 sAppearanceMenuPickSwitchCancelTextColor[] = {TEXT_DYNAMIC_COLOR_6, TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY};
static const u8 sAppearanceMenuTextColor[] = {TEXT_COLOR_TRANSPARENT, TEXT_COLOR_LIGHT_RED, TEXT_COLOR_RED};

// Functions
static void MainCB2(void)
{
    RunTasks();
    AnimateSprites();
    BuildOamBuffer();
    UpdatePaletteFade();
}

static void VBlankCB(void)
{
    LoadOam();
    ProcessSpriteCopyRequests();
    TransferPlttBuffer();
}

void CB2_InitAppearanceMenu(void)
{
    u8 i;

    if (gMain.savedCallback == NULL)
        gMain.savedCallback = CB2_ReturnToFieldWithOpenMenu;
    sAppearanceMenuPtr = AllocZeroed(sizeof(struct AppearanceMenu));
    sAppearanceMenuPtr->loadState = 0;
    sAppearanceMenuPtr->loadPaletteState = 0;
    sAppearanceMenuPtr->state = 0;
    sAppearanceMenuPtr->cursorPos = 0;
    sAppearanceMenuPtr->option[MENUITEM_SKINTONE] = gSaveBlock2Ptr->skinTone;
    sAppearanceMenuPtr->option[MENUITEM_HAIRCOLOR] = gSaveBlock2Ptr->hairColor;
    sAppearanceMenuPtr->option[MENUITEM_OUTFIT] = gSaveBlock2Ptr->outfit;

    spriteId = MAX_SPRITES;
    clothesSpriteId = MAX_SPRITES;

    for (i = 0; i < MENUITEM_COUNT - 1; i++)
    {
        if (sAppearanceMenuPtr->option[i] > (sAppearanceMenuItemCounts[i]) - 1)
            sAppearanceMenuPtr->option[i] = 0;
    }
    SetMainCallback2(CB2_AppearanceMenu);
}

static void AppearanceMenu_InitCallbacks(void)
{
    SetVBlankCallback(NULL);
    SetHBlankCallback(NULL);
}

static void AppearanceMenu_SetVBlankCallback(void)
{
    SetVBlankCallback(VBlankCB);
}

static void CB2_AppearanceMenu(void)
{
    u8 i, state;
    state = sAppearanceMenuPtr->state;
    switch (state)
    {
    case 0:
        AppearanceMenu_InitCallbacks();
        break;
    case 1:
        InitAppearanceMenuBg();
        break;
    case 2:
        AppearanceMenu_ResetSpriteData();
        break;
    case 3:
        if (LoadAppearanceMenuPalette() != TRUE)
            return;
        break;
    case 4:
        PrintAppearanceMenuHeader();
        break;
    case 5:
        DrawAppearanceMenuBg();
        break;
    case 6:
        LoadAppearanceMenuItemNames();
        break;
    case 7:
        for (i = 0; i < MENUITEM_COUNT; i++)
            DisplayAppearanceMenuString(i);
        break;
    case 8:
        UpdateSettingSelectionDisplay(sAppearanceMenuPtr->cursorPos);
        break;
    case 9:
        AppearanceMenu_PickSwitchCancel();
        break;
    default:
        SetAppearanceMenuTask();
		break;
    }
    sAppearanceMenuPtr->state++;
}

static void SetAppearanceMenuTask(void)
{
    CreateTask(Task_AppearanceMenu, 0);
    SetMainCallback2(MainCB2);
}

static void InitAppearanceMenuBg(void)
{
    void *dest = (void *)VRAM;
    DmaClearLarge16(3, dest, VRAM_SIZE, 0x1000);
    DmaClear32(3, (void *)OAM, OAM_SIZE);
    DmaClear16(3, (void *)PLTT, PLTT_SIZE);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_MODE_0);
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sAppearanceMenuBgTemplates, ARRAY_COUNT(sAppearanceMenuBgTemplates));
    ChangeBgX(0, 0, 0);
    ChangeBgY(0, 0, 0);
    ChangeBgX(1, 0, 0);
    ChangeBgY(1, 0, 0);
    ChangeBgX(2, 0, 0);
    ChangeBgY(2, 0, 0);
    ChangeBgX(3, 0, 0);
    ChangeBgY(3, 0, 0);
    InitWindows(sAppearanceMenuWinTemplates);
    DeactivateAllTextPrinters();
    SetGpuReg(REG_OFFSET_BLDCNT, BLDCNT_TGT1_BG0 | BLDCNT_EFFECT_BLEND | BLDCNT_EFFECT_LIGHTEN);
    SetGpuReg(REG_OFFSET_BLDY, BLDCNT_TGT1_BG1);
    SetGpuReg(REG_OFFSET_WININ, WININ_WIN0_BG0);
    SetGpuReg(REG_OFFSET_WINOUT, WINOUT_WIN01_BG0 | WINOUT_WIN01_BG1 | WINOUT_WIN01_BG2 | WINOUT_WIN01_CLR);
    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_1D_MAP | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON);
    ShowBg(0);
    ShowBg(1);
    ShowBg(2);
};

static void AppearanceMenu_PickSwitchCancel(void)
{
    s32 x;
    x = 0xE4 - GetStringWidth(FONT_SMALL, gText_PickSwitchCancel, 0);
    FillWindowPixelBuffer(2, PIXEL_FILL(15));
    AddTextPrinterParameterized3(2, FONT_SMALL, x, 0, sAppearanceMenuPickSwitchCancelTextColor, 0, gText_PickSwitchCancel);
    PutWindowTilemap(2);
    CopyWindowToVram(2, COPYWIN_FULL);
}

static void AppearanceMenu_ResetSpriteData(void)
{
    ResetSpriteData();
    ResetPaletteFade();
    FreeAllSpritePalettes();
    ResetTasks();
    ScanlineEffect_Stop();
}

static bool8 LoadAppearanceMenuPalette(void)
{
    switch (sAppearanceMenuPtr->loadPaletteState)
    {
    case 0:
        LoadBgTiles(1, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, 0x1AA);
        break;
    case 1:
        LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
        break;
    case 2:
        LoadPalette(sAppearanceMenuPalette, BG_PLTT_ID(1), sizeof(sAppearanceMenuPalette));
        LoadPalette(GetTextWindowPalette(2), BG_PLTT_ID(15), PLTT_SIZE_4BPP);
        break;
    case 3:
        LoadStdWindowGfx(1, 0x1B3, BG_PLTT_ID(3));
        break;
    default:
        return TRUE;
    }
    sAppearanceMenuPtr->loadPaletteState++;
    return FALSE;
}

static void Task_AppearanceMenu(u8 taskId)
{
    switch (sAppearanceMenuPtr->loadState)
    {
    case 0:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0x10, 0, RGB_BLACK);
        AppearanceMenu_SetVBlankCallback();
        sAppearanceMenuPtr->loadState++;
        break;
    case 1:
        if (gPaletteFade.active)
            return;
        sAppearanceMenuPtr->loadState++;
        break;
    case 2:
        switch (AppearanceMenu_ProcessInput())
        {
        case 0:
            break;
        case 1:
            sAppearanceMenuPtr->loadState++;
            break;
        case 2:
            DisplayAppearanceMenuString(sAppearanceMenuPtr->cursorPos);
            break;
        case 3:
            UpdateSettingSelectionDisplay(sAppearanceMenuPtr->cursorPos);
            DisplayPlayerIcon(sAppearanceMenuPtr->option[MENUITEM_SKINTONE], sAppearanceMenuPtr->option[MENUITEM_HAIRCOLOR]);
            break;
        case 4:
            DisplayAppearanceMenuString(sAppearanceMenuPtr->cursorPos);
            break;
        }
        break;
    case 3:
        BeginNormalPaletteFade(PALETTES_ALL, 0, 0, 0x10, RGB_BLACK);
        sAppearanceMenuPtr->loadState++;
        break;
    case 4:
        if (gPaletteFade.active)
            return;
        sAppearanceMenuPtr->loadState++;
        break;
    case 5:
        CloseAndSaveAppearanceMenu(taskId);
        break;
    }
}

static u8 AppearanceMenu_ProcessInput(void)
{
    u16 current;
    u16 *curr;
    if (JOY_REPEAT(DPAD_RIGHT))
    {
        current = sAppearanceMenuPtr->option[(sAppearanceMenuPtr->cursorPos)];
        if (current == (sAppearanceMenuItemCounts[sAppearanceMenuPtr->cursorPos] - 1))
            sAppearanceMenuPtr->option[sAppearanceMenuPtr->cursorPos] = 0;
        else
            sAppearanceMenuPtr->option[sAppearanceMenuPtr->cursorPos] = current + 1;
            return 2;
    }
    else if (JOY_REPEAT(DPAD_LEFT))
    {
        curr = &sAppearanceMenuPtr->option[sAppearanceMenuPtr->cursorPos];
        if (*curr == 0)
            *curr = sAppearanceMenuItemCounts[sAppearanceMenuPtr->cursorPos] - 1;
        else
            --*curr;

        return 2;
    }
    else if (JOY_REPEAT(DPAD_UP))
    {
        if (sAppearanceMenuPtr->cursorPos == MENUITEM_SKINTONE)
            sAppearanceMenuPtr->cursorPos = MENUITEM_CANCEL;
        else
            sAppearanceMenuPtr->cursorPos = sAppearanceMenuPtr->cursorPos - 1;
        return 3;
    }
    else if (JOY_REPEAT(DPAD_DOWN))
    {
        if (sAppearanceMenuPtr->cursorPos == MENUITEM_CANCEL)
            sAppearanceMenuPtr->cursorPos = MENUITEM_SKINTONE;
        else
            sAppearanceMenuPtr->cursorPos = sAppearanceMenuPtr->cursorPos + 1;
        return 3;
    }
    else if (JOY_NEW(B_BUTTON) || JOY_NEW(A_BUTTON))
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

static void DisplayPlayerIcon(u8 skinTone, u8 hairColor)
{
    u16 playerGfxId;
    u16 playerClothesGfxId;

    playerGfxId = GetPlayerAvatarGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->playerGender);
    playerClothesGfxId = GetPlayerAvatarClothesGraphicsIdByStateIdAndGender(PLAYER_AVATAR_STATE_NORMAL, gSaveBlock2Ptr->playerGender);
    spriteId = CreateObjectGraphicsSprite(playerGfxId, SpriteCallbackDummy, 56, 37, 0);
    clothesSpriteId = CreateObjectGraphicsSprite(playerClothesGfxId, SpriteCallbackDummy, 56, 37, 0);
    gSprites[spriteId].oam.priority = 3;
    gSprites[clothesSpriteId].oam.priority = 3;
    gSprites[spriteId].oam.paletteNum = *GetPlayerSkinHairPalette(gSaveBlock2Ptr->playerGender);
    gSprites[clothesSpriteId].oam.paletteNum = *GetPlayerClothesPalette(gSaveBlock2Ptr->playerGender);
    StartSpriteAnim(&gSprites[spriteId], ANIM_STD_GO_SOUTH);
    StartSpriteAnim(&gSprites[clothesSpriteId], ANIM_STD_GO_SOUTH);
}

static void DisplayAppearanceMenuString(u8 selection)
{
    u8 dst[3];
    u8 x, y;

    memcpy(dst, sAppearanceMenuTextColor, 3);
    x = 0x72;
    y = ((GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT) - 1) * selection) + 2;
    FillWindowPixelRect(1, 1, x, y, 0x60, GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT));

    switch (selection)
    {
    case MENUITEM_SKINTONE:
        AddTextPrinterParameterized3(1, FONT_NORMAL, x, y, dst, -1, sSkinToneOptions[sAppearanceMenuPtr->option[selection]]);
        break;
    case MENUITEM_HAIRCOLOR:
        AddTextPrinterParameterized3(1, FONT_NORMAL, x, y, dst, -1, sHairColorOptions[sAppearanceMenuPtr->option[selection]]);
        break;
    case MENUITEM_OUTFIT:
        AddTextPrinterParameterized3(1, FONT_NORMAL, x, y, dst, -1, sOutfits[sAppearanceMenuPtr->option[selection]]);
        break;
    default:
        break;
    }
    PutWindowTilemap(1);
    CopyWindowToVram(1, COPYWIN_FULL);
}

static void CloseAndSaveAppearanceMenu(u8 taskId)
{
    gFieldCallback = FieldCB_DefaultWarpExit;
    SetMainCallback2(gMain.savedCallback);
    FreeAllWindowBuffers();
    gSaveBlock2Ptr->skinTone = sAppearanceMenuPtr->option[MENUITEM_SKINTONE];
    gSaveBlock2Ptr->hairColor = sAppearanceMenuPtr->option[MENUITEM_HAIRCOLOR];
    gSaveBlock2Ptr->outfit = sAppearanceMenuPtr->option[MENUITEM_OUTFIT];
    FREE_AND_SET_NULL(sAppearanceMenuPtr);
    DestroyTask(taskId);
}

static void PrintAppearanceMenuHeader(void)
{
    FillWindowPixelBuffer(0, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_TEXT_APPEARANCE, FONT_NORMAL, gText_Appearance, 8, 1, TEXT_SKIP_DRAW, NULL);
    PutWindowTilemap(0);
    CopyWindowToVram(0, COPYWIN_FULL);
}

static void DrawAppearanceMenuBg(void)
{
    u8 h;
    h = 2;

    FillBgTilemapBufferRect(1, 0x1B3, 1, 2, 1, 1, 3);
    FillBgTilemapBufferRect(1, 0x1B4, 2, 2, 0x1B, 1, 3);
    FillBgTilemapBufferRect(1, 0x1B5, 0x1C, 2, 1, 1, 3);
    FillBgTilemapBufferRect(1, 0x1B6, 1, 3, 1, h, 3);
    FillBgTilemapBufferRect(1, 0x1B8, 0x1C, 3, 1, h, 3);
    FillBgTilemapBufferRect(1, 0x1B9, 1, 5, 1, 1, 3);
    FillBgTilemapBufferRect(1, 0x1BA, 2, 5, 0x1B, 1, 3);
    FillBgTilemapBufferRect(1, 0x1BB, 0x1C, 5, 1, 1, 3);
    FillBgTilemapBufferRect(1, 0x1AA, 1, 6, 1, 1, h);
    FillBgTilemapBufferRect(1, 0x1AB, 2, 6, 0x1A, 1, h);
    FillBgTilemapBufferRect(1, 0x1AC, 0x1C, 6, 1, 1, h);
    FillBgTilemapBufferRect(1, 0x1AD, 1, 7, 1, 0x10, h);
    FillBgTilemapBufferRect(1, 0x1AF, 0x1C, 7, 1, 0x10, h);
    FillBgTilemapBufferRect(1, 0x1B0, 1, 0x13, 1, 1, h);
    FillBgTilemapBufferRect(1, 0x1B1, 2, 0x13, 0x1A, 1, h);
    FillBgTilemapBufferRect(1, 0x1B2, 0x1C, 0x13, 1, 1, h);
    CopyBgTilemapBufferToVram(1);
}

static void LoadAppearanceMenuItemNames(void)
{
    u8 i;

    FillWindowPixelBuffer(1, PIXEL_FILL(1));
    for (i = 0; i < MENUITEM_COUNT; i++)
    {
        AddTextPrinterParameterized(WIN_OPTIONS, FONT_NORMAL, sAppearanceMenuItemsNames[i], 8, (u8)((i * (GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT))) + 2) - i, TEXT_SKIP_DRAW, NULL);
    }
}

static void UpdateSettingSelectionDisplay(u16 selection)
{
    u16 maxLetterHeight, y;

    maxLetterHeight = GetFontAttribute(FONT_NORMAL, FONTATTR_MAX_LETTER_HEIGHT);
    y = selection * (maxLetterHeight - 1) + 0x3A;
    SetGpuReg(REG_OFFSET_WIN0V, WIN_RANGE(y, y + maxLetterHeight));
    SetGpuReg(REG_OFFSET_WIN0H, WIN_RANGE(0x10, 0xE0));
}

