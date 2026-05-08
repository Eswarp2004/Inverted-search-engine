#include"main.h"

int read_and_validate(int argc,char*argv[],Flist** head)
{
	/* Validate extension, existence, non-empty content, and duplicate file names. */
	for(int i =1;i< argc;i++)
	{
		if(strstr(argv[i],".txt") != NULL)
		{
			FILE*fptr = fopen(argv[i],"r");
			if(fptr!= NULL)
			{
				/* Empty files are skipped to avoid creating empty DB entries. */
				fseek(fptr,0,SEEK_END);
				if(ftell(fptr))
				{
					if(insert_last(head,argv[i]) == DUPLICATE)
					{
						printf("\n%s is a duplicate file\n",argv[i]);
					}
					else
					{
						printf("\n%s file is successfully added in list\n",argv[i]);
					}
				}
				else
				{
					printf("\n%s file is empty\n",argv[i]);
				}
			}
			else
			{
				printf("\n%s this file is not present in this folder\n",argv[i]);
			}
		}
		else
		{
			printf("\n%s is not a .txt file\n",argv[i]);
		}
	}
}

