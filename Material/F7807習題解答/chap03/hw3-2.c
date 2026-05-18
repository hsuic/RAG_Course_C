#include <stdio.h>
#include <stdlib.h>
#define M_NAME "Pride and Prejudice"
int main(void)
{
	printf("%19s\n", M_NAME);
	printf("%-19.5s\n", M_NAME);
	printf("%19.5s\n", M_NAME);
	system("pause");
	return(0);
}
