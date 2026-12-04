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
        capacity *= 2;
        database = (Candidate*)realloc(database, capacity * sizeof(Candidate));
        if (database == NULL) {
            printf("Ошибка выделения памяти!\n");
            exit(1);
        }
    }

    Candidate c;
    c.id = count + 1;
    
    printf("Введите ФИО: ");
    getchar(); 
    fgets(c.full_name, 100, stdin);
    c.full_name[strcspn(c.full_name, "\n")] = 0;

    printf("Введите желаемую должность: ");
    fgets(c.desired_position, 100, stdin);
    c.desired_position[strcspn(c.desired_position, "\n")] = 0;

    printf("Введите ожидаемую зарплату: ");
    scanf("%lf", &c.expected_salary);

    printf("Введите статус (В поиске/Нанят): ");
    getchar();
    fgets(c.status, 50, stdin);
    c.status[strcspn(c.status, "\n")] = 0;

    database[count] = c;
    count++;
    printf("Соискатель успешно добавлен!\n");
}


void print_all() {
    if (count == 0) {
        printf("База пуста.\n");
        return;
    }
    printf("\n--- Список соискателей ---\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | ФИО: %s | Должность: %s | Зарплата: %.2f | Статус: %s\n",
               database[i].id, database[i].full_name, 
               database[i].desired_position, database[i].expected_salary, database[i].status);
    }
}


void search_candidates() {
    char search_pos[100], search_status[50];
    printf("Введите должность для поиска (или Enter чтобы пропустить): ");
    getchar();
    fgets(search_pos, 100, stdin);
    search_pos[strcspn(search_pos, "\n")] = 0;

    printf("Введите статус для поиска (или Enter чтобы пропустить): ");
    fgets(search_status, 50, stdin);
    search_status[strcspn(search_status, "\n")] = 0;

    int found = 0;
    for (int i = 0; i < count; i++) {
        int match_pos = (strlen(search_pos) == 0) || (strstr(database[i].desired_position, search_pos) != NULL);
        int match_stat = (strlen(search_status) == 0) || (strstr(database[i].status, search_status) != NULL);
        
        if (match_pos && match_stat) {
            printf("ID: %d | ФИО: %s | Должность: %s | Зарплата: %.2f | Статус: %s\n",
                   database[i].id, database[i].full_name, 
                   database[i].desired_position, database[i].expected_salary, database[i].status);
            found++;
        }
    }
    if (found == 0) printf("Ничего не найдено.\n");
}

#ifndef CANDIDATE_H
#define CANDIDATE_H

typedef struct {
    int id;
    char full_name[100];
    char desired_position[50];
    double expected_salary;
    char status[20];
} Candidate;

extern Candidate *database;
extern int count;
extern int capacity;

void init_database();
void free_database();
void add_candidate();
void print_all();
void search_candidates();
void delete_candidate();
void edit_candidate();
void save_to_file(const char *filename);
void load_from_file(const char *filename);
void print_menu();

#endif
