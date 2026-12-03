#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "save.h"

#define SAVE_HEADER "FARMSAVE"
#define SAVE_VERSION 1
#define SAVE_FOOTER "END"

void slot_filename(int slot, char *buf, size_t size) {
    snprintf(buf, size, "slot%d.sav", slot);
}

int save_game(const GameState *gs, int slot) {
    if (gs->player == NULL) return 0;

    char filename[32];
    char tmpname[40];
    slot_filename(slot, filename, sizeof(filename));
    snprintf(tmpname, sizeof(tmpname), "%s.tmp", filename);

    char saved_at[SAVE_DATE_LEN];
    time_t now = time(NULL);
    strftime(saved_at, sizeof(saved_at), "%Y-%m-%d %H:%M", localtime(&now));

    FILE *f = fopen(tmpname, "w");
    if (f == NULL) return 0;

    const Player *p = gs->player;
    const Stats *s = &p->stats;
    fprintf(f, "%s %d\n", SAVE_HEADER, SAVE_VERSION);
    fprintf(f, "%s\n", saved_at);
    fprintf(f, "%s\n", p->name);
    fprintf(f, "%d %d %d %d %d %d %d\n",
            p->hp, p->max_hp, p->stamina, p->max_stamina, p->gold, p->attack, p->defense);
    fprintf(f, "%d %d\n", p->lantern.oil, (int)p->lantern.mode);
    fprintf(f, "%d %d\n", gs->time.current_day, gs->time.current_hour);
    for (int i = 0; i < MAX_ITEMS; i++) fprintf(f, "%d ", p->inventory[i]);
    fprintf(f, "\n");
    fprintf(f, "%d %d %d %d %d %d %d %.0f %.0f\n",
            s->total_steps, s->total_resources, s->total_heals, s->total_kills,
            s->max_floor, s->max_damage_dealt, s->max_damage_taken,
            s->best_floor_time, s->total_play_time);
    fprintf(f, "%s\n", SAVE_FOOTER);

    int failed = ferror(f);
    if (fclose(f) != 0 || failed) {
        remove(tmpname);
        return 0;
    }
    remove(filename);
    return rename(tmpname, filename) == 0;
}

static int read_player(FILE *f, Player *p, GameTime *t, char *saved_at) {
    char header[16], date[11], clock[6], footer[8];
    int version, mode;
    Stats *s = &p->stats;

    if (fscanf(f, "%15s %d", header, &version) != 2) return 0;
    if (strcmp(header, SAVE_HEADER) != 0 || version != SAVE_VERSION) return 0;
    if (fscanf(f, "%10s %5s", date, clock) != 2) return 0;
    if (fscanf(f, " %63[^\r\n]", p->name) != 1) return 0;
    if (fscanf(f, "%d %d %d %d %d %d %d",
               &p->hp, &p->max_hp, &p->stamina, &p->max_stamina,
               &p->gold, &p->attack, &p->defense) != 7) return 0;
    if (fscanf(f, "%d %d", &p->lantern.oil, &mode) != 2) return 0;
    if (fscanf(f, "%d %d", &t->current_day, &t->current_hour) != 2) return 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (fscanf(f, "%d", &p->inventory[i]) != 1) return 0;
        if (p->inventory[i] < 0 || p->inventory[i] > 10) return 0;
    }
    if (fscanf(f, "%d %d %d %d %d %d %d %lf %lf",
               &s->total_steps, &s->total_resources, &s->total_heals, &s->total_kills,
               &s->max_floor, &s->max_damage_dealt, &s->max_damage_taken,
               &s->best_floor_time, &s->total_play_time) != 9) return 0;
    if (fscanf(f, "%7s", footer) != 1 || strcmp(footer, SAVE_FOOTER) != 0) return 0;

    if (p->max_hp <= 0 || p->hp <= 0 || p->hp > p->max_hp) return 0;
    if (p->max_stamina <= 0 || p->stamina < 0 || p->stamina > p->max_stamina) return 0;
    if (p->gold < 0 || p->attack < 0 || p->defense < 0) return 0;
    if (p->lantern.oil < 0 || p->lantern.oil > MAX_OIL) return 0;
    if (mode < LIGHT_OFF || mode > LIGHT_BRIGHT) return 0;
    if (t->current_day < 1 || t->current_hour < 0 || t->current_hour > 23) return 0;
    if (s->total_steps < 0 || s->total_resources < 0 || s->total_heals < 0) return 0;
    if (s->total_kills < 0 || s->max_floor < 0) return 0;
    if (s->max_damage_dealt < 0 || s->max_damage_taken < 0) return 0;
    if (!(s->best_floor_time >= -1) || !(s->total_play_time >= 0)) return 0;

    p->lantern.mode = (LightMode)mode;
    if (saved_at != NULL) snprintf(saved_at, SAVE_DATE_LEN, "%s %s", date, clock);
    return 1;
}

LoadResult load_game(const char *filename, Player **out, GameTime *t, char *saved_at) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) return LOAD_NO_FILE;

    Player *p = calloc(1, sizeof(Player));
    if (p == NULL) {
        fclose(f);
        return LOAD_NO_MEMORY;
    }

    GameTime loaded_time;
    int ok = read_player(f, p, &loaded_time, saved_at);
    fclose(f);

    if (!ok) {
        free(p);
        return LOAD_CORRUPT;
    }
    *out = p;
    *t = loaded_time;
    return LOAD_OK;
}

const char* load_error_text(LoadResult result) {
    switch (result) {
        case LOAD_NO_FILE:   return "файл не найден или недоступен";
        case LOAD_CORRUPT:   return "файл повреждён или имеет неверный формат";
        case LOAD_NO_MEMORY: return "не удалось выделить память";
        default:             return "нет ошибки";
    }
}

void show_saves_preview(void) {
    printf("\n=== СЛОТЫ СОХРАНЕНИЙ ===\n");
    for (int i = 1; i <= SAVE_SLOTS; i++) {
        char filename[32];
        char saved_at[SAVE_DATE_LEN];
        Player *p = NULL;
        GameTime t;
        slot_filename(i, filename, sizeof(filename));

        LoadResult result = load_game(filename, &p, &t, saved_at);
        if (result == LOAD_OK) {
            printf("[Слот %d]: %s | День %d | Золото: %d | Сохранено: %s\n",
                   i, p->name, t.current_day, p->gold, saved_at);
            free(p);
        } else if (result == LOAD_NO_FILE) {
            printf("[Слот %d]: ПУСТО\n", i);
        } else {
            printf("[Слот %d]: ПОВРЕЖДЁН\n", i);
        }
    }
    printf("========================\n");
}
