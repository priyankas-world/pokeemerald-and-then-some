// This file is read and modified by text_decap.py

#ifndef GUARD_CONFIG_MISC_H
#define GUARD_CONFIG_MISC_H

#define TEXT_DECAP FALSE // All uppercase text will be shown with proper capitalization
                         // after running `python3 decap/text_decap.py` from the root directory,
                         // which also sets this flag to TRUE if it is currently false.
                         // If using the HGSS Pokedex, its decap flag can be toggled at
                         // include/config/pokedex_plus_hgss.h HGSS_DECAPPED
                         // Note: Pokemon Summary Screen is not decapped when this flag is on
                         // because of the note at pokemon_summary_screen.c line 770.

#endif