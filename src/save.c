#include <stdio.h>
#include <stdlib.h>
#include "save.h"
#include "utils.h"

int save_game(GameState *gs, int slot) {
    if (gs->player == NULL) return 0;
    char filename[32];
    sprintf(filename, "slot%d.sav", slot);

    FILE *f = fopen(filename, "w");
    if (!f) return 0;

    Player *p = gs->player;
    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d %d %d %d %d\n",
            p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, p->attack, p->defense, p->lantern.oil, p->lantern.mode);
    fprintf(f, "%d %d\n", gs->time.current_day, gs->time.current_hour);

    for (int i = 0; i < MAX_ITEMS; i++) fprintf(f, "%d ", p->inventory[i]);
    fprintf(f, "\n");

    fprintf(f, "%d %d %d %d %d %d %.2f\n",
            p->stats.total_steps, p->stats.total_resources, p->stats.total_kills,
            p->stats.max_floor, p->stats.max_damage_dealt, p->stats.max_damage_taken, p->stats.total_play_time);

    fclose(f);
    return 1;
}

int load_game(GameState *gs, int slot) {
    char filename[32];
    sprintf(filename, "slot%d.sav", slot);

    FILE *f = fopen(filename, "r");
    if (!f) return 0;

    if (gs->player == NULL) {
        gs->player = (Player*)malloc(sizeof(Player));
    }

    Player *p = gs->player;
    if (fscanf(f, "%31s", p->name) != 1) { fclose(f); return 0; }
    if (fscanf(f, "%d %d %d %d %d %d %d %d %d",
        &p->hp, &p->max_hp, &p->stamina, &p->max_stamina, &p->gold, &p->attack, &p->defense, &p->lantern.oil, (int*)&p->lantern.mode) != 9) { fclose(f); return 0; }
        if (fscanf(f, "%d %d", &gs->time.current_day, &gs->time.current_hour) != 2) { fclose(f); return 0; }

        for (int i = 0; i < MAX_ITEMS; i++) fscanf(f, "%d", &p->inventory[i]);

        fscanf(f, "%d %d %d %d %d %d %lf",
               &p->stats.total_steps, &p->stats.total_resources, &p->stats.total_kills,
               &p->stats.max_floor, &p->stats.max_damage_dealt, &p->stats.max_damage_taken, &p->stats.total_play_time);

        fclose(f);
    return 1;
}
void show_saves_preview(void) {
    printf("\n=== СЛОТЫ СОХРАНЕНИЙ ===\n");
    for (int i = 1; i <= 3; i++) {
        char filename[32];
        sprintf(filename, "slot%d.sav", i);
        FILE *f = fopen(filename, "r");
        if (!f) {
            printf("[Слот %d]: ПУСТО\n", i);
        } else {
            char name[32];
            int day, gold;
            fscanf(f, "%31s", name);
            fscanf(f, "%*d %*d %*d %*d %d", &gold);
            fscanf(f, "%d", &day);
            printf("[Слот %d]: %s | День: %d | Золото: %d\n", i, name, day, gold);
            fclose(f);
        }
    }
    printf("========================\n");
}
