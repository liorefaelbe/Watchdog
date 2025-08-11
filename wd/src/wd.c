/*
	Author: Lior Refael Berkovits
	Reviewed by: Alex
	Date: 15/02/2025
*/

#include "wd_helpers.h" /* sched_t */
#include "wd.h" /* wd_status_t */

pthread_t wdt_id = 0;
wd_meta_data_t md = {0};

/*ServiceFunctions*/
static void* WDT(void* param);

/****************************************************************************************************************************/

/*WDStart*/
wd_status_t WDStart(char* argv[])
{
	assert(argv);
	
	if(1 == SetUpResources(argv, "./wd", "WDT_PID", WDT_SEM))
	{
		SchedDestroy(md.sched);
		return (WD_FAILURE);
	}
	
	if(NULL != getenv("WDP_PID"))
	{
		md.pid = atoi(getenv("WDP_PID"));
		md.counter = 0;
		sem_post(md.sem_arr[WDP_SEM]);
		sem_wait(md.sem_arr[WDT_SEM]);
	}
	else
	{
		md.pid = fork();
		if(0 == md.pid)
		{
			setenv(md.env, md.pid_str, 1);
			execvp(md.path, md.argv);
	    	return (WD_FAILURE);
		}
		
		sem_wait(md.sem_arr[WDT_SEM]);
		sem_post(md.sem_arr[WDP_SEM]);
	}
	
	if(0 != pthread_create(&wdt_id, NULL, &WDT, NULL))
	{
		SchedDestroy(md.sched);
		return (WD_FAILURE);
	}
	
	return (WD_SUCCESS);
}

/*WDStop*/
void WDStop(void)
{
	SchedStop(md.sched);
	
	kill(md.pid, SIGUSR2);
	
	pthread_join(wdt_id, NULL);
	
	SchedDestroy(md.sched);
	
	sem_close(md.sem_arr[0]);
	sem_unlink("/wdt_sem");
	
	sem_close(md.sem_arr[1]);
	sem_unlink("/wdp_sem");
}

/****************************************************************************************************************************/

/*ServiceFunctions*/
/*WDT*/
static void* WDT(void* param)
{
	(void)param;
	
	#ifndef NDEBUG
        printf("WDT, I'm dead!!!\n");
    #endif /* NDEBUG */
	
	SchedRun(md.sched); 

	#ifndef NDEBUG
        printf("WDT, I'm dead!!!\n");
    #endif /* NDEBUG */
    
	return (NULL);
}
