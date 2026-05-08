#include "main.h"
int create_database(hash_t *arr,Flist* head)
{
   Flist* temp = head;
   char input_word[20];
   int index;
   /* Process each input file and insert words into hash-based inverted index. */
   while(temp != NULL)
   {
        FILE *fptr = fopen(temp->str,"r");
        while(fscanf(fptr, "%s", input_word) != EOF)
        {
            /* Bucket selection by first character; non-letters use index 26. */
            if(islower(input_word[0]))
            {
                index = input_word[0] - 'a'; 
            }
            else if(isupper(input_word[0]))
            {
                index = input_word[0] - 'A';
            }
            else
            {
                index = 26;
            }
            if(arr[index].link == NULL)
            {
                /* First word entry in this bucket. */
                main_list* mnew = malloc(sizeof(main_list));
                if(mnew == NULL)
                {
                    return FAILURE;
                }
                sub_list* snew = malloc(sizeof(sub_list));
                if(snew == NULL)
                {
                    return FAILURE;
                }
                mnew->file_count = 1;
                strcpy(mnew->word,input_word);
                mnew->slink = snew;
                mnew->mlink = NULL;

                mnew->slink = snew;
                snew->word_count = 1;
                strcpy(snew->filename,temp->str);
                snew->sub_link = NULL;

                arr[index].link = mnew;
            }
            else
            {
                main_list *mtemp1 = arr[index].link, *mprev = NULL;
                /* Search if word already exists in current bucket chain. */
                while(mtemp1 != NULL)
                {
                    if(strcmp(mtemp1->word,input_word)== 0)
                    {
                        sub_list*stemp = mtemp1->slink,*sprev = NULL;
                        /* Check if current file already has an entry for this word. */
                        while(stemp != NULL)
                        {
                            if(strcmp(stemp->filename,temp->str) == 0)
                            {
                                (stemp->word_count)++;
                                break;
                            }
                            sprev = stemp;
                            stemp = stemp->sub_link;
                        }
                        if(stemp == NULL)
                        {
                            /* Word appears in a new file: append sub node. */
                            sub_list* snew = malloc(sizeof(sub_list));
                            if(snew == NULL)
                            {
                                return FAILURE;
                            }
                            snew->word_count = 1;
                            strcpy(snew->filename,temp->str);
                            snew->sub_link = NULL;

                            sprev->sub_link = snew;
                            /* Increment file count only when word appears in a new file. */
                            (mtemp1->file_count)++;
                        }
                        break;
                    }
                    else
                    {
                        mprev = mtemp1;
                        mtemp1 = mtemp1->mlink;
                    }
                }
                if(mtemp1 == NULL)
                {
                    /* New word in existing bucket: append main node. */
                    main_list* mnew = malloc(sizeof(main_list));
                    if(mnew == NULL)
                    {
                        return FAILURE;
                    }
                    sub_list* snew = malloc(sizeof(sub_list));
                    if(snew == NULL)
                    {
                        return FAILURE;
                    }
                    mnew->file_count = 1;
                    strcpy(mnew->word,input_word);
                    mnew->slink = snew;
                    mnew->mlink = NULL;

                    mnew->slink = snew;
                    snew->word_count = 1;
                    strcpy(snew->filename,temp->str);
                    snew->sub_link = NULL;

                    mprev->mlink = mnew;
                }
            }
        }
        temp = temp->File_link;
   }

    printf("\n=============================================\n");
    printf("Database created successfully.\n");
    printf("=============================================\n");
    /* Optional immediate display after database creation. */
    while(1)
    {
        printf("\nDo you want to display the database? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if(choice == 'y' || choice == 'Y')
        {
            display_database(arr);
            break;
        }
        else if(choice == 'n' || choice == 'N')
        {
            break;
        }
        else
        {
            printf("Invalid input. Please enter 'y' or 'n'.\n");
        }
    }
    return SUCCESS;
}
