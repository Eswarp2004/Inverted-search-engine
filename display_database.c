#include "main.h"

int display_database(hash_t* arr)
{
    printf("\n===================== DATABASE CONTENT =====================\n");

    for(int i = 0; i < 27; i++)
    {
        if(arr[i].link != NULL)
        {
            printf("\n------------------------------------------------------------\n");
            printf("Index [%d]\n", i);
            printf("------------------------------------------------------------\n");

            main_list* mtemp = arr[i].link;

            // Traverse all words in this hash index.
            while(mtemp != NULL)
            {
                printf("\n  Word        : %-20s | File Count : %d\n",mtemp->word, mtemp->file_count);

                printf("  --------------------------------------------------------\n");

                sub_list* stemp = mtemp->slink;

                // Traverse all files where the current word appears.
                while(stemp != NULL)
                {
                    printf("     -> File : %-20s | Word Count : %d\n",stemp->filename, stemp->word_count);

                    stemp = stemp->sub_link;
                }

                mtemp = mtemp->mlink;
            }
        }
    }

    printf("\n===================== END OF DATABASE ======================\n");
}
