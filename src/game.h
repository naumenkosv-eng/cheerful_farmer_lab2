#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "map.h"

typedef struct {
    Player *player;
    GameTime time;
    int is_running;
} GameState;

#endif
