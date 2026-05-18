#include <stdio.h>
#include <stdlib.h>
 
typedef char STRING[10];
enum bloodtype{A, B, O, AB};
char pcBlood[][4]={"A","B","O","AB"};

struct Person{
	STRING name;
	STRING hometown;
	int    iYear;
	char  *btype;
} info = { "Frank", "台北市" ,1995, pcBlood[O] };

int main(void){
	printf("姓名: %s\n",info.name);
	printf("出生地: %s\n",info.hometown);
	printf("出生年: %d\n",info.iYear);
	printf("血型: %s\n\n",info.btype);
	system("pause");
	return(0);
}