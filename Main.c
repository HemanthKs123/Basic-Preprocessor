/*
NAME: HEMANTH KS
DATE: 17-08-2024
DESCRIPTION: BASIC PREPROCESSOR
*/

#include "Header.h"

// Main Function having CLA
int main(int argc,char *argv[])
{
	// Calling Validate_CLA Function
	Validate_CLA(argc,argv);

	// Printing a INFO Message
	printf("%sINFO: Preprocessing of %s File has been Started.%s\n",GREEN,argv[1],NORMAL);

	// Calling Preprocess Function
	Preprocess(argv[1]);

	return 0;
}

// Validate_CLA Function Definition
void Validate_CLA(int argc,char **argv)
{
	// Exiting & Printing a Error Message if .c File is Not Passed or if an Invalid File is Passed
	if ( argc == 1 || !strstr(argv[1],".c") )
	{
		printf("%sERROR: Please Pass a <.c File>%s\n",RED,NORMAL);
		printf("%sUSAGE: %s File.c%s\n",GREEN,argv[0],NORMAL);
		exit(EXIT_FAILURE);
	}
}

