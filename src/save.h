#ifndef SAVE_H
#define SAVE_H
#include "game.h"

int save_game(GameState *gs, int slot);
int load_game(GameState *gs, int slot);
void show_saves_preview(void);

#endif
