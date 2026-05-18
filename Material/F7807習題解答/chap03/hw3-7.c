#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	double dx, dy, dz, t;
	dx = dy = dz = 0.0;
	printf("块疊翴计dx:"); scanf("%lf",&dx);
	printf("块疊翴计dy:"); scanf("%lf",&dy);
	printf("块疊翴计dz:"); scanf("%lf",&dz);
	printf("dx = %f dy = %f dz = %f\n",dx,dy,dz);
	// ユ传 dx 籔 dy
	t = dx; dx = dy; dy = t;
	printf("ユ传 dx 籔 dy\n");
	printf("dx = %f dy = %f dz = %f\n",dx,dy,dz);

	// ユ传 dz 籔 dx
	t = dz; dz = dx; dx = t;
	printf("ユ传 dz 籔 dx\n");
	printf("dx = %f dy = %f dz = %f\n",dx,dy,dz);

	// ユ传 dz 籔 dy
	t = dz; dz = dy; dy = t;
	printf("ユ传 dz 籔 dy\n");
	printf("dx = %f dy = %f dz = %f\n",dx,dy,dz);
	system("pause");
	return(0);
}
