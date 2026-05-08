// Project Name : Inverted Search
// Name   : P. PENCHALA ESWAR
// Class  : DSA Module(25034F)
// ID     : 25012_005
// Date   : 03 - 03 - 2026
//discription : This project implements an inverted search engine that allows users to create a database of words and their corresponding 
//				file names. The program reads file names from the command line, validates them, and creates a database using a hash table. 
//				Users can display the database, search for specific words, update the database with new files, and save the database to a 
//				file. The program provides a menu-driven interface for user interaction.

#include"main.h"

int main(int argc,char* argv[])
{
	Flist* head = NULL;
	int opt;
	int update_db = 0; // Tracks whether initial DB creation is done.
	hash_t arr[27];

	// Initialize hash table slots: 0-25 for a-z and 26 for non-alphabet bucket.
	for(int i = 0;i<27;i++)
	{
		arr[i].index = i;
		arr[i].link = NULL;
	}

	if(argc > 1)
	{
		if(read_and_validate(argc,argv,&head) !=  DUPLICATE)
		{
			printf("File names are valid\n");
			print_list(head);
			while(1)
			{
				// Menu-driven operations on the in-memory inverted index.
				printf("\n1. Create Database\n2. Display Database\n3. Search database\n4. Update Database\n5. Save Database\n6. Exit\nPlease enter your option : ");
				scanf("%d",&opt);
				switch(opt)
				{
					case 1: 
						// Prevent rebuilding the DB from scratch after it is created once.
						if(update_db)
						{
							printf("\nDatabase is already created. Use update to add new files.\n");
						}
						else if(create_database(arr,head) == SUCCESS)
						{
							update_db = 1;
						}
						break;
					case 2:
						display_database(arr);
						break;
					case 3:
						search_database(arr);
						break;
						case 4:
							// Update is valid only after initial DB creation.
							if(!update_db)
							{
								printf("\nCreate database first using option 1, then use update.\n");
							}
							else if(update_database(arr,&head) == SUCCESS)
							{
								update_db = 1;
							}
							break;
					case 5:
						save_database(arr);
						break;
					case 6:
						printf("\nExiting the program...\n");
						return SUCCESS;
					default:
						printf("Invalid option\n Please enter a valid option\n");
				}
			}
		}
		else
		{
			printf("\nFile name are invalid\n");
		}
	}
	else
	{
		printf("\nNo file names provided\n");
	}
}
