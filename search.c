#include "inverted.h"

void search_database(M_node *HT[])
{
    int empty = 1;    // Check if database is empty
    for (int i = 0; i < 27; i++) 
    {
        if (HT[i] != NULL) 
        {
            empty = 0;
            break;
        }
    }

    if (empty) {
        printf(RED "\nINFO: Database is empty. Nothing to search.\n" RESET);
        return;
    }

    char search[50];
    printf("Enter the word to search: ");
    scanf("%s", search);

    int found = 0;

    // Traverse all 27 buckets
    for (int i = 0; i < 27; i++) 
    {
        M_node *mtemp = HT[i];
        while (mtemp) 
        {
            if (strcmp(mtemp->word, search) == 0) 
            {
                found = 1;
                printf(GREEN "\nINFO: Word '%s' found in %d file(s):\n" RESET,
                       search, mtemp->file_count);

                S_node *stemp = mtemp->sub_link;
                while (stemp) 
                {
                    printf(BLUE "%s : %d\n" RESET, stemp->filename, stemp->word_count);
                    stemp = stemp->sub_link;
                }
            }
            mtemp = mtemp->main_link;
        }
    }

    if (!found) {
        printf(RED "\nINFO: Word '%s' not found in database.\n" RESET, search);
    }
}