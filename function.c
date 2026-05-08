#include"main.h"

int insert_last(Flist**head,char* file)
{
	/* Create a new file-node to append if the file is not duplicate. */
	Flist* new = malloc(sizeof(Flist));
	strcpy(new->str,file);
	new->File_link = NULL;
	if(*head == NULL)
	{
		*head = new;
	}
	else
	{
		Flist* temp = *head;
		/* Duplicate check while traversing to tail. */
		while(temp->File_link != NULL)
		{
			if(strcmp(temp->str,file) == 0)
			{
				return DUPLICATE;
			}
			temp = temp->File_link;
		}
		if(strcmp(temp->str,file) == 0)
		{
			return DUPLICATE;
		}
		temp->File_link = new;
	}
}

int print_list(Flist* head)
{
	if(head == NULL)
	{
		printf("List is empty\n");
	}
	else
	{
		printf("\n================= FILE NAMES IN THE LIST =================\n");
		/* Print all validated file names in insertion order. */
		while(head != NULL)
		{
			printf("%s -> ",head->str);
			head = head->File_link;
		}
		printf("NULL\n");
		printf("=========================================================\n");
	}
}
		
