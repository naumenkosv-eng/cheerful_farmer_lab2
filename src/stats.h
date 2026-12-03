#ifndef STATS_H
#define STATS_H

#include <time.h>
#include "player.h"

void stats_reset(Stats *s);
void stats_damage_dealt(Stats *s, int dmg);
void stats_damage_taken(Stats *s, int dmg);
void stats_floor_reached(Stats *s, int floor);
void stats_floor_done(Stats *s, double seconds);
void stats_sync_time(Stats *s, time_t *mark);
void stats_print(const Stats *s, const char *name);

#endif
