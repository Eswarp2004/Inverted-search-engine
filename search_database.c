#include "main.h"

int search_database(hash_t *arr)
{
    char search_word[20];
    printf("Enter the word to search : ");
    scanf("%s",search_word);
    int index;
    /* Compute same bucket rule used during DB creation. */
    if(islower(search_word[0]))
    {
        index = search_word[0] - 'a';
    }
    else if(isupper(search_word[0]))
    {
        index = search_word[0] - 'A';
    }
    else
    {
        index = 26;
    }
   if(arr[index].link == NULL)
    {
        printf("\n Word \"%s\" not found in database.\n", search_word);
    }
    else
    {
        main_list *mtemp = arr[index].link;
        int found = 0;

        /* Traverse bucket and match exact word string. */
        while(mtemp != NULL)
        {
            if(strcmp(mtemp->word, search_word) == 0)
            {
                found = 1;

                printf("\n=====================================================\n");
                printf(" WORD FOUND\n");
                printf("=====================================================\n");
                printf("Word        : %-20s\n", mtemp->word);
                printf("File Count  : %d\n", mtemp->file_count);
                printf("-----------------------------------------------------\n");

                sub_list *stemp = mtemp->slink;

                /* Print all files and occurrence counts for the found word. */
                while(stemp != NULL)
                {
                    printf("   -> File Name : %-20s | Word Count : %d\n",
                            stemp->filename, stemp->word_count);

                    stemp = stemp->sub_link;
                }

                printf("=====================================================\n");
                break;  
            }

            mtemp = mtemp->mlink;
        }

        if(!found)
        {
            printf("\n Word \"%s\" not found in database.\n", search_word);
        }
    }
}
