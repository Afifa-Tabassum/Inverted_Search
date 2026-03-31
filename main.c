#include "inverted.h"

int main(int argc, char *argv[])
{
    F_node *head = NULL;
    M_node *HT[27] = {NULL} ;

    if (argc < 2) {
        fprintf(stderr,RED "INFO: Minimum 1 filename must be passed.\n" RESET);
        return FAILURE;
    }

    // Validate files and build linked list
    int valid_count = 0, invalid_count = 0;

    for (int i = 1; i < argc; i++) 
	{
        if (validate_file(argv[i], &head) == SUCCESS) {
            valid_count++;
        } else {
            invalid_count++;
        }
    }

    printf(GREEN "INFO: %d valid files added successfully, %d invalid files ignored.\n" RESET, valid_count, invalid_count);

	// Print accepted filenames
    print_filenames(head);

    int option;
    do
    {
	printf("\nSelect your choice among following operations:\n1. Create Database\n2. Display Database\n3. Save Database\n4. Search\n5. Update Database\n6. Exit\n\nEnter your choice : ");

	scanf("%d", &option);

	switch (option)
	{
	    case 1:
		create_database(HT, head);
		printf(GREEN "INFO: Database created successfully!\n" RESET);
		break;

	    case 2:
		display_database(HT);
		break;

	    case 3:
		save_database(HT);
		break;

	    case 4:
		search_database(HT);
		break;

	    case 5:
		update_database(HT, &head);
		break;

	    case 6:
		break;

	    default:
		printf(RED "INFO : Please enter the valid option\n" RESET);
	}
    }while( option != 6 );

    return 0;
}
