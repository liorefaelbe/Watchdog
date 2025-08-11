/*
	Author: Lior Refael Berkovits
	Reviewed by: Alex
	Date: 15/02/2025
*/

#include "wd_helpers.h" /* sched_t */

/****************************************************************************************************************************/

int SetUpResources(char* argv[], char* path, char* env, size_t sem_index)
{
	struct sigaction sa1;
    struct sigaction sa2;
    ilrd_uid_t uid = {0};
    
	md.sem_arr[WDT_SEM] = sem_open("/wdt_sem", O_CREAT, PERMISSIONS, 0);
	md.sem_arr[WDP_SEM] = sem_open("/wdp_sem", O_CREAT, PERMISSIONS, 0);

    if(-1 == sigemptyset(&sa1.sa_mask))
    {
		return (1);
	}
    sa1.sa_flags = SA_SIGINFO;
    sa1.sa_sigaction = &Sig1Handler;
	
    sigaction(SIGUSR1, &sa1, NULL);

    if(-1 == sigemptyset(&sa2.sa_mask))
    {
		return (1);
	}
    sa2.sa_flags = 0;
    sa2.sa_handler = &Sig2Handler;

    sigaction(SIGUSR2, &sa2, NULL);
    
	md.sched = SchedCreate();
	if(NULL == md.sched)
	{
		return (1);
	}
	
	uid = SchedAddTask(md.sched, &SendSig, NULL, time(NULL) + 1, 2);
	if(UIDIsSame(&g_bad_uid ,&uid))
	{
		return (1);
	}

	uid = SchedAddTask(md.sched, &CheckSigCounter, (void*)sem_index, time(NULL) + 2, 2);
	if(UIDIsSame(&g_bad_uid ,&uid))
	{
		return (1);
	}
	
	md.argv = argv; 
	md.path = path; 
	md.env = env;
	
	return (0);
}

/*Sig1Handler*/
void Sig1Handler(int sig, siginfo_t* info, void* context)
{
    (void)sig;
    (void)context;
    
    md.counter = 0;
    
    md.pid = info->si_pid; 
}

/*Sig2Handler*/
void Sig2Handler(int sig)
{
	(void)sig;
	SchedStop(md.sched);
}

/*SendSig*/
int SendSig(void* param)
{
	(void)param;
	
	kill(md.pid, SIGUSR1);
	++md.counter;

	return (0);
}

/*CheckSigCounter*/
int CheckSigCounter(void* param)
{
	size_t sem_index = (size_t)param;
	
	sprintf(md.pid_str, "%d", getpid());   
	
	if(md.counter < MISS_LIMIT)
	{
		return (0);
	}
	
	waitpid(md.pid, NULL, 0);
	md.pid = fork();
	
	if(md.pid == 0)
	{
		setenv(md.env, md.pid_str, 1);
		execvp(md.path, md.argv);
	    return (0);
	}
    
    md.counter = 0;

    sem_wait(md.sem_arr[sem_index]);
    sem_post(md.sem_arr[!sem_index]);
	return (0);
}
