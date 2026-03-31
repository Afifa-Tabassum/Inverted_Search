#include "inverted.h"

void save_database(M_node *HT[])
{
    char filename[100];
    printf("Enter the filename to save database: ");
    scanf("%s", filename);

    FILE *fp = fopen(filename, "w");
    if (!fp) {
        fprintf(stderr, RED "INFO: Could not open '%s' for writing.\n" RESET, filename);
        return;
    }

    // format
    fprintf(fp, "$index::word::filecount::filename:wordcount$\n");

    // Write each word entry
    for (int i = 0; i < 27; i++) 
    {
        M_node *mtemp = HT[i];
        while (mtemp) 
        {
            fprintf(fp, "$%d::%s::%d", i, mtemp->word, mtemp->file_count);

            S_node *stemp = mtemp->sub_link;
            while (stemp) 
            {
                fprintf(fp, "::%s:%d", stemp->filename, stemp->word_count);
                stemp = stemp->sub_link;
            }

            fprintf(fp, "$");
            fprintf(fp, "\n"); // end of one word entry
            mtemp = mtemp->main_link;
        }
    }

    fclose(fp);
    printf(GREEN "INFO: Database successfully saved to '%s'.\n" RESET, filename);
}