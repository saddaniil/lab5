#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "candidate.h"

struct Candidate *head = NULL;

void init_list() {
    head = NULL;
}

void free_list() {
    struct Candidate *current = head;
    while (current != NULL) {
        struct Candidate *next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
}

void add_candidate() {
    struct Candidate *new_node = (struct Candidate*)malloc(sizeof(struct Candidate));
    
    printf("Введите ФИО: ");
    getchar();
    fgets(new_node->full_name, 100, stdin);
    new_node->full_name[strlen(new_node->full_name) - 1] = '\0';

    printf("Введите должность: ");
    fgets(new_node->desired_position, 50, stdin);
    new_node->desired_position[strlen(new_node->desired_position) - 1] = '\0';

    printf("Введите зарплату: ");
    scanf("%lf", &new_node->expected_salary);

    printf("Введите статус: ");
    getchar();
    fgets(new_node->status, 20, stdin);
    new_node->status[strlen(new_node->status) - 1] = '\0';

    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        new_node->id = 1;
    } else {
        struct Candidate *current = head;
        int counter = 1;
        while (current->next != NULL) {
            current = current->next;
            counter++;
        }
        current->next = new_node;
        new_node->id = counter + 1;
    }
    printf("Добавлено!\n");
}

void print_all() {
    if (head == NULL) {
        printf("База пуста.\n");
        return;
    }
    struct Candidate *current = head;
    printf("\n--- Список ---\n");
    while (current != NULL) {
        printf("ID: %d | ФИО: %s | Должность: %s | Зарплата: %.2f | Статус: %s\n",
               current->id, current->full_name, 
               current->desired_position, current->expected_salary, current->status);
        current = current->next;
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
    struct Candidate *current = head;
    while (current != NULL) {
        if (strcmp(current->desired_position, search_pos) == 0 && 
            strcmp(current->status, search_status) == 0) {
            printf("Найдено: ID: %d | ФИО: %s\n", current->id, current->full_name);
            found++;
        }
        current = current->next;
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

void delete_candidate() {
    int id;
    printf("Введите ID для удаления: ");
    scanf("%d", &id);

    struct Candidate *current = head;

    while (current != NULL) {
        if (current->id == id) {
            if (current->next != NULL) {
                struct Candidate *temp = current->next;
                current->id = temp->id;
                strcpy(current->full_name, temp->full_name);
                strcpy(current->desired_position, temp->desired_position);
                current->expected_salary = temp->expected_salary;
                strcpy(current->status, temp->status);
                current->next = temp->next;
                free(temp);
            } else {
                printf("Удаление последнего элемента...\n");
            }
            printf("Удалено.\n");
            return;
        }
        current = current->next;
    }
    printf("Не найдено.\n");
}

void edit_candidate() {
    int id;
    printf("Введите ID для редактирования: ");
    scanf("%d", &id);

    struct Candidate *current = head;
    while (current != NULL && current->id != id) {
        current = current->next;
    }

    if (current == NULL) {
        printf("Не найдено.\n");
        return;
    }

    printf("Введите новую должность: ");
    getchar();
    fgets(current->desired_position, 50, stdin);
    current->desired_position[strlen(current->desired_position) - 1] = '\0';

    printf("Введите новую зарплату: ");
    scanf("%lf", &current->expected_salary);

    printf("Введите новый статус: ");
    getchar();
    fgets(current->status, 20, stdin);
    current->status[strlen(current->status) - 1] = '\0';
    printf("Обновлено.\n");
}

void save_to_file(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (f == NULL) { return; }
    
    struct Candidate *current = head;
    while (current != NULL) {
        fprintf(f, "%d %s %s %lf %s\n", 
                current->id, current->full_name, 
                current->desired_position, current->expected_salary, current->status);
        current = current->next;
    }
    fclose(f);
    printf("Сохранено в файл.\n");
}

void load_from_file(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) { return; }

    struct Candidate temp;
    while (fscanf(f, "%d %s %s %lf %s", &temp.id, temp.full_name, temp.desired_position, &temp.expected_salary, temp.status) == 5) {
        struct Candidate *new_node = (struct Candidate*)malloc(sizeof(struct Candidate));
        *new_node = temp;
        new_node->next = NULL;

        if (head == NULL) {
            head = new_node;
        } else {
            struct Candidate *current = head;
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = new_node;
        }
    }
    fclose(f);
    printf("База загружена.\n");
}


void print_menu() {
    printf("\n=== БАЗА КОМПАНИИ ПО НАЙМУ ===\n");
    printf("1. Вывести всех\n");
    printf("2. Добавить\n");
    printf("3. Поиск\n");
    printf("4. Удалить\n");
    printf("5. Редактировать\n");
    printf("0. Выход\n");
    printf("Введите номер: ");
}
