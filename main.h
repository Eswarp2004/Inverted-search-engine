#ifndef main_h
#define main_h

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define DUPLICATE -2

/* Linked list of validated input file names. */
typedef struct File_node
{
	char str[20];
	struct File_node* File_link;
}Flist;

/* Sub node: one file entry for a word with its occurrence count. */
typedef struct subnode
{
	int word_count;
	char filename[20];
	struct subnode* sub_link;
}sub_list;

/* Main node: unique word with list of files where it appears. */
typedef struct main_node
{
	int file_count;
	char word[20];
	sub_list* slink;
	struct main_node* mlink;
}main_list;

/* Hash table bucket: index + chain of words for that bucket. */
typedef struct node
{
	int index;
	main_list* link;
}hash_t;

int read_and_validate(int argc,char*argv[],Flist** head);
int create_database(hash_t* arr,Flist* head);
int display_database(hash_t* arr);
int update_database(hash_t* arr,Flist** head);
int search_database(hash_t* arr);
int save_database(hash_t* arr);


int insert_last(Flist**head,char* file);
int print_list(Flist* head);

#endif

