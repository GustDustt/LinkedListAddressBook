#ifndef ADDRESS_BOOK_H
#define ADDRESS_BOOK_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

extern volatile sig_atomic_t is_running;

struct Person {
    char name[50];
    char surname[50];
    char email[100];
    char number[20];
    struct Person *next;
};

void load_addresses(FILE *file, struct Person **list);
struct Person* load_address_node(char *address_line);
struct Person* load_node(char *name, char *surname, char *number, char *email);
void add_to_list(struct Person **list, struct Person *person);
void print_list(struct Person *list);
struct Person* address_node_at_front(struct Person *head, struct Person *newNode);
struct Person* address_node_anywhere(struct Person *head, int pos, struct Person *newNode);
struct Person* deleteAtPosition(struct Person *head, int pos);
void deleteList(struct Person *head);
struct Person* GetNth(struct Person *head, int index);
_Bool GetByInfo(struct Person *head, int choice, char *user_input);

void clean_newline(char *str);
void clear_input();
int show_menu(struct Person* head);
struct Person* request_info();
void handle_position(int choice, struct Person **head);
void handle_delete(int choice, struct Person **head);
void find_by_pos(struct Person *head);
void find_by_else(struct Person *head, int choice);
void handle_choice(int choice, struct Person **head);

void save_into_file_exit(struct Person *head);
void no_save_exit();
void get_file_path(char *full_path);
void abrupt_exit(struct Person *head);

void handle_buffer_overflow(const char *str);

#endif