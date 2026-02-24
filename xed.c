// Mandy Liu
// // mliu6758@sdsu.edu 
// // CS 530 Fall 2025
// // Assignment #1, Hexadecimal Editor 
// // xed.c



#include <stdio.h>
#include <stdlib.h> 
#include <stdbool.h>
#include <string.h>
#include <ctype.h> 

int HandleCommandlineParameters(int argc, char* argv[], bool* hexMode, int* lineSize, char** fileName) {
	if (argc > 3) {
		printf("ERROR: invalid arguments\n\n"); 
		return 1; 
	}

	if (argc == 1) { // when no commandline parameters used, print data in hex mode and the executable
		*fileName = argv[0]; 
		return 0; 
	} else if (argc == 2) {
		*fileName = argv[1]; 
		return 0; 
	} else { 
		if (0 == strcmp(argv[1], "-b")) {
			*hexMode = false;
			*lineSize = 6; 
			*fileName = argv[2]; 
			return 0; 
		} else if (0 == strcmp(argv[2], "-b")) {
			*hexMode = false; 
			*lineSize = 6;
			*fileName = argv[1]; 
			return 0; 
		}  else { // throw error exception
			puts("ERROR cannot find the command option of -b"); 
			return 2;
		}
	}
}

int PrintFileContent(char* fileName, int lineLen, bool hexMode) { // for reading certain bytes of data from the file in loop
	unsigned char buf[20] = { 0 }; 
	
	FILE *file = fopen(fileName, "rb"); // open file in binary mode
	if (file == NULL) {
		printf("ERROR opening file %s\n\n", fileName); 
		return 3;
	}

	fseek(file, 0, SEEK_END); 
	int fileSize = ftell(file); 
	rewind(file); // put file pointer back to file's beginning

	int startAddress = 0; // binary format 
	char byteString[150] = { 0 }; 
	char asciiString[40] = { 0 }; 
	char oneByte[10] = { 0 }; 

	while (fileSize > 0) {
		int lineBufferSize = fileSize > lineLen? lineLen : fileSize; 
		fileSize -= lineLen; 

		fread(buf, 1, lineBufferSize, file); 
		
		for (int i = 0, j = 0; i < lineBufferSize; i++) { 
			if (hexMode) {
				sprintf(oneByte, "%02x ", buf[i]); 
			} else { // in binary format
				memset(oneByte, 0x00, sizeof(oneByte)); 
				for (int m = 0, n = 7; n >= 0; m++, n--) {
					oneByte[m] = (buf[i] & (1 << i) ? '1' : '0'; 
				}
			oneByte[8] = ' '; // space separator 
		}

		strcat(byteString, (const char*) oneByte); 
		asciiString[j++] = isprint(buf[i])? buf[i] : '.'; // check if character is printable  
		}
	
		char byteStr[150] = { 0 }; // if last line is not long enough, print more spaces at the end
		if (hexMode) {
			sprintf(byteStr, "%-48s", byteString); 
		} else {
			sprintf(byteStr, "%-54s", byteString); 
		}

		printf("%08X   %s    %s\n", startAddress, byteStr, asciiString); 

		memset(byteString, 0x00, sizeof(byteString)); 
		memset(asciiString, 0x00, sizeof(asciiString)); 
		memset(byteStr, 0x00, sizeof(byteStr)); 
	
		startAddress += lineBufferSize; 
	}

	fclose(file); 
	return 0; 
}



int main(int argc, char *argv[]) { 

	bool hexMode = true;
	int lineLength = 16; 
	char* fileName = NULL; // if false, print data in binary format

	int ret = HandleCommandlineParameters(argc, argv, &hexMode, &lineLength, &fileName); 
	if (ret != 0) {
		return ret;
	}
 
	return PrintFileContent(fileName, lineLength, hexMode); 
}
