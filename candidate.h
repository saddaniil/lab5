#ifndef CANDIDATE_H
#define CANDIDATE_H

struct Candidate {
    int id;
    char full_name[100];
    char desired_position[50];
    double expected_salary;
    char status[20];
    struct Candidate *next;
};

extern struct Candidate *head;

void init_list();
void free_list();
void add_candidate();
void print_all();
void search_candidates();
void delete_candidate();
void edit_candidate();
void save_to_file(const char *filename);
void load_from_file(const char *filename);
void print_menu();

#endif
