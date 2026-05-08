#include "main.h"
int update_database(hash_t* arr,Flist** head)
{
    printf("Enter the file name to update the database : ");
    char filename[20];
    scanf("%s",filename);
   
    Flist* temp = *head;
    /* Reuse existing validator by emulating a 2-arg argv input. */
    char* argv[] = {"./a.out",filename};
    while(temp->File_link != NULL)
    {
        temp = temp->File_link;
    }

    if(read_and_validate(2,argv,head) !=  DUPLICATE)
    {

        if(temp->File_link == NULL)
        {
            /* Validation accepted, but no new node means file already existed. */
            printf("\nNo new file was added to update.\n");
            return FAILURE;
        }

        printf("File names are valid\n");
        print_list(*head);
        /* Build index only for the newly appended file node. */
        create_database(arr,temp->File_link);
        return SUCCESS;
    }
    else
    {
        printf("\nFile name are invalid\n");
        return FAILURE;
    }
}
