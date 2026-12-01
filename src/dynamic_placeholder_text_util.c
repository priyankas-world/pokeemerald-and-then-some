#include "global.h"
#include "text.h"
#include "dynamic_placeholder_text_util.h"
#include "string_util.h"
#include "constants/event_objects.h"
#include "config/frlg_prefs.h"

static EWRAM_DATA const u8 *sStringPointers[8] = {0};

#define COLORS(a, b)((a) | (b << 4))


u8 GetNpcTextColorByGfxId(u16 gfxId)
{
    switch (gfxId)
    {
    case OBJ_EVENT_GFX_RED_NORMAL:
    case OBJ_EVENT_GFX_RED_BIKE:
    case OBJ_EVENT_GFX_RED_SURF:
    case OBJ_EVENT_GFX_RED_FIELD_MOVE:
    case OBJ_EVENT_GFX_RED_FISH:
    case OBJ_EVENT_GFX_RED_VS_SEEKER:
    case OBJ_EVENT_GFX_RED_VS_SEEKER_BIKE:
    case OBJ_EVENT_GFX_BOY:
    case OBJ_EVENT_GFX_MAN:
    case OBJ_EVENT_GFX_ROCKER:
    case OBJ_EVENT_GFX_BALDING_MAN:
    case OBJ_EVENT_GFX_OLD_MAN_1:
    case OBJ_EVENT_GFX_OLD_MAN_2:
    case OBJ_EVENT_GFX_OLD_MAN_LYING_DOWN:
    case OBJ_EVENT_GFX_TUBER_M_WATER:
    case OBJ_EVENT_GFX_TUBER_M_LAND:
    case OBJ_EVENT_GFX_COOLTRAINER_M:
    case OBJ_EVENT_GFX_SWIMMER_M_WATER:
    case OBJ_EVENT_GFX_SWIMMER_M_LAND:
    case OBJ_EVENT_GFX_WORKER_M:
    case OBJ_EVENT_GFX_ROCKET_M:
    case OBJ_EVENT_GFX_GBA_KID:
    case OBJ_EVENT_GFX_POKE_MANIAC_FRLG:
    case OBJ_EVENT_GFX_BIKER:
    case OBJ_EVENT_GFX_BLACK_BELT_FRLG:
    case OBJ_EVENT_GFX_SCIENTIST:
    case OBJ_EVENT_GFX_FISHER:
    case OBJ_EVENT_GFX_CHEF:
    case OBJ_EVENT_GFX_POLICEMAN:
    case OBJ_EVENT_GFX_CAPTAIN:
    case OBJ_EVENT_GFX_CLERK:
    case OBJ_EVENT_GFX_MG_DELIVERYMAN:
    case OBJ_EVENT_GFX_TRAINER_TOWER_DUDE:
    case OBJ_EVENT_GFX_PROF_OAK:
    case OBJ_EVENT_GFX_BLUE:
    case OBJ_EVENT_GFX_BILL:
    case OBJ_EVENT_GFX_LANCE:
    case OBJ_EVENT_GFX_MR_FUJI:
    case OBJ_EVENT_GFX_BRUNO:
    case OBJ_EVENT_GFX_BROCK:
    case OBJ_EVENT_GFX_LT_SURGE:
    case OBJ_EVENT_GFX_KOGA:
    case OBJ_EVENT_GFX_BLAINE:
    case OBJ_EVENT_GFX_GIOVANNI:
    case OBJ_EVENT_GFX_CELIO:
    case OBJ_EVENT_GFX_TEACHY_TV_HOST:
    case OBJ_EVENT_GFX_GYM_GUY:
    case OBJ_EVENT_GFX_LITTLE_BOY_FRLG:
    case OBJ_EVENT_GFX_YOUNGSTER_FRLG:
    case OBJ_EVENT_GFX_BUG_CATCHER_FRLG:
    case OBJ_EVENT_GFX_FAT_MAN_FRLG:
    case OBJ_EVENT_GFX_CAMPER_FRLG:
    case OBJ_EVENT_GFX_HIKER_FRLG:
    case OBJ_EVENT_GFX_GENTLEMAN_FRLG:
    case OBJ_EVENT_GFX_SAILOR_FRLG:
    case OBJ_EVENT_GFX_TUCKER:
    case OBJ_EVENT_GFX_SPENSER:
    case OBJ_EVENT_GFX_NOLAND:
    case OBJ_EVENT_GFX_BRANDON:
    case OBJ_EVENT_GFX_MYSTERY_GIFT_MAN:
    case OBJ_EVENT_GFX_NIDORAN_M:
    case OBJ_EVENT_GFX_NIDORINO:
    case OBJ_EVENT_GFX_LATIOS:
        return NPC_TEXT_COLOR_MALE;
    case OBJ_EVENT_GFX_GREEN_NORMAL:
    case OBJ_EVENT_GFX_GREEN_BIKE:
    case OBJ_EVENT_GFX_GREEN_SURF:
    case OBJ_EVENT_GFX_GREEN_FIELD_MOVE:
    case OBJ_EVENT_GFX_GREEN_FISH:
    case OBJ_EVENT_GFX_GREEN_VS_SEEKER:
    case OBJ_EVENT_GFX_GREEN_VS_SEEKER_BIKE:
    case OBJ_EVENT_GFX_CRUSH_GIRL:
    case OBJ_EVENT_GFX_COOLTRAINER_F:
    case OBJ_EVENT_GFX_SWIMMER_F_WATER:
    case OBJ_EVENT_GFX_SWIMMER_F_LAND:
    case OBJ_EVENT_GFX_WORKER_F:
    case OBJ_EVENT_GFX_ROCKET_F:
    case OBJ_EVENT_GFX_CHANNELER:
    case OBJ_EVENT_GFX_CABLE_CLUB_RECEPTIONIST:
    case OBJ_EVENT_GFX_UNION_ROOM_RECEPTIONIST:
    case OBJ_EVENT_GFX_AGATHA:
    case OBJ_EVENT_GFX_DAISY:
    case OBJ_EVENT_GFX_LORELEI:
    case OBJ_EVENT_GFX_MISTY:
    case OBJ_EVENT_GFX_ERIKA:
    case OBJ_EVENT_GFX_SABRINA:
    case OBJ_EVENT_GFX_LITTLE_GIRL_FRLG:
    case OBJ_EVENT_GFX_LASS_FRLG:
    case OBJ_EVENT_GFX_WOMAN_1_FRLG:
    case OBJ_EVENT_GFX_WOMAN_2_FRLG:
    case OBJ_EVENT_GFX_BEAUTY_FRLG:
    case OBJ_EVENT_GFX_WOMAN_3_FRLG:
    case OBJ_EVENT_GFX_OLD_WOMAN_FRLG:
    case OBJ_EVENT_GFX_PICNICKER_FRLG:
    case OBJ_EVENT_GFX_MOM_FRLG:
    case OBJ_EVENT_GFX_TUBER_F_FRLG:
    case OBJ_EVENT_GFX_NURSE_FRLG:
    case OBJ_EVENT_GFX_UNION_ROOM_NURSE:
    case OBJ_EVENT_GFX_ANABEL:
    case OBJ_EVENT_GFX_GRETA:
    case OBJ_EVENT_GFX_LUCY:
    case OBJ_EVENT_GFX_TEALA:
    case OBJ_EVENT_GFX_LATIAS:
    case OBJ_EVENT_GFX_NIDORAN_F:
        return NPC_TEXT_COLOR_FEMALE;
    case OBJ_EVENT_GFX_SUDOWOODO:
    case OBJ_EVENT_GFX_MEW:
    case OBJ_EVENT_GFX_DEOXYS:
    case OBJ_EVENT_GFX_LUGIA:
    case OBJ_EVENT_GFX_HOOH:
    case OBJ_EVENT_GFX_SNORLAX:
    case OBJ_EVENT_GFX_SPEAROW:
    case OBJ_EVENT_GFX_CUBONE:
    case OBJ_EVENT_GFX_POLIWRATH:
    case OBJ_EVENT_GFX_CLEFAIRY:
    case OBJ_EVENT_GFX_PIDGEOT:
    case OBJ_EVENT_GFX_JIGGLYPUFF:
    case OBJ_EVENT_GFX_PIDGEY:
    case OBJ_EVENT_GFX_CHANSEY:
    case OBJ_EVENT_GFX_OMANYTE:
    case OBJ_EVENT_GFX_KANGASKHAN:
    case OBJ_EVENT_GFX_PIKACHU_FRLG:
    case OBJ_EVENT_GFX_PSYDUCK:
    case OBJ_EVENT_GFX_MEOWTH:
    case OBJ_EVENT_GFX_SEEL:
    case OBJ_EVENT_GFX_VOLTORB:
    case OBJ_EVENT_GFX_SLOWPOKE:
    case OBJ_EVENT_GFX_SLOWBRO:
    case OBJ_EVENT_GFX_MACHOP:
    case OBJ_EVENT_GFX_WIGGLYTUFF:
    case OBJ_EVENT_GFX_DODUO:
    case OBJ_EVENT_GFX_FEAROW:
    case OBJ_EVENT_GFX_MACHOKE:
    case OBJ_EVENT_GFX_LAPRAS:
    case OBJ_EVENT_GFX_ZAPDOS:
    case OBJ_EVENT_GFX_MOLTRES:
    case OBJ_EVENT_GFX_ARTICUNO:
    case OBJ_EVENT_GFX_MEWTWO:
    case OBJ_EVENT_GFX_ENTEI:
    case OBJ_EVENT_GFX_SUICUNE:
    case OBJ_EVENT_GFX_RAIKOU:
    case OBJ_EVENT_GFX_CELEBI:
    case OBJ_EVENT_GFX_KABUTO:
    case OBJ_EVENT_GFX_DEOXYS_D:
    case OBJ_EVENT_GFX_DEOXYS_A:
    case OBJ_EVENT_GFX_DEOXYS_N:
        return NPC_TEXT_COLOR_MON;
    default:
        return NPC_TEXT_COLOR_NEUTRAL;
    }
}

void DynamicPlaceholderTextUtil_Reset(void)
{
    s32 i;
    for (i = 0; i < NELEMS(sStringPointers); i++)
        sStringPointers[i] = NULL;
}

void DynamicPlaceholderTextUtil_SetPlaceholderPtr(u8 idx, const u8 *ptr)
{
    if (idx < NELEMS(sStringPointers))
        sStringPointers[idx] = ptr;
}

u8 *DynamicPlaceholderTextUtil_ExpandPlaceholders(u8 *dest, const u8 *src)
{
    while (*src != EOS)
    {
        if (*src != CHAR_DYNAMIC)
        {
            *dest++ = *src++;
        }
        else
        {
            src++;
            if (sStringPointers[*src] != NULL)
                dest = StringCopy(dest, sStringPointers[*src]);

            src++;
        }
    }
    *dest = EOS;
    return dest;
}

const u8 *DynamicPlaceholderTextUtil_GetPlaceholderPtr(u8 idx)
{
    return sStringPointers[idx];
}
