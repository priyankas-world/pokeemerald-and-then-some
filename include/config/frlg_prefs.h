#ifndef GUARD_CONFIG_MISC_PREFS_H
#define GUARD_CONFIG_MISC_PREFS_H

#define DISABLE_FRLG_LINK_LOCK          FALSE   // Vanilla FRLG does not allow linking with RSE prior to post-game quest completion. 
                                                // Linking with FRLG save files that have completed this quest is also locked.
                                                // Setting this flag to TRUE bypasses those restrictions. If building RSE, this flag
                                                // allows linking with FRLG prior to becoming champion.

#define ENABLE_RUNNING_SHOES_FRLG       FALSE   // If enabled, player will have running shoes at the start of the game in FRLG.

#define SKIP_OAK_TUTORIAL               FALSE   // If enabled, Professor Oak won't talk in the middle of your initial battle against your rival in FRLG.

#define RSE_ITEM_MENU_GFX               FALSE   // Uses RSE-style bag pockets/graphics and item PC menu graphics in FRLG if enabled.

#define DISABLE_GENDER_TEXT_COLOR       FALSE   // Text will be shown in the same color for all NPCs, regardless of gender, if enabled.


#endif