#include "inverted.h"

/* Function definitions */

// Validate input
int validate_file(char *filename, F_node **head) 
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, RED "INFO: File '%s' not found in directory.\n" RESET, filename);
        return FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fclose(fp);

    if (size <= 0) {
        fprintf(stderr, RED "INFO: File '%s' is empty.\n" RESET, filename);
        return FAILURE;
    }

    if (check_duplicates(*head, filename) == FAILURE) 
    {
        insert_last(head, filename);
        return SUCCESS;
    } else {
        fprintf(stderr, YELLOW "INFO: Duplicate file '%s' ignored.\n" RESET, filename);
        return FAILURE;
    }

    return SUCCESS;
}

int insert_last(F_node **head, char *f_name) 
{
    F_node *new = malloc(sizeof(F_node));
    strcpy(new->f_name, f_name);
    new->link = NULL;

    if (*head == NULL) 
    {
        *head = new;
        return SUCCESS;
    }
    F_node *temp = *head;
    while (temp->link) 
    {
        temp = temp->link;
    }
    temp->link = new;
    return SUCCESS;
}

int check_duplicates(F_node *head, char *f_name) 
{
    while (head) 
    {
        if (strcmp(head->f_name, f_name) == 0) 
        return SUCCESS;
        head = head->link;
    }
    return FAILURE;
}

int print_filenames(F_node *head) 
{
    if (!head) 
    return FAILURE;
    printf(GREEN "INFO: Accepted files:\n" RESET);
    while (head) 
    {
        printf(YELLOW " -> %s" RESET, head->f_name);
        head = head->link;
    }
    return SUCCESS;
}

int get_index(char *word) 
{
    char ch = word[0];
    if (isalpha(ch)) 
    {
        ch = tolower(ch);        // normalize to lowercase
        return ch - 'a';         // 0–25
    }
    return 26; // special characters 
}
