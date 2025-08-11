#include <stdio.h> /* printf */
#include <stddef.h> /* size_t */
#include <time.h> /*time_t*/
#include <unistd.h>	/* sleep */

#include "wd.h" /* wd_status_t */

/****************************************************************************************************************************/

int main(int argc, char* argv[])
{   
	int i = 10;
	int j = 0;
	
	(void)argc;

	printf("-------------------------------------------------------------------------------\n\n");
	
	printf("WDStart: %s\n\n",(WDStart(argv) == WD_SUCCESS) ? "SUCCESS" : "FAILURE");
	
	printf("-------------------------------------------------------------------------------\n\n");
	
	while(i)
	{
		printf("%d: 🐕‍🦺️\n", j);
		++j;
		--i;
		
		sleep(1);
	}
	
	WDStop();
	printf("WDStop: SUCCESS\n");
	
	printf("\n-------------------------------------------------------------------------------\n\n");
	
	return (0);
}
