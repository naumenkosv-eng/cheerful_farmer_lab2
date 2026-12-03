#include <stdio.h>
#include "stats.h"

void stats_reset(Stats *s) {
    *s = (Stats){0};
    s->best_floor_time = -1;
}

void stats_damage_dealt(Stats *s, int dmg) {
    if (dmg > s->max_damage_dealt) s->max_damage_dealt = dmg;
}

void stats_damage_taken(Stats *s, int dmg) {
    if (dmg > s->max_damage_taken) s->max_damage_taken = dmg;
}

void stats_floor_reached(Stats *s, int floor) {
    if (floor > s->max_floor) s->max_floor = floor;
}

void stats_floor_done(Stats *s, double seconds) {
    if (s->best_floor_time < 0 || seconds < s->best_floor_time) {
        s->best_floor_time = seconds;
    }
}

void stats_sync_time(Stats *s, time_t *mark) {
    time_t now = time(NULL);
    s->total_play_time += difftime(now, *mark);
    *mark = now;
}

void stats_print(const Stats *s, const char *name) {
    long total = (long)s->total_play_time;

    printf("\n===================================\n");
    printf("  СТАТИСТИКА: %s\n", name);
    printf("===================================\n");
    printf("Сделано шагов:             %d\n", s->total_steps);
    printf("Добыто ресурсов:           %d\n", s->total_resources);
    printf("Собрано аптечек:           %d\n", s->total_heals);
    printf("Побеждено противников:     %d\n", s->total_kills);
    printf("Максимальный этаж:         %d\n", s->max_floor);
    printf("Макс. нанесённый урон:     %d\n", s->max_damage_dealt);
    printf("Макс. полученный урон:     %d\n", s->max_damage_taken);
    if (s->best_floor_time < 0) {
        printf("Рекорд скорости этажа:     нет\n");
    } else {
        printf("Рекорд скорости этажа:     %.0f сек.\n", s->best_floor_time);
    }
    printf("Время в игре:              %ld мин. %ld сек.\n", total / 60, total % 60);
    printf("===================================\n");
}
