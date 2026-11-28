#ifndef GUARD_PLAYER_PC_H
#define GUARD_PLAYER_PC_H

#include "menu.h"
#include "config/frlg_prefs.h"

struct PlayerPCItemPageStruct
{
    u16 cursorPos;
    u16 itemsAbove;
    u8 pageItems;
    u8 count;
    u8 scrollIndicatorTaskId;
};

#if TEXT_DECAP
static const u8 sText_WithdrawItem[] = _("Withdraw Item");
static const u8 sText_DepositItem[] = _("Deposit Item");
static const u8 sText_TossItem[] = _("Toss Item");
static const u8 sText_Mailbox[] = _("Mailbox");
#else
static const u8 sText_WithdrawItem[] = _("WITHDRAW ITEM");
static const u8 sText_DepositItem[] = _("DEPOSIT ITEM");
static const u8 sText_TossItem[] = _("TOSS ITEM");
static const u8 sText_Mailbox[] = _("MAILBOX");
#endif // TEXT_DECAP

extern struct PlayerPCItemPageStruct gPlayerPCItemPageInfo;

extern const struct MenuAction gMailboxMailOptions[];

void ReshowPlayerPC(u8 var);
void CB2_PlayerPCExitBagMenu(void);
void Mailbox_ReturnToMailListAfterDeposit(void);
void NewGameInitPCItems(void);


#endif //GUARD_PLAYER_PC_H
