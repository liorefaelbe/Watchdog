/*
	Author: Lior Refael Berkovits
	Reviewed by: Alex
	Date: 15/02/2025
*/

#include "wd_helpers.h" /* sched_t */

wd_meta_data_t md = {0};

/****************************************************************************************************************************/

/*WDP*/
int main(int argc, char* argv[])
{ 
	(void)argc;
	assert(argv);
	#ifndef NDEBUG
        printf("WDP, I'm alive!!!\n");
    #endif /* NDEBUG */ 
	
	if(1 == SetUpResources(argv, argv[0], "WDP_PID", WDP_SEM))
	{
		SchedDestroy(md.sched);
		return (1);
	}
	
	md.pid = atoi(getenv("WDT_PID"));
	
	sem_post(md.sem_arr[WDT_SEM]);
	sem_wait(md.sem_arr[WDP_SEM]);
	
	SchedRun(md.sched); 
	
	SchedDestroy(md.sched);
	
	sem_close(md.sem_arr[WDT_SEM]);
	sem_close(md.sem_arr[WDP_SEM]);
	
	#ifndef NDEBUG
        printf("WDP, I'm dead!!!\n");
    #endif /* NDEBUG */

	return (0);
}

/****************************************************************************************************************************/

