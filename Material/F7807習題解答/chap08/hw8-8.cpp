#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc, char *argv[]){
	if( argc != 2 ) {
		printf("請使用: 執行檔 /[f][c][d]\n");
	}
	else {
		if( strlen(argv[1]) == 2 && argv[1][0] == '/') {
			switch(argv[1][1]) {
				case 'f':
				case 'F':
					printf("選擇的是 Format\n");
					break;
				case 'c':
				case 'C':
					printf("選擇的是 Copy\n");
					break;
				case 'd':
				case 'D':
					printf("選擇的是 Delete\n");
					break;
				default:
					printf("請使用: 執行檔 /[f][c][d]\n");
			}
		}
		else {
			printf("請使用: 執行檔 /[f][c][d]\n");
		}
	}
    system("pause"); return(0);
}