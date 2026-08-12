#include "address_book.h"



void load_addresses(FILE *file, struct Person **list) 
{
    char line[128];
    while (fgets(line, sizeof(line), file)){
        struct Person *person = NULL;

        if(strcmp(line, "\n") == 0 || strcmp(line, "\r\n") == 0) {
            continue;
        }
        person = load_address_node(line);
        if (person != NULL) {
            add_to_list(list, person);
        }

    }
}

struct Person* load_address_node(char *address_line)
{
    struct Person *person = NULL;
    char *name;
    char *surname;
    char *number;
    char *email;

    address_line[strcspn(address_line, "\r\n")] = '\0';

    char *running = address_line;

    name    = strsep(&running, ",");
    surname = strsep(&running, ",");
    email   = strsep(&running, ",");
    number  = strsep(&running, ",");

    if (name == NULL || surname == NULL || email == NULL || number == NULL) {
        return NULL;
    }

    person = load_node(name, surname, number, email);
    
    return person;
}

struct Person* load_node(char *name, char *surname, char *number, char *email)
{
    struct Person *person = NULL;
    person = (struct Person*) malloc(sizeof(struct Person));
    if (person == NULL) {
        return NULL;
    }
    strcpy(person->name, name);
    strcpy(person->surname, surname);
    strcpy(person->email, email);
    strcpy(person->number, number);
    person->next = NULL;
    return person;
}

void add_to_list(struct Person **list, struct Person *person)
{
    struct Person* temp = *list;

    if (temp == NULL) {
        *list = person;
        return; 
    }

    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = person;
}

void print_list(struct Person *list) {
    struct Person *temp = list;
    int i = 0;
    while (temp != NULL) {
        i++;
        printf("%d %s %s %s %s\n", i, temp->name, temp->surname, temp->email, temp->number);
        temp = temp->next;
    }
}

struct Person* address_node_at_front(struct Person *head, struct Person *newNode)
{
    newNode->next = head;
    return newNode;
}

struct Person *address_node_anywhere(struct Person *head, int pos, struct Person *oldNode)
{

    if (pos < 1)
        return head;
    if (pos == 1)
    {
        oldNode->next = head;
        return oldNode;
    }

    struct Person *curr = head;

    for (int i = 1; i < pos - 1 && curr != NULL; i++)
    {
        curr = curr->next;
    }

    if (curr == NULL)
        return head;
    oldNode->next = curr->next;
    curr->next = oldNode;

    return head;
}

struct Person* deleteAtPosition(struct Person *head, int pos) {
    if (head == NULL) {
        return NULL;
    }

    struct Person* temp = head;

    if (pos == 1) {
        head = head->next;
        free(temp);
        return head;
    }

    for (int i = 1; temp != NULL && i < pos - 1; i++) {
        temp = temp->next;
    }

    if (temp == NULL || temp->next == NULL) {
        printf("Position out of bounds\n");
        return head;
    }

    struct Person* targetNode = temp->next; 
    temp->next = targetNode->next;
    free(targetNode);

    return head;
}

void deleteList(struct Person *head) {
    struct Person* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

struct Person* GetNth(struct Person *head, int index) {
    struct Person *curr = head;
    int count = 1;
    while (curr != NULL) {
        if (count == index) return curr;
        count++;
        curr = curr->next;
    }
    return NULL;
}

_Bool GetByInfo(struct Person *head, int choice, char *user_input)
{
    struct Person *curr = head;
    _Bool matched = 0;

    while (curr != NULL) {
        switch(choice){
            case 1:
                if (strcasecmp(curr->name, user_input) == 0){
                    printf("\nName: %s\nSurname: %s\nEmail: %s\nPhone number: %s\n", 
                            curr->name, curr->surname, curr->email, curr->number);
                    matched = 1;
                }
                break;
            case 2:
                if (strcasecmp(curr->surname, user_input) == 0){
                    printf("\nName: %s\nSurname: %s\nEmail: %s\nPhone number: %s\n", 
                            curr->name, curr->surname, curr->email, curr->number);
                    matched = 1;
                }
                break;
            case 3:
                if (strcasecmp(curr->email, user_input) == 0){
                    printf("\nName: %s\nSurname: %s\nEmail: %s\nPhone number: %s\n", 
                            curr->name, curr->surname, curr->email, curr->number);
                    matched = 1;
                }
                break;
            case 4:
                if (strcasecmp(curr->number, user_input) == 0){
                    printf("\nName: %s\nSurname: %s\nEmail: %s\nPhone number: %s\n", 
                            curr->name, curr->surname, curr->email, curr->number);
                    matched = 1;
                }
                break;
            default:
                return NULL;
        }
        curr = curr->next;
    }

    return matched;
}