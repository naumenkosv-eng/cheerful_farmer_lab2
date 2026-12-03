#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#include "player.h"
#include "utils.h"
#include "map.h"
#include "game.h"
#include "stats.h"
#include "save.h"

static void release_player(GameState *game) {
    if (game->player == NULL) return;
    stats_sync_time(&game->player->stats, &game->play_mark);
    free_player(game->player);
    game->player = NULL;
}

static void new_player(GameState *game) {
    release_player(game);
    game->player = create_player();
    game->play_mark = time(NULL);
}

static int load_into_game(GameState *game, const char *filename) {
    Player *loaded = NULL;
    GameTime loaded_time;
    LoadResult result = load_game(filename, &loaded, &loaded_time, NULL);
    if (result != LOAD_OK) {
        printf("Ошибка загрузки %s: %s.\n", filename, load_error_text(result));
        return 0;
    }
    release_player(game);
    game->player = loaded;
    game->time = loaded_time;
    game->play_mark = time(NULL);
    printf("Персонаж %s загружен из %s.\n", loaded->name, filename);
    return 1;
}

static void save_menu(GameState *game) {
    if (game->player == NULL) {
        printf("Сначала создайте персонажа!\n");
        return;
    }
    show_saves_preview();
    int slot = read_int_safe("Слот для сохранения (1-3, 0 - отмена): ", 0, SAVE_SLOTS);
    if (slot == 0) return;

    char filename[32];
    slot_filename(slot, filename, sizeof(filename));
    FILE *existing = fopen(filename, "r");
    if (existing != NULL) {
        fclose(existing);
        if (read_int_safe("Слот занят. Перезаписать? (1-Да, 0-Нет): ", 0, 1) == 0) return;
    }

    stats_sync_time(&game->player->stats, &game->play_mark);
    if (save_game(game, slot)) printf("Игра сохранена в %s.\n", filename);
    else printf("Ошибка: не удалось сохранить в %s.\n", filename);
}

static void load_menu(GameState *game) {
    show_saves_preview();
    int slot = read_int_safe("Слот для загрузки (1-3, 0 - отмена): ", 0, SAVE_SLOTS);
    if (slot == 0) return;

    char filename[32];
    slot_filename(slot, filename, sizeof(filename));
    load_into_game(game, filename);
}

void show_main_menu(void) {
    printf("\n    ГЛАВНОЕ МЕНЮ   \n");
    printf("[0] Выход\n");
    printf("[1] Создать / пересоздать персонажа\n");
    printf("[2] Карточка персонажа\n");
    printf("[3] Посмотреть инвентарь\n");
    printf("[4] Положить предмет в слот\n");
    printf("[5] Выбросить предмет\n");
    printf("[6] Инвертировать инвентарь (Вариант 7)\n");
    printf("[7] Поиск предмета в рюкзаке\n");
    printf("[8] Записать состояние в дневник\n");
    printf("[9] Расшифровать старые записи\n");
    printf("[10] Купить масло для фонаря\n");
    printf("[11] Управление временем\n");
    printf("[12] Вход в подземелье (Приключение)\n");
    printf("[S] Сохранить персонажа\n");
    printf("[L] Загрузить персонажа\n");
    printf("[P] Показать статистику\n");
}

int main(int argc, char *argv[]) {
    srand(time(NULL));
    setlocale(LC_ALL, "ru_RU.UTF-8");
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif
    GameState game = {
        .player = NULL,
        .time = { .current_day = 1, .current_hour = 8 },
        .is_running = 1
    };
    int choice;

    printf("Игра 'Веселый фермер' запущена!\n");
    if (argc > 1) load_into_game(&game, argv[1]);

    do {
        show_main_menu();
        choice = read_menu_choice("Выберите пункт: ");

        switch (choice) {
            case 0:
                printf("Выход из игры...\n");
                game.is_running = 0;
                break;

            case 1:
                if (game.player != NULL) {
                    int confirm = read_int_safe("Персонаж уже существует. Точно удалить его и создать нового? (1-Да, 0-Нет): ", 0, 1);
                    if (confirm == 1) new_player(&game);
                } else {
                    new_player(&game);
                }
                break;

            case 2:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else print_player_card(game.player, &game.time);
                break;

            case 3:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else show_inventory(game.player);
                break;

            case 4:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else add_item_to_inventory(game.player);
                break;

            case 5:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else drop_item_from_inventory(game.player);
                break;

            case 6:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else invert_inventory(game.player);
                break;

            case 7:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else search_item(game.player); 
                break;

            case 8:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else write_diary(game.player, &game.time);
                break;

            case 9:
                decode_records();
                break;

            case 10:
                if (game.player == NULL) printf("Сначала создайте персонажа!\n");
                else buy_oil(game.player);
                break;

            case 11: 
                if (game.player == NULL) {
                    printf("Сначала создайте персонажа!\n");
                    break;
                }
                int t_choice;
                do {
                    printf("\n--- УПРАВЛЕНИЕ ВРЕМЕНЕМ ---\n");
                    printf("[1] Посмотреть на часы\n");
                    printf("[2] Пропустить время (Ждать)\n");
                    printf("[3] Лечь спать (Отдых)\n");
                    printf("[0] Назад\n");
                    t_choice = read_int_safe("Выбор: ", 0, 3);

                    if (t_choice == 1) time_show(&game.time);
                    else if (t_choice == 2) time_wait(game.player, &game.time);
                    else if (t_choice == 3) time_sleep(game.player, &game.time);
                } while (t_choice != 0);
                break;
            case 12:
                if (game.player == NULL) {
                    printf("Сначала создайте персонажа!\n");
                } else if (game.player->stamina <= 0) {
                    printf("У вас 0 выносливости! Отдохните (Управление временем -> Лечь спать).\n");
                } else if (game.time.current_hour >= 2 && game.time.current_hour < 8) {
                    printf("Сейчас ночь (после 02:00)! Фермер должен спать, а не по подземельям ходить.\n");
                } else {
                    start_adventure(game.player, &game.time);
                }
                break;
            case MENU_SAVE:
                save_menu(&game);
                break;
            case MENU_LOAD:
                load_menu(&game);
                break;
            case MENU_STATS:
                if (game.player == NULL) {
                    printf("Сначала создайте персонажа!\n");
                } else {
                    stats_sync_time(&game.player->stats, &game.play_mark);
                    stats_print(&game.player->stats, game.player->name);
                }
                break;
            default:
                printf("Неверный пункт меню!\n");
                break;
        }
    } while (game.is_running);
    release_player(&game);
    return 0;
}
