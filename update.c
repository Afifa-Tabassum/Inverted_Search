#include "inverted.h"

int update_database(M_node *HT[], F_node **head) 
{
    char filename[100];

    printf("Enter filename to update database: ");
    scanf("%s", filename);

    // Validate single file
    if (validate_file(filename, head) == FAILURE) {
        fprintf(stderr, RED "INFO: File '%s' validation failed.\n" RESET, filename);
        return FAILURE;
    }

    // Open file and load data
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        fprintf(stderr, RED "INFO: Could not open file '%s'.\n" RESET, filename);
        return FAILURE;
    }

    rewind(fp);
    load_data(fp, filename, HT);
    fclose(fp);

    printf(GREEN "INFO: Database updated with file '%s'.\n" RESET, filename);
    return SUCCESS;
}
