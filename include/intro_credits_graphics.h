#ifndef GUARD_INTRO_CREDITS_GRAPHICS_H
#define GUARD_INTRO_CREDITS_GRAPHICS_H

/*
    The graphics here are used by both the second scene of the intro
    and the credit sequence, where the player bikes along a grassy path.

    These graphics are placed in graphics/intro/scene_2 to keep
    all of the intro graphics files together, though it includes
    the related graphics that are used only by the credits.
*/

#define TAG_BICYCLE 1001
#define TAG_BRENDAN 1002
#define TAG_MAY     1003
#define TAG_FLYGON_LATIOS  1004
#define TAG_FLYGON_LATIAS  1005

// States for gIntroCredits_MovingSceneryState
enum {
    INTROCRED_SCENERY_NORMAL,
    INTROCRED_SCENERY_DESTROY,
    INTROCRED_SCENERY_FROZEN,
};

// Scenes for the Credits sequence
enum {
    SCENE_OCEAN_MORNING,
    SCENE_OCEAN_SUNSET,
    SCENE_FOREST_RIVAL_ARRIVE,
    SCENE_FOREST_CATCH_RIVAL,
    SCENE_CITY_NIGHT,
};

extern u16 gIntroCredits_MovingSceneryVBase;
extern s16 gIntroCredits_MovingSceneryVOffset;
extern s16 gIntroCredits_MovingSceneryState;

