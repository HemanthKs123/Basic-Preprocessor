/*
NAME: HEMANTH KS
DESCRIPTION: STRING REVERSAL
SAMPLE INPUT: HELLO
SAMPLE OUTPUT: OLLEH
*/

#include <stdio.h>

// Function Definition
void Strrev(char *Str)
{	
	int End = 0, Start = 0;
	
	while ( Str[++End] );
	End -= 1;

	while ( Start <= End )
	{
		//Str[Start] ^= Str[End];
		//Str[End]   ^= Str[Start];
		//Str[Start] ^= Str[End];

		char Swap = Str[Start];
		Str[Start] = Str[End];
		Str[End] = Swap;
		++Start;
		--End;
	}
}

// Main Function
int main(void)
{
	char Str[100];
	printf("Enter a String: ");
	scanf("%[^\n]",Str);

	Strrev(Str);
	printf("Reversed String: %s\n",Str);

	return 0;
}

