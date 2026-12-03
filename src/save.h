#ifndef SAVE_H
#define SAVE_H
#include "game.h"

#define SAVE_SLOTS 3
#define SAVE_DATE_LEN 17

typedef enum {
    LOAD_OK,
    LOAD_NO_FILE,
    LOAD_CORRUPT,
    LOAD_NO_MEMORY
} LoadResult;

void slot_filename(int slot, char *buf, size_t size);
int save_game(const GameState *gs, int slot);
LoadResult load_game(const char *filename, Player **out, GameTime *t, char *saved_at);
const char* load_error_text(LoadResult result);
void show_saves_preview(void);

#endif
