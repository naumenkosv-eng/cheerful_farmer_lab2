#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#include "player.h"
#include "utils.h"
#include "map.h"
#include "game.h"
#include "stats.h"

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
    printf("[P] Показать статистику\n");
}

int main() {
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
