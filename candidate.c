#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "candidate.h"

Candidate *database = NULL;
int count = 0;
int capacity = 0;

void init_database() {
    capacity = 2;
    database = (Candidate*)malloc(capacity * sizeof(Candidate));
    count = 0;
}

void free_database() {
    if (database != NULL) {
        free(database);
        database = NULL;
    }
}

void add_candidate() {
    if (count >= capacity) {
        capacity = capacity * 2;
        database = (Candidate*)realloc(database, capacity * sizeof(Candidate));
        if (database == NULL) {
            printf("Ошибка памяти!\n");
            exit(1);
        }
    }

    Candidate c;
    c.id = count + 1;
    
    printf("Введите ФИО: ");
    getchar();
    fgets(c.full_name, 100, stdin);
    c.full_name[strlen(c.full_name) - 1] = '\0';

    printf("Введите должность: ");
    fgets(c.desired_position, 50, stdin);
    c.desired_position[strlen(c.desired_position) - 1] = '\0';

    printf("Введите зарплату: ");
    scanf("%lf", &c.expected_salary);

    printf("Введите статус (В поиске/Нанят): ");
    getchar();
    fgets(c.status, 20, stdin);
    c.status[strlen(c.status) - 1] = '\0';

    database[count] = c;
    count++;
    printf("Добавлено!\n");
}

void print_all() {
    if (count == 0) {
        printf("База пуста.\n");
        return;
    }
    printf("\n--- Список ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | ФИО: %s | Должность: %s | Зарплата: %.2f | Статус: %s\n",
               database[i].id, database[i].full_name, 
               database[i].desired_position, database[i].expected_salary, database[i].status);
    }
}

void search_candidates() {
    char search_pos[50];
    char search_status[20];
    
    printf("Введите должность для поиска: ");
    getchar();
    fgets(search_pos, 50, stdin);
    search_pos[strlen(search_pos) - 1] = '\0';

    printf("Введите статус для поиска: ");
    fgets(search_status, 20, stdin);
    search_status[strlen(search_status) - 1] = '\0';

    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(database[i].desired_position, search_pos) == 0 && 
            strcmp(database[i].status, search_status) == 0) {
            printf("Найдено: ID: %d | ФИО: %s\n", database[i].id, database[i].full_name);
            found++;
        }
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

void delete_candidate() {
    int id;
    printf("Введите ID для удаления: ");
    scanf("%d", &id);

    int index = -1;
    for (int i = 0; i < count; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Не найдено.\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        database[i] = database[i + 1];
    }
    count--;
    printf("Удалено.\n");
}

void edit_candidate() {
    int id;
    printf("Введите ID для редактирования: ");
    scanf("%d", &id);

    int index = -1;
    for (int i = 0; i < count; i++) {
        if (database[i].id == id) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Не найдено.\n");
        return;
    }

    printf("Введите новую должность: ");
    getchar();
    fgets(database[index].desired_position, 50, stdin);
    database[index].desired_position[strlen(database[index].desired_position) - 1] = '\0';

    printf("Введите новую зарплату: ");
    scanf("%lf", &database[index].expected_salary);

    printf("Введите новый статус: ");
    getchar();
    fgets(database[index].status, 20, stdin);
    database[index].status[strlen(database[index].status) - 1] = '\0';

    printf("Обновлено.\n");
}

void save_to_file(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) {
        printf("Ошибка файла.\n");
        return;
    }
ока (без пробелов), %lf - double
    for (int i = 0; i < count; i++) {
        fprintf(f, "%d %s %s %lf %s\n", 
                database[i].id, database[i].full_name, 
                database[i].desired_position, database[i].expected_salary, database[i].status);
    }
    fclose(f);
    printf("Сохранено в файл.\n");
}

void load_from_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Файл не найден. Начинаем с пустой базы.\n");
        return;
    }

    Candidate c;
    while (fscanf(f, "%d %s %s %lf %s", &c.id, c.full_name, c.desired_position, &c.expected_salary, c.status) == 5) {
        if (count >= capacity) {
            capacity = capacity * 2;
            database = (Candidate*)realloc(database, capacity * sizeof(Candidate));
        }
        database[count] = c;
        count++;
    }
    fclose(f);
    printf("Загружено %d записей.\n", count);
}

void print_menu() {
    printf("\n=== БАЗА КОМПАНИИ ПО НАЙМУ ===\n");
    printf("1. Вывести всех\n");
    printf("2. Добавить\n");
    printf("3. Поиск (должность и статус)\n");
    printf("4. Удалить\n");
    printf("5. Редактировать\n");
    printf("0. Выход\n");
    printf("Введите номер: ");
}
