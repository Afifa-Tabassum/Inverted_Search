#include "inverted.h"

void create_database(M_node *HT[], F_node *head) 
{
    while (head) 
    {
        FILE *fp = fopen(head->f_name, "r");
        if (!fp) {
            fprintf(stderr, RED "INFO: Could not open file '%s'.\n" RESET, head->f_name);
            head = head->link;
            continue;
        }

        rewind(fp);  // reset to start
        load_data(fp, head->f_name, HT);
        fclose(fp);

        head = head->link;
    }
}

void load_data(FILE *fp, char *filename, M_node *HT[]) 
{
    char word[25];

    // Read each token from the file
    while (fscanf(fp, "%s", word) != EOF) 
    {
        int index = get_index(word);   // decide index (0–25 or 26)

        // Find or create M_node for this word
        M_node *mtemp = HT[index];
        M_node *mprev = NULL;
        while (mtemp && strcmp(mtemp->word, word) != 0) {
            mprev = mtemp;
            mtemp = mtemp->main_link;
        }

        if (!mtemp) {
            M_node *newMain = malloc(sizeof(M_node));
            strcpy(newMain->word, word);
            newMain->file_count = 0;
            newMain->sub_link = NULL;
            newMain->main_link = NULL;

            if (!mprev) HT[index] = newMain;
            else mprev->main_link = newMain;

            mtemp = newMain;
        }

        // Find or create S_node for this file
        S_node *stemp = mtemp->sub_link;
        S_node *sprev = NULL;
        while (stemp && strcmp(stemp->filename, filename) != 0) {
            sprev = stemp;
            stemp = stemp->sub_link;
        }

        if (!stemp) {
            S_node *newSub = malloc(sizeof(S_node));
            strcpy(newSub->filename, filename);
            newSub->word_count = 1;
            newSub->sub_link = NULL;

            if (!sprev) mtemp->sub_link = newSub;
            else sprev->sub_link = newSub;

            mtemp->file_count++;
        } else {
            stemp->word_count++;   // increment count if already exists
        }
    }
}