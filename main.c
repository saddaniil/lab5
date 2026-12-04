#include <stdio.h>
#include "candidate.h"

int main() {
    const char *filename = "database.txt";
    int choice;

    init_database();
    load_from_file(filename);

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода!\n");
            while (getchar() != '\n');
            continue;
        }

        if (choice == 1) print_all();
        else if (choice == 2) add_candidate();
        else if (choice == 3) search_candidates();
        else if (choice == 4) delete_candidate();
        else if (choice == 5) edit_candidate();
        else if (choice == 0) {
            save_to_file(filename);
            free_database();
            printf("Выход...\n");
            break;
        }
        else {
            printf("Неверный пункт!\n");
        }
    }
    return 0;
}

