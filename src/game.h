#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "map.h"
#include <time.h>

typedef struct {
    Player *player;
    GameTime time;
    int is_running;
    time_t play_mark;
} GameState;

#endif
