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
