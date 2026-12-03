#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

int read_menu_choice(const char* prompt) {
    char word[16];
    char *end;
    int c;
    printf("%s", prompt);
    if (scanf("%15s", word) != 1) return 0;
    while ((c = getchar()) != '\n' && c != EOF);
    if (strcmp(word, "P") == 0 || strcmp(word, "p") == 0) return MENU_STATS;
    if (strcmp(word, "S") == 0 || strcmp(word, "s") == 0) return MENU_SAVE;
    if (strcmp(word, "L") == 0 || strcmp(word, "l") == 0) return MENU_LOAD;
    long num = strtol(word, &end, 10);
    if (*end != '\0' || num < 0 || num > 12) return -1;
    return (int)num;
}

int read_int_safe(const char* prompt, int min, int max) {
      int num;
      while (1) {
        printf("%s", prompt);
        if (scanf("%d", &num) != 1) {
            printf("Ошибка! Нужно ввести число.\n");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n'); 
        if (num >= min && num <= max) {
            return num; 
        }
        printf("Ошибка! Число должно быть от %d до %d.\n", min, max);
    }
}
void remove_newline(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n' ||  str[i] == '\r')  {
            str[i] = '\0';
            break;
        }
    }
}
char get_action(void) {
    char action;
    scanf(" %c", &action); 
    while (getchar() != '\n');
    return action;
}
void print_current_time(void) {
    time_t rawtime;
    struct tm * timeinfo;
    char buffer[80];

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M:%S", timeinfo);
    printf("Текущее время: %s\n", buffer);
}
FILE* open_file_for_reading(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка: файл %s не найден!\n", filename);
    }
    return file;
}
FILE* open_file_for_writing(const char* filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка: не удалось создать файл %s!\n", filename);
    }
    return file;
}

void append_event(char *ev, const char *msg) {
    size_t len = strlen(ev);
    if (len >= EVENT_SIZE - 1) return;
    snprintf(ev + len, EVENT_SIZE - len, "%s%s", len ? " | " : "", msg);
}