extern const struct CompressedSpriteSheet gSpriteSheet_IntroBrendan[];
extern const struct CompressedSpriteSheet gSpriteSheet_IntroMay[];
extern const struct CompressedSpriteSheet gSpriteSheet_IntroBicycle[];
extern const struct CompressedSpriteSheet gSpriteSheet_IntroFlygon[];
extern const struct SpritePalette gSpritePalettes_IntroPlayerFlygon[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsBrendan[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsMay[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsBicycle[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsBicycle_May[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsRivalBrendan[];
extern const struct CompressedSpriteSheet gSpriteSheet_CreditsRivalMay[];
extern const struct SpritePalette gSpritePalettes_Credits[];
extern const struct SpritePalette gSpritePalettes_Credits_PlayerBrendan[];
extern const struct SpritePalette gSpritePalettes_Credits_PlayerMay[];

void LoadIntroPart2Graphics(u8 scenery);
void SetIntroPart2BgCnt(u8 scenery);
void LoadCreditsSceneGraphics(u8 scene);
void SetCreditsSceneBgCnt(u8 scene);
u8 CreateBicycleBgAnimationTask(u8 mode, u16 bg1Speed, u16 bg2Speed, u16 bg3Speed);
void CycleSceneryPalette(u8 mode);
u8 CreateIntroBrendanSprite(s16 x, s16 y);
u8 CreateIntroMaySprite(s16 x, s16 y);
u8 CreateIntroFlygonSprite(s16 x, s16 y);

static const u16 sMayPal_1a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_1a.pal", ".gbapal");
static const u16 sMayPal_1b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_1b.pal", ".gbapal");
static const u16 sMayPal_1c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_1c.pal", ".gbapal");
static const u16 sMayPal_1d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_1d.pal", ".gbapal");
static const u16 sMayPal_1e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_1e.pal", ".gbapal");
static const u16 sMayPal_2a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_2a.pal", ".gbapal");
static const u16 sMayPal_2b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_2b.pal", ".gbapal");
static const u16 sMayPal_2c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_2c.pal", ".gbapal");
static const u16 sMayPal_2d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_2d.pal", ".gbapal");
static const u16 sMayPal_2e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_2e.pal", ".gbapal");
static const u16 sMayPal_3a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_3a.pal", ".gbapal");
static const u16 sMayPal_3b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_3b.pal", ".gbapal");
static const u16 sMayPal_3c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_3c.pal", ".gbapal");
static const u16 sMayPal_3d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_3d.pal", ".gbapal");
static const u16 sMayPal_3e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_3e.pal", ".gbapal");
static const u16 sMayPal_4a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_4a.pal", ".gbapal");
static const u16 sMayPal_4b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_4b.pal", ".gbapal");
static const u16 sMayPal_4c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_4c.pal", ".gbapal");
static const u16 sMayPal_4d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_4d.pal", ".gbapal");
static const u16 sMayPal_4e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_4e.pal", ".gbapal");
static const u16 sMayPal_5a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_5a.pal", ".gbapal");
static const u16 sMayPal_5b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_5b.pal", ".gbapal");
static const u16 sMayPal_5c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_5c.pal", ".gbapal");
static const u16 sMayPal_5d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_5d.pal", ".gbapal");
static const u16 sMayPal_5e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_5e.pal", ".gbapal");
static const u16 sMayPal_6a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_6a.pal", ".gbapal");
static const u16 sMayPal_6b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_6b.pal", ".gbapal");
static const u16 sMayPal_6c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_6c.pal", ".gbapal");
static const u16 sMayPal_6d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_6d.pal", ".gbapal");
static const u16 sMayPal_6e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_6e.pal", ".gbapal");
static const u16 sMayPal_7a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_7a.pal", ".gbapal");
static const u16 sMayPal_7b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_7b.pal", ".gbapal");
static const u16 sMayPal_7c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_7c.pal", ".gbapal");
static const u16 sMayPal_7d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_7d.pal", ".gbapal");
static const u16 sMayPal_7e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_7e.pal", ".gbapal");
static const u16 sMayPal_8a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_8a.pal", ".gbapal");
static const u16 sMayPal_8b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_8b.pal", ".gbapal");
static const u16 sMayPal_8c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_8c.pal", ".gbapal");
static const u16 sMayPal_8d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_8d.pal", ".gbapal");
static const u16 sMayPal_8e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_8e.pal", ".gbapal");
static const u16 sMayPal_9a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_9a.pal", ".gbapal");
static const u16 sMayPal_9b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_9b.pal", ".gbapal");
static const u16 sMayPal_9c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_9c.pal", ".gbapal");
static const u16 sMayPal_9d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_9d.pal", ".gbapal");
static const u16 sMayPal_9e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_9e.pal", ".gbapal");
static const u16 sMayPal_10a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_10a.pal", ".gbapal");
static const u16 sMayPal_10b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_10b.pal", ".gbapal");
static const u16 sMayPal_10c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_10c.pal", ".gbapal");
static const u16 sMayPal_10d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_10d.pal", ".gbapal");
static const u16 sMayPal_10e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_10e.pal", ".gbapal");
static const u16 sMayPal_11a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_11a.pal", ".gbapal");
static const u16 sMayPal_11b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_11b.pal", ".gbapal");
static const u16 sMayPal_11c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_11c.pal", ".gbapal");
static const u16 sMayPal_11d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_11d.pal", ".gbapal");
static const u16 sMayPal_11e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_11e.pal", ".gbapal");
static const u16 sMayPal_12a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_12a.pal", ".gbapal");
static const u16 sMayPal_12b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_12b.pal", ".gbapal");
static const u16 sMayPal_12c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_12c.pal", ".gbapal");
static const u16 sMayPal_12d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_12d.pal", ".gbapal");
static const u16 sMayPal_12e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_12e.pal", ".gbapal");
static const u16 sMayPal_13a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_13a.pal", ".gbapal");
static const u16 sMayPal_13b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_13b.pal", ".gbapal");
static const u16 sMayPal_13c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_13c.pal", ".gbapal");
static const u16 sMayPal_13d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_13d.pal", ".gbapal");
static const u16 sMayPal_13e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_13e.pal", ".gbapal");
static const u16 sMayPal_14a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_14a.pal", ".gbapal");
static const u16 sMayPal_14b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_14b.pal", ".gbapal");
static const u16 sMayPal_14c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_14c.pal", ".gbapal");
static const u16 sMayPal_14d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_14d.pal", ".gbapal");
static const u16 sMayPal_14e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_14e.pal", ".gbapal");
static const u16 sMayPal_15a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_15a.pal", ".gbapal");
static const u16 sMayPal_15b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_15b.pal", ".gbapal");
static const u16 sMayPal_15c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_15c.pal", ".gbapal");
static const u16 sMayPal_15d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_15d.pal", ".gbapal");
static const u16 sMayPal_15e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_15e.pal", ".gbapal");
static const u16 sMayPal_16a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_16a.pal", ".gbapal");
static const u16 sMayPal_16b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_16b.pal", ".gbapal");
static const u16 sMayPal_16c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_16c.pal", ".gbapal");
static const u16 sMayPal_16d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_16d.pal", ".gbapal");
static const u16 sMayPal_16e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_16e.pal", ".gbapal");
static const u16 sMayPal_17a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_17a.pal", ".gbapal");
static const u16 sMayPal_17b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_17b.pal", ".gbapal");
static const u16 sMayPal_17c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_17c.pal", ".gbapal");
static const u16 sMayPal_17d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_17d.pal", ".gbapal");
static const u16 sMayPal_17e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/may_17e.pal", ".gbapal");

static const u16 *const sMaySkinHairPalettes[SKIN_TONE_COUNT][HAIR_COLOR_COUNT] = {
    [SKIN_TONE_LIGHT] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sMayPal_6a,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sMayPal_5a,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sMayPal_4a,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sMayPal_11a,
        [HAIR_COLOR_DEFAULT]          = sMayPal_1a,
        [HAIR_COLOR_ASH_BROWN]        = sMayPal_10a,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sMayPal_2a,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sMayPal_3a,
        [HAIR_COLOR_ASH_BLONDE]       = sMayPal_9a,
        [HAIR_COLOR_SAFFRON_GINGER]   = sMayPal_7a,
        [HAIR_COLOR_VERMILION_AUBURN] = sMayPal_8a,
        [HAIR_COLOR_CERULEAN]         = sMayPal_12a,
        [HAIR_COLOR_FUCHSIA]          = sMayPal_13a,
        [HAIR_COLOR_VIRIDIAN]         = sMayPal_14a,
        [HAIR_COLOR_LAVENDER]         = sMayPal_15a,
        [HAIR_COLOR_CINNABAR]         = sMayPal_16a,
        [HAIR_COLOR_CELADON]          = sMayPal_17a
    },
    [SKIN_TONE_LIGHT_MEDIUM] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sMayPal_6b,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sMayPal_5b,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sMayPal_4b,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sMayPal_11b,
        [HAIR_COLOR_DEFAULT]          = sMayPal_1b,
        [HAIR_COLOR_ASH_BROWN]        = sMayPal_10b,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sMayPal_2b,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sMayPal_3b,
        [HAIR_COLOR_ASH_BLONDE]       = sMayPal_9b,
        [HAIR_COLOR_SAFFRON_GINGER]   = sMayPal_7b,
        [HAIR_COLOR_VERMILION_AUBURN] = sMayPal_8b,
        [HAIR_COLOR_CERULEAN]         = sMayPal_12b,
        [HAIR_COLOR_FUCHSIA]          = sMayPal_13b,
        [HAIR_COLOR_VIRIDIAN]         = sMayPal_14b,
        [HAIR_COLOR_LAVENDER]         = sMayPal_15b,
        [HAIR_COLOR_CINNABAR]         = sMayPal_16b,
        [HAIR_COLOR_CELADON]          = sMayPal_17b
    },
    [SKIN_TONE_MEDIUM] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sMayPal_6c,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sMayPal_5c,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sMayPal_4c,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sMayPal_11c,
        [HAIR_COLOR_DEFAULT]          = sMayPal_1c,
        [HAIR_COLOR_ASH_BROWN]        = sMayPal_10c,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sMayPal_2c,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sMayPal_3c,
        [HAIR_COLOR_ASH_BLONDE]       = sMayPal_9c,
        [HAIR_COLOR_SAFFRON_GINGER]   = sMayPal_7c,
        [HAIR_COLOR_VERMILION_AUBURN] = sMayPal_8c,
        [HAIR_COLOR_CERULEAN]         = sMayPal_12c,
        [HAIR_COLOR_FUCHSIA]          = sMayPal_13c,
        [HAIR_COLOR_VIRIDIAN]         = sMayPal_14c,
        [HAIR_COLOR_LAVENDER]         = sMayPal_15c,
        [HAIR_COLOR_CINNABAR]         = sMayPal_16c,
        [HAIR_COLOR_CELADON]          = sMayPal_17c
    },
    [SKIN_TONE_MEDIUM_DEEP] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sMayPal_6d,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sMayPal_5d,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sMayPal_4d,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sMayPal_11d,
        [HAIR_COLOR_DEFAULT]          = sMayPal_1d,
        [HAIR_COLOR_ASH_BROWN]        = sMayPal_10d,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sMayPal_2d,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sMayPal_3d,
        [HAIR_COLOR_ASH_BLONDE]       = sMayPal_9d,
        [HAIR_COLOR_SAFFRON_GINGER]   = sMayPal_7d,
        [HAIR_COLOR_VERMILION_AUBURN] = sMayPal_8d,
        [HAIR_COLOR_CERULEAN]         = sMayPal_12d,
        [HAIR_COLOR_FUCHSIA]          = sMayPal_13d,
        [HAIR_COLOR_VIRIDIAN]         = sMayPal_14d,
        [HAIR_COLOR_LAVENDER]         = sMayPal_15d,
        [HAIR_COLOR_CINNABAR]         = sMayPal_16d,
        [HAIR_COLOR_CELADON]          = sMayPal_17d
    },
    [SKIN_TONE_DEEP] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sMayPal_6e,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sMayPal_5e,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sMayPal_4e,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sMayPal_11e,
        [HAIR_COLOR_DEFAULT]          = sMayPal_1e,
        [HAIR_COLOR_ASH_BROWN]        = sMayPal_10e,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sMayPal_2e,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sMayPal_3e,
        [HAIR_COLOR_ASH_BLONDE]       = sMayPal_9e,
        [HAIR_COLOR_SAFFRON_GINGER]   = sMayPal_7e,
        [HAIR_COLOR_VERMILION_AUBURN] = sMayPal_8e,
        [HAIR_COLOR_CERULEAN]         = sMayPal_12e,
        [HAIR_COLOR_FUCHSIA]          = sMayPal_13e,
        [HAIR_COLOR_VIRIDIAN]         = sMayPal_14e,
        [HAIR_COLOR_LAVENDER]         = sMayPal_15e,
        [HAIR_COLOR_CINNABAR]         = sMayPal_16e,
        [HAIR_COLOR_CELADON]          = sMayPal_17e
    }
};

