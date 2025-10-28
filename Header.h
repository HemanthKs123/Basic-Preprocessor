#ifndef HEADER_H
#define HEADER_H

// Header Files
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Macros
#define FAILURE					   -1
#define SOURCE_FILE			 		10
#define PREPROCESSOR_FILE	 		20
#define HEADER_FILE			 		30
#define FILE_PERM			 		0666
#define START				 		1
#define RESET				 		0
#define SIZE				 		1
#define STANDARD_HEADER_FILE 	    5	
#define USER_DEFINED_HEADER_FILE    10
#define GREEN            			"\033[1;32m"
#define NORMAL           			"\x1b[0m"
#define RED              			"\x1b[031m"

// Function Prototypes
void Validate_CLA(int argc,char **argv);
void Preprocess(char *File_Name);
int  Open_File(char *File_Name,int File_Type);
void Header_File_Inclusion(char *Header_File,int Preprocessor_FD);
void Remove_Comments(int Source_FD,char Token);
void Close_File(int FD); 

#endif

