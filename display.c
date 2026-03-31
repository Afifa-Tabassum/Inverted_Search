#include "inverted.h"

void display_database(M_node *HT[]) 
{
    printf(GREEN "\n------------------------ Inverted Index Database -----------------------\n" RESET);
    printf(BLUE "\n------------------------------------------------------------------------\n" RESET);
    printf(BLUE "%-10s | %-15s | %-10s | %-15s | %-10s\n",
           "Index", "Word", "FileCount", "Filename", "WordCount" RESET);
    printf(BLUE "------------------------------------------------------------------------\n" RESET);

    for (int i = 0; i < 27; i++) 
    {
        M_node *mtemp = HT[i];
        while (mtemp) 
        {
            S_node *stemp = mtemp->sub_link;
            int first = 1; // flag for first filename

            while (stemp) 
            {
                if (first)
                {
                    // Print full row for the first filename
                    printf("Index[%-2d]  | %-15s | %-10d | %-15s | %-10d\n",
                           i, mtemp->word, mtemp->file_count,
                           stemp->filename, stemp->word_count);
                    first = 0;
                }
                else
                {
                    // For subsequent filenames, leave word/filecount blank
                    printf("%-10s | %-15s | %-10s | %-15s | %-10d\n",
                           "", "", "", stemp->filename, stemp->word_count);
                }
                stemp = stemp->sub_link;
            }
            mtemp = mtemp->main_link;
        }
    }

    printf(BLUE "------------------------------------------------------------------------\n" RESET);
}