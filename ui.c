#include "address_book.h"

void clean_newline(char *str) {
    str[strcspn(str, "\r\n")] = 0;
}

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int show_menu(struct Person* head) 
{
    print_list(head);
    printf("1. Add\n2. Delete\n3. Find by pos\n4. Find by name, surname, email or phone number\n5. Save and exit\n6. Exit, but don't save\n");
    int choice;
    while (scanf("%d", &choice) != 1) {
        if (is_running != 1 || feof(stdin) || ferror(stdin)) {
            return -1;
        }
        printf("Invalid input. Please enter a number only: ");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        if (c == EOF) {
            return -1;
        }
    }
    clear_input();
    return choice;
}

void handle_buffer_overflow(const char *str) {
    if (strchr(str, '\n') == NULL) {
        clear_input();
    }
}

struct Person* request_info(){
    struct Person *info = malloc(sizeof(struct Person));
    if (info == NULL) {
        printf("Error: Memory allocation nepavyko\n");
        return NULL;
    }

    info->next = NULL;

    printf("Name: ");
    fgets(info->name, sizeof(info->name), stdin);
    handle_buffer_overflow(info->name);
    clean_newline(info->name);

    printf("Surname: ");
    fgets(info->surname, sizeof(info->surname), stdin);
    handle_buffer_overflow(info->surname);
    clean_newline(info->surname);

    printf("Email: ");
    fgets(info->email, sizeof(info->email), stdin);
    handle_buffer_overflow(info->email);
    clean_newline(info->email);

    printf("Phone number: ");
    fgets(info->number, sizeof(info->number), stdin);
    handle_buffer_overflow(info->number);
    clean_newline(info->number);

    return info;
}

void handle_position(int choice, struct Person **head)
{
    switch(choice){
        case 1: {
            struct Person *info = request_info();
            *head = address_node_at_front(*head, info);
            break;
        }
        case 2: {
            struct Person *info = request_info();
            add_to_list(head, info);
            break;
        }
        case 3: {
            printf("What position?\n");
            int pos;
            while (scanf("%d", &pos) != 1) {
                if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                    return;
                }
                printf("Invalid input. Please enter a number only: ");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) {
                    return;
                }
            }
            clear_input();
            struct Person *oldNode=request_info();
            *head = address_node_anywhere(*head, pos, oldNode);
            break;
        }
        default :
            printf("Invalid menu selection\n");
            break;
    }
}


void handle_delete(int choice, struct Person **head)
{
    switch(choice){
        case 1: {
            printf("What position?\n");
            int pos;
            while (scanf("%d", &pos) != 1) {
                if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                    return;
                }
                printf("Invalid input. Please enter a number only: ");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) {
                    return;
                }
            }
            clear_input();
            *head = deleteAtPosition(*head,pos);
            break;
        }
        case 2: {
            deleteList(*head);
            *head = NULL;
            break;
        }
        default :
            printf("Invalid menu selection\n");
            break;
    }
}

void find_by_pos(struct Person *head)
{
    printf("What position?\n");
    int pos;
    while (scanf("%d", &pos) != 1) {
        int c;
        while (scanf("%d", &pos) != 1) {
            if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                return;
            }
            printf("Invalid input. Please enter a number only: ");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            if (c == EOF) {
                return;
            }
        }
    }
    clear_input();

    struct Person *Positioned = GetNth(head, pos);
    if (Positioned != NULL){
        printf("\nFound:\nName: %s\nSurname: %s\nEmail: %s\nPhone number: %s\n", 
               Positioned->name, Positioned->surname, Positioned->email, Positioned->number);
        printf("\nShowing list once more:\n");
    } else{
        printf("Position not found. \n");
        printf("\nShowing list once more:\n");
    }
    
}

void find_by_else(struct Person *head, int choice)
{
    char user_input[100];
    printf("Enter: ");
    fgets(user_input, sizeof(user_input), stdin);
    clean_newline(user_input);

    _Bool matched = GetByInfo(head, choice, user_input);
    if (matched == 1){
        printf("\nShowing list once more:\n");
    } else{
        printf("Position not found. \n");
        printf("\nShowing list once more:\n");
    }
}

void save_into_file_exit(struct Person *head)
{
    printf("Saving and exiting.\n");
    char path[256];
    get_file_path(path);
    struct Person* temp;

    FILE *fp = fopen(path, "w");
    if (fp == NULL) {
        printf("Nerastas file at %s.\n", path);
    }
    int count = 0;
    while (head != NULL) {
        count++;
        printf("%d,%s,%s,%s,%s\n",count, head->name, head->surname, head->email, head->number);
        fprintf(fp, "%s,%s,%s,%s\n", head->name, head->surname, head->email, head->number);
        temp = head;
        head = head->next;
        free(temp);
    }


    fclose(fp);
    exit(0);
}

void no_save_exit(struct Person *head)
{
    printf("Exiting without saving.\n");
    deleteList(head);
    exit(0);
}

void abrupt_exit(struct Person *head)
{
    printf("Do you want to save before exiting? (Y/N): ");
    char choice;
    scanf("%c", &choice);
    clear_input();
    
    if (choice == 'Y' || choice == 'y') {
        if (head != NULL) {
            save_into_file_exit(head);
        } else {
            no_save_exit(head);
        }
    } else {
        no_save_exit(head);
    }
}

void handle_choice(int choice, struct Person **head) 
{
    switch(choice) {
        case 1:{
            printf("Where to add by pos?\n1. Front\n2. Back\n3. Specific position\n");
            int sub_choice;
            while (scanf("%d", &sub_choice) != 1) {
                if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                    return;
                }
                printf("Invalid input. Please enter a number only: ");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) {
                    return;
                }
            }
            clear_input();
            handle_position(sub_choice, head);
            break;
        }
        case 2:{
            printf("Where to delete?\n1. Delete by pos\n2. Delete all\n");
            int sub_choice;
            while (scanf("%d", &sub_choice) != 1) {
                if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                    return;
                }
                printf("Invalid input. Please enter a number only: ");
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) {
                    return;
                }
            }
            clear_input();
            handle_delete(sub_choice, head);
            break;
        }
        case 3:
            find_by_pos(*head);
            break;
        case 4: {
            printf("By what do you want to search?\n1. Name\n2. Surname\n3. Email\n4. Phone number\n");
            int sub_choice;
            while (scanf("%d", &sub_choice) != 1) {
                if (is_running != 1 || feof(stdin) || ferror(stdin)) {
                    return;
                }
                printf("Invalid input. Please enter a number only: ");
                
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                if (c == EOF) {
                    return;
                }
            }
            clear_input();
            find_by_else(*head, sub_choice);
            break;
        }
        case 5: {
            save_into_file_exit(*head);
        }
        case 6: {
            printf("Are you sure? (Y/N)\n");
            char sub_choice;
            scanf("%c", &sub_choice);
            clear_input();
            if (sub_choice == 'Y' || sub_choice == 'y'){
                no_save_exit(*head);
                break;
            } else if (sub_choice == 'N' || sub_choice == 'n'){
                int sub_sub_choice = show_menu(*head);
                handle_choice(sub_sub_choice, head);
                break;
            } else{
                printf("Invalid menu selection\n");
                break;
            }
            
        }
        
        default :
            printf("Invalid menu selection\n");
            break;
    }

}