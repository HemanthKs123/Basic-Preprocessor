#include "Header.h"

char *Pre_File;

// Preprocess Function Definition
void Preprocess(char *File_Name)
{
	// Naming the Preprocessor File Extension as .i
	Pre_File = calloc(50,sizeof(char));
	strcpy(Pre_File,File_Name);
	Pre_File[ strlen(Pre_File) - 1 ] = 'i';

	// Calling Open_File Function to Open Source File & Preprocessor File
	int Source_FD = Open_File(File_Name,SOURCE_FILE);
	int Preprocess_FD = Open_File(Pre_File,PREPROCESSOR_FILE);
	
	// Variable Definitions
	char Token;
	int Bytes_Read = START;

	// Running a Loop Until Bytes_Read Reaches 0
	while ( Bytes_Read )
	{
		// Reading SIZE Bytes From Source_FD
		Bytes_Read = read(Source_FD,&Token,SIZE);

		// Checking Whethet Token is '/' or Not
		if ( Token == '/' )
		{
			char Next_Token;

			// Reading Next Token
			read(Source_FD,&Next_Token,SIZE);
			
			// Calling Remove_Comments Function if Next_Token is '/' or '*'
			if ( Next_Token == '/' || Next_Token == '*' )
			{
				Remove_Comments(Source_FD,Next_Token);
				Token = RESET;
			}
		}

		// Checking Whether Token is '#' or Not
		else if ( Token == '#' )
		{
			// Declaring a Temporary Buffer & Ind
			char Buffer[100];
			int Ind = RESET;

			// Storing Token in Buffer
			Buffer[Ind++] = Token;

			// Storing Tokens in Buffer Until New Line '\n'
			while ( read(Source_FD,&Token,SIZE) && Token != '\n' )
			Buffer[Ind++] = Token;

			// Calling Header_File_Inclusion Function is #include is Present in Buffer
			if ( strstr(Buffer,"#include") )
			Header_File_Inclusion(Buffer,Preprocess_FD);

			// Else Writing Buffer Contents to Preprocessor File
			else
			write(Preprocess_FD,Buffer,strlen(Buffer));

			// Storing New Line Character in Token & Clearing Buffer
			Token = '\n';
			bzero(Buffer,100);
		}

		// Writing Token to Preprocessor File
		write(Preprocess_FD,&Token,SIZE);
	}

	printf("%sINFO: Succesfully Created %s Preprocessor File.\n%s",GREEN,Pre_File,NORMAL);

	// Calling Close_File Function to Close Source & Preprocessor File
	Close_File(Source_FD);
	Close_File(Preprocess_FD);

	// Freeing Pre_File
	free(Pre_File);
}


// Open_File Function Definition
int Open_File(char *File_Name,int File_Type)
{
	int FD;

	// Creating a New File if File_Type is PREPROCESSOR_FILE
	if ( File_Type == PREPROCESSOR_FILE )
	FD = open(File_Name,O_CREAT | O_WRONLY | O_TRUNC,FILE_PERM);

	// Opening File in Read Mode if File is SOURCE_FILE or HEADER_FILE
	else
	FD = open(File_Name,O_RDONLY);

	// Open Validation
	if ( FD == FAILURE )
	{
		// Updating File_Name to Print Error if it is a Standard Header File
		if ( strstr(File_Name,"/usr/") )
		File_Name += 13;

		printf("%sERROR: %s File Doesn't Exist\n",RED,File_Name);
		printf("INFO: Failed to Create %s Preprocessor File!\n%s",Pre_File,NORMAL);

		// Deleting Preprocessor File
		char Command[100];
		sprintf(Command,"rm %s",Pre_File);
		system(Command);
		
		exit(EXIT_FAILURE);
	}
	
	// Returning FD
	return FD;
}

// Remove_Comments Function Definition
void Remove_Comments(int Source_FD,char Token)
{
	char End;

	// Storing '\n' in End if Token is Equal to '/' (Single_Line Comment) 
	if ( Token == '/' )
	End = '\n';

	// Storing '/' in End if Token is Equal to '*' (Multi_Line Comment)
	else if ( Token == '*' )
	End = '/';

	// Skipping Reading Comments
	while ( read(Source_FD,&Token,SIZE) && Token != End )	
	continue;
}

// Header_File_Inclusion Function Definition
void Header_File_Inclusion(char *Header_File,int Preprocess_FD)
{
	// Variables/Strings Declarations
	char File_Name[50];
	int Flag = RESET, Header_FD;

	// Running a Loop Until Header_File Reaches Null Character
	for ( int i = 0; Header_File[i]; i++ )
	{
		// Updating Flag Based on The Type of Header File 

		if ( Header_File[i] == '<' )
		Flag = STANDARD_HEADER_FILE;

		else if ( Header_File[i] == '"' )
		Flag = USER_DEFINED_HEADER_FILE;

		// Extracting Header File Name if Flag is Set
		if ( Flag )
		{
			strcpy(File_Name,&Header_File[i] + 1);
			break;
		}
	}

	// Removing Extra End Character in File_Name
	File_Name[ strlen(File_Name) - 1 ] = '\0';

	// Getting File_Path For STANDARD_HEADER_FILE & Calling Open_File Function with File_Path
	if ( Flag == STANDARD_HEADER_FILE )
	{
		char File_Path[100];
		sprintf(File_Path,"/usr/include/%s",File_Name);
		Header_FD = Open_File(File_Path,HEADER_FILE);
	}

	// Else Calling Open_File Function with File_Name
	else
	Header_FD = Open_File(File_Name,HEADER_FILE);

	// Getting the Header File Size by Using fstat System Call
	struct stat File_Info;
	fstat(Header_FD,&File_Info);
	int File_Size = File_Info.st_size - 1;

	// Header_Data String Declaration
	char Header_Data[File_Size];
	
	// Reading Header File Data From Header_FD & Storing it in Header_Data
	read(Header_FD,Header_Data,File_Size);
	Header_Data[File_Size] = '\0';

	// Writing Header_Data to Preprocess File
	write(Preprocess_FD,Header_Data,strlen(Header_Data));

	// Calling Close_File Function to Close Header File
	Close_File(Header_FD);
}

// Close_File Function Definition
void Close_File(int FD)
{
	// Closing File
	close(FD);
}

