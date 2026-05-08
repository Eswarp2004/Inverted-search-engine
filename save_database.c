#include "main.h"

int save_database(hash_t* arr)
{
    printf("Enter the file name to save the database : ");
    char filename[20];
    scanf("%s",filename);
    /* Restrict save target to text files for consistency with project I/O. */
    if(strstr(filename,".txt") == NULL)
    {
        printf("Invalid file name. Please provide a .txt file.\n");
        return FAILURE;
    }
    FILE* fptr = fopen(filename,"w");
    if(fptr == NULL)
    {
        printf("Error opening file for writing.\n");
        return FAILURE;
    }
    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            main_list* mtemp = arr[i].link;

            /* Write each word entry and all associated file-count pairs. */
            while(mtemp != NULL)
            {
                fprintf(fptr, "\nWord        : %-20s\n", mtemp->word);
                fprintf(fptr, "File Count  : %d\n", mtemp->file_count);
                fprintf(fptr, "---------------------------------------------\n");

                sub_list* stemp = mtemp->slink;

                while(stemp != NULL)
                {
                    fprintf(fptr,"   -> %-20s | Count : %d\n",stemp->filename,stemp->word_count);

                    stemp = stemp->sub_link;
                }

                fprintf(fptr, "---------------------------------------------\n");
                mtemp = mtemp->mlink;
            }
        }
    }
    fclose(fptr);
    printf("Database successfully saved to %s\n", filename);
    return SUCCESS;
}
