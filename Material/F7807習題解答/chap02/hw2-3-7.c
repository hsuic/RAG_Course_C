#include <stdio.h>
#include <stdlib.h>
#define a 1
#define b 2
#define c 3
#define d 4
int main(void)
{
	float fx,fy;
	printf("½Ð¿é¤J x ªº­È: ");
	scanf("%f",&fx);
	fy = d + fx *( c + fx *(b + a*fx));
	printf("a = %d, b = %d, c = %d, d = %d\n",a,b,c,d);
	printf("y = d + x(c + x(b + ax)) = %f\n",fy);
	system("pause");
	return(0);
}