static const u16 sBrendanPal_1a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_1a.pal", ".gbapal");
static const u16 sBrendanPal_1b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_1b.pal", ".gbapal");
static const u16 sBrendanPal_1c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_1c.pal", ".gbapal");
static const u16 sBrendanPal_1d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_1d.pal", ".gbapal");
static const u16 sBrendanPal_1e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_1e.pal", ".gbapal");
static const u16 sBrendanPal_2a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_2a.pal", ".gbapal");
static const u16 sBrendanPal_2b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_2b.pal", ".gbapal");
static const u16 sBrendanPal_2c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_2c.pal", ".gbapal");
static const u16 sBrendanPal_2d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_2d.pal", ".gbapal");
static const u16 sBrendanPal_2e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_2e.pal", ".gbapal");
static const u16 sBrendanPal_3a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_3a.pal", ".gbapal");
static const u16 sBrendanPal_3b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_3b.pal", ".gbapal");
static const u16 sBrendanPal_3c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_3c.pal", ".gbapal");
static const u16 sBrendanPal_3d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_3d.pal", ".gbapal");
static const u16 sBrendanPal_3e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_3e.pal", ".gbapal");
static const u16 sBrendanPal_4a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_4a.pal", ".gbapal");
static const u16 sBrendanPal_4b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_4b.pal", ".gbapal");
static const u16 sBrendanPal_4c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_4c.pal", ".gbapal");
static const u16 sBrendanPal_4d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_4d.pal", ".gbapal");
static const u16 sBrendanPal_4e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_4e.pal", ".gbapal");
static const u16 sBrendanPal_5a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_5a.pal", ".gbapal");
static const u16 sBrendanPal_5b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_5b.pal", ".gbapal");
static const u16 sBrendanPal_5c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_5c.pal", ".gbapal");
static const u16 sBrendanPal_5d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_5d.pal", ".gbapal");
static const u16 sBrendanPal_5e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_5e.pal", ".gbapal");
static const u16 sBrendanPal_6a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_6a.pal", ".gbapal");
static const u16 sBrendanPal_6b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_6b.pal", ".gbapal");
static const u16 sBrendanPal_6c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_6c.pal", ".gbapal");
static const u16 sBrendanPal_6d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_6d.pal", ".gbapal");
static const u16 sBrendanPal_6e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_6e.pal", ".gbapal");
static const u16 sBrendanPal_7a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_7a.pal", ".gbapal");
static const u16 sBrendanPal_7b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_7b.pal", ".gbapal");
static const u16 sBrendanPal_7c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_7c.pal", ".gbapal");
static const u16 sBrendanPal_7d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_7d.pal", ".gbapal");
static const u16 sBrendanPal_7e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_7e.pal", ".gbapal");
static const u16 sBrendanPal_8a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_8a.pal", ".gbapal");
static const u16 sBrendanPal_8b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_8b.pal", ".gbapal");
static const u16 sBrendanPal_8c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_8c.pal", ".gbapal");
static const u16 sBrendanPal_8d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_8d.pal", ".gbapal");
static const u16 sBrendanPal_8e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_8e.pal", ".gbapal");
static const u16 sBrendanPal_9a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_9a.pal", ".gbapal");
static const u16 sBrendanPal_9b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_9b.pal", ".gbapal");
static const u16 sBrendanPal_9c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_9c.pal", ".gbapal");
static const u16 sBrendanPal_9d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_9d.pal", ".gbapal");
static const u16 sBrendanPal_9e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_9e.pal", ".gbapal");
static const u16 sBrendanPal_10a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_10a.pal", ".gbapal");
static const u16 sBrendanPal_10b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_10b.pal", ".gbapal");
static const u16 sBrendanPal_10c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_10c.pal", ".gbapal");
static const u16 sBrendanPal_10d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_10d.pal", ".gbapal");
static const u16 sBrendanPal_10e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_10e.pal", ".gbapal");
static const u16 sBrendanPal_11a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_11a.pal", ".gbapal");
static const u16 sBrendanPal_11b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_11b.pal", ".gbapal");
static const u16 sBrendanPal_11c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_11c.pal", ".gbapal");
static const u16 sBrendanPal_11d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_11d.pal", ".gbapal");
static const u16 sBrendanPal_11e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_11e.pal", ".gbapal");
static const u16 sBrendanPal_12a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_12a.pal", ".gbapal");
static const u16 sBrendanPal_12b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_12b.pal", ".gbapal");
static const u16 sBrendanPal_12c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_12c.pal", ".gbapal");
static const u16 sBrendanPal_12d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_12d.pal", ".gbapal");
static const u16 sBrendanPal_12e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_12e.pal", ".gbapal");
static const u16 sBrendanPal_13a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_13a.pal", ".gbapal");
static const u16 sBrendanPal_13b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_13b.pal", ".gbapal");
static const u16 sBrendanPal_13c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_13c.pal", ".gbapal");
static const u16 sBrendanPal_13d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_13d.pal", ".gbapal");
static const u16 sBrendanPal_13e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_13e.pal", ".gbapal");
static const u16 sBrendanPal_14a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_14a.pal", ".gbapal");
static const u16 sBrendanPal_14b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_14b.pal", ".gbapal");
static const u16 sBrendanPal_14c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_14c.pal", ".gbapal");
static const u16 sBrendanPal_14d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_14d.pal", ".gbapal");
static const u16 sBrendanPal_14e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_14e.pal", ".gbapal");
static const u16 sBrendanPal_15a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_15a.pal", ".gbapal");
static const u16 sBrendanPal_15b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_15b.pal", ".gbapal");
static const u16 sBrendanPal_15c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_15c.pal", ".gbapal");
static const u16 sBrendanPal_15d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_15d.pal", ".gbapal");
static const u16 sBrendanPal_15e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_15e.pal", ".gbapal");
static const u16 sBrendanPal_16a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_16a.pal", ".gbapal");
static const u16 sBrendanPal_16b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_16b.pal", ".gbapal");
static const u16 sBrendanPal_16c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_16c.pal", ".gbapal");
static const u16 sBrendanPal_16d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_16d.pal", ".gbapal");
static const u16 sBrendanPal_16e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_16e.pal", ".gbapal");
static const u16 sBrendanPal_17a[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_17a.pal", ".gbapal");
static const u16 sBrendanPal_17b[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_17b.pal", ".gbapal");
static const u16 sBrendanPal_17c[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_17c.pal", ".gbapal");
static const u16 sBrendanPal_17d[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_17d.pal", ".gbapal");
static const u16 sBrendanPal_17e[] = INCGFX_U16("graphics/intro/scene_2/player_palettes/brendan_17e.pal", ".gbapal");

static const u16 *const sBrendanSkinHairPalettes[SKIN_TONE_COUNT][HAIR_COLOR_COUNT] = {
    [SKIN_TONE_LIGHT] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sBrendanPal_6a,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sBrendanPal_5a,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sBrendanPal_4a,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sBrendanPal_11a,
        [HAIR_COLOR_DEFAULT]          = sBrendanPal_1a,
        [HAIR_COLOR_ASH_BROWN]        = sBrendanPal_10a,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sBrendanPal_2a,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sBrendanPal_3a,
        [HAIR_COLOR_ASH_BLONDE]       = sBrendanPal_9a,
        [HAIR_COLOR_SAFFRON_GINGER]   = sBrendanPal_7a,
        [HAIR_COLOR_VERMILION_AUBURN] = sBrendanPal_8a,
        [HAIR_COLOR_CERULEAN]         = sBrendanPal_12a,
        [HAIR_COLOR_FUCHSIA]          = sBrendanPal_13a,
        [HAIR_COLOR_VIRIDIAN]         = sBrendanPal_14a,
        [HAIR_COLOR_LAVENDER]         = sBrendanPal_15a,
        [HAIR_COLOR_CINNABAR]         = sBrendanPal_16a,
        [HAIR_COLOR_CELADON]          = sBrendanPal_17a
    },
    [SKIN_TONE_LIGHT_MEDIUM] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sBrendanPal_6b,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sBrendanPal_5b,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sBrendanPal_4b,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sBrendanPal_11b,
        [HAIR_COLOR_DEFAULT]          = sBrendanPal_1b,
        [HAIR_COLOR_ASH_BROWN]        = sBrendanPal_10b,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sBrendanPal_2b,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sBrendanPal_3b,
        [HAIR_COLOR_ASH_BLONDE]       = sBrendanPal_9b,
        [HAIR_COLOR_SAFFRON_GINGER]   = sBrendanPal_7b,
        [HAIR_COLOR_VERMILION_AUBURN] = sBrendanPal_8b,
        [HAIR_COLOR_CERULEAN]         = sBrendanPal_12b,
        [HAIR_COLOR_FUCHSIA]          = sBrendanPal_13b,
        [HAIR_COLOR_VIRIDIAN]         = sBrendanPal_14b,
        [HAIR_COLOR_LAVENDER]         = sBrendanPal_15b,
        [HAIR_COLOR_CINNABAR]         = sBrendanPal_16b,
        [HAIR_COLOR_CELADON]          = sBrendanPal_17b
    },
    [SKIN_TONE_MEDIUM] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sBrendanPal_6c,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sBrendanPal_5c,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sBrendanPal_4c,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sBrendanPal_11c,
        [HAIR_COLOR_DEFAULT]          = sBrendanPal_1c,
        [HAIR_COLOR_ASH_BROWN]        = sBrendanPal_10c,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sBrendanPal_2c,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sBrendanPal_3c,
        [HAIR_COLOR_ASH_BLONDE]       = sBrendanPal_9c,
        [HAIR_COLOR_SAFFRON_GINGER]   = sBrendanPal_7c,
        [HAIR_COLOR_VERMILION_AUBURN] = sBrendanPal_8c,
        [HAIR_COLOR_CERULEAN]         = sBrendanPal_12c,
        [HAIR_COLOR_FUCHSIA]          = sBrendanPal_13c,
        [HAIR_COLOR_VIRIDIAN]         = sBrendanPal_14c,
        [HAIR_COLOR_LAVENDER]         = sBrendanPal_15c,
        [HAIR_COLOR_CINNABAR]         = sBrendanPal_16c,
        [HAIR_COLOR_CELADON]          = sBrendanPal_17c
    },
    [SKIN_TONE_MEDIUM_DEEP] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sBrendanPal_6d,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sBrendanPal_5d,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sBrendanPal_4d,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sBrendanPal_11d,
        [HAIR_COLOR_DEFAULT]          = sBrendanPal_1d,
        [HAIR_COLOR_ASH_BROWN]        = sBrendanPal_10d,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sBrendanPal_2d,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sBrendanPal_3d,
        [HAIR_COLOR_ASH_BLONDE]       = sBrendanPal_9d,
        [HAIR_COLOR_SAFFRON_GINGER]   = sBrendanPal_7d,
        [HAIR_COLOR_VERMILION_AUBURN] = sBrendanPal_8d,
        [HAIR_COLOR_CERULEAN]         = sBrendanPal_12d,
        [HAIR_COLOR_FUCHSIA]          = sBrendanPal_13d,
        [HAIR_COLOR_VIRIDIAN]         = sBrendanPal_14d,
        [HAIR_COLOR_LAVENDER]         = sBrendanPal_15d,
        [HAIR_COLOR_CINNABAR]         = sBrendanPal_16d,
        [HAIR_COLOR_CELADON]          = sBrendanPal_17d
    },
    [SKIN_TONE_DEEP] = {
        [HAIR_COLOR_PEWTER_BLACK]     = sBrendanPal_6e,
        [HAIR_COLOR_BLACKTHORN_BLACK] = sBrendanPal_5e,
        [HAIR_COLOR_NEW_BARK_BROWN]   = sBrendanPal_4e,
        [HAIR_COLOR_MAHOGANY_BROWN]   = sBrendanPal_11e,
        [HAIR_COLOR_DEFAULT]          = sBrendanPal_1e,
        [HAIR_COLOR_ASH_BROWN]        = sBrendanPal_10e,
        [HAIR_COLOR_GOLDENROD_BLONDE] = sBrendanPal_2e,
        [HAIR_COLOR_ECRUTEAK_BLONDE]  = sBrendanPal_3e,
        [HAIR_COLOR_ASH_BLONDE]       = sBrendanPal_9e,
        [HAIR_COLOR_SAFFRON_GINGER]   = sBrendanPal_7e,
        [HAIR_COLOR_VERMILION_AUBURN] = sBrendanPal_8e,
        [HAIR_COLOR_CERULEAN]         = sBrendanPal_12e,
        [HAIR_COLOR_FUCHSIA]          = sBrendanPal_13e,
        [HAIR_COLOR_VIRIDIAN]         = sBrendanPal_14e,
        [HAIR_COLOR_LAVENDER]         = sBrendanPal_15e,
        [HAIR_COLOR_CINNABAR]         = sBrendanPal_16e,
        [HAIR_COLOR_CELADON]          = sBrendanPal_17e
    }
};

#endif // GUARD_INTRO_CREDITS_GRAPHICS_H
