#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "entity.h"
#include "map.h"
#include "utils.h"
#include "stats.h"

void update_monsters(Map *m, Player *p, char *last_event) {
    char buf[96];
    for (int i = 0; i < m->entity_count; i++) {
        if (m->entities[i].is_alive && m->entities[i].type == ENT_MONSTER) {
            Entity *e = &m->entities[i];
            int dist = abs(e->x - p->x) + abs(e->y - p->y);

            if (dist == 1) {
                int dmg = e->attack - (p->defense / 2);
                if (dmg < 1) dmg = 1;
                p->hp -= dmg;
                stats_damage_taken(&p->stats, dmg);
                snprintf(buf, sizeof(buf), "Монстр нанес вам %d урона!", dmg);
                append_event(last_event, buf);
            } else {
                int dir = rand() % 4;
                int nx = e->x, ny = e->y;

                if (dir == 0) ny--;
                else if (dir == 1) ny++;
                else if (dir == 2) nx--;
                else if (dir == 3) nx++;
                if (nx == p->x && ny == p->y) {
                    int dmg = e->attack - (p->defense / 2);
                    if (dmg < 1) dmg = 1;
                    p->hp -= dmg;
                    stats_damage_taken(&p->stats, dmg);
                    snprintf(buf, sizeof(buf), "Монстр набросился на вас и нанес %d урона!", dmg);
                    append_event(last_event, buf);
                }

                else if (m->grid[ny][nx] == TILE_EMPTY) {
                    m->grid[e->y][e->x] = TILE_EMPTY;
                    e->x = nx;
                    e->y = ny;
                    m->grid[e->y][e->x] = e->symbol;
                }
                else {
                }
            }
        }
    }
}
