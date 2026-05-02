#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
	if(argc == 3) {
		int fileSize;
		FILE *file = fopen(argv[1], "r");
		if(file == NULL) {printf("File '%s' does not exist", argv[1]); return -1;}

		fseek(file, 0, SEEK_END);
		fileSize = ftell(file);
		fseek(file, 0, SEEK_SET);

		char text[fileSize];
		char *sheesh;
		fgets(text, fileSize, file);

		sheesh = strtok(text, " ");
		while(sheesh != NULL) {
			sheesh[0] = tolower((unsigned char) sheesh[0]);
			if(!strcmp(argv[2], sheesh)) {
				printf("cum ");
			} else {
				printf("%s ", sheesh);
			}
			sheesh = strtok(NULL, " \n");
		}		
		fclose(file);
		return 0;
	} else {
		printf("Not enough or too many paramaters fatass:: %d", argc);
		return -1;
	}
}
