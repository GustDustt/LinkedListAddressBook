#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include "address_book.h"

volatile sig_atomic_t is_running = 1; 

void sig_handler(int signum) {
    is_running = 0;
}

void sig_handler_2(int signum) {
    is_running = 2;
}

void get_file_path(char *full_path) 
{
    char *home = getenv("HOME");
    
    if (home != NULL) {
        snprintf(full_path, 256, "%s/addresses.csv", home);
        if (access(full_path, F_OK) == 0) {
            return;
        }
    }
    
    strcpy(full_path, "addresses.csv"); 
}

int main() 
{
    char path[256];
    get_file_path(path);
    
    struct Person *head = NULL;

    struct sigaction sa;
    sa.sa_handler = sig_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;

    sigaction(SIGINT,  &sa, NULL);
    sigaction(SIGTERM, &sa, NULL);
    sigaction(SIGQUIT, &sa, NULL);

    struct sigaction sa_hup;
    sa_hup.sa_handler = sig_handler_2;
    sigemptyset(&sa_hup.sa_mask);
    sa_hup.sa_flags = 0;
    sigaction(SIGHUP, &sa_hup, NULL);

    FILE *fp = fopen(path, "r");

    if (fp == NULL) {
        printf("Nerastas file at %s. Pradedam su tuscia knyga.\n", path);
    } else {
        load_addresses(fp, &head);
        fclose(fp);
    }

    while(is_running == 1) {
        int choice = show_menu(head); 
        handle_choice(choice, &head); 
    }

    if (is_running == 0)
        abrupt_exit(head);
    else
        no_save_exit(head);

    return 0;
}