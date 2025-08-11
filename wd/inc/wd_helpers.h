#ifndef ILRD_WD_HELPERS_H
#define ILRD_WD_HELPERS_H

#define _POSIX_C_SOURCE 200112L

#include <assert.h>	/* assert */
#include <sys/types.h> /* pid_t */
#include <semaphore.h> /* sem_t */
#include <signal.h> /* sigaddset */
#include <stdlib.h> /* exit */
#include <stdio.h> /* printf */
#include <unistd.h>	/* getppid */
#include <fcntl.h> /* For O_* constants */
#include <sys/stat.h> /* For mode constants */
#include <pthread.h> /* pthread_t */
#include <sys/wait.h> /* wait */

#include "sched.h" /* sched_t */ 

#define PERMISSIONS (0666)
#define MISS_LIMIT (3)
#define WDT_SEM (0)
#define WDP_SEM (1)

typedef struct wd_meta_data
{
    sched_t* sched;
	sem_t* sem_arr[2];
    pid_t pid;
    int counter;
    char** argv; 
	char* path; 
	char* env;
	char pid_str[65];
}wd_meta_data_t;

extern wd_meta_data_t md;

/*
- FUNCTION NAME: SetUpResources
- DESCRIPTION:	 Create scheduler + add tasks.		
*/
int SetUpResources(char* argv[], char* path, char* env, size_t sem_index);

/*
- FUNCTION NAME: Sig1Handler
- DESCRIPTION:	 Create scheduler + add taskss.		
*/
void Sig1Handler(int sig, siginfo_t* info, void* context);

/*
- FUNCTION NAME: Sig2Handler
- DESCRIPTION:	 Create scheduler + add taskss.		
*/
void Sig2Handler(int sig);

/*
- FUNCTION NAME: SendSig
- DESCRIPTION:	 Sends signal to process by pid.		
*/
int SendSig(void* param);

/*
- FUNCTION NAME: CheckSigCounter
- DESCRIPTION:	 Check if process counter reached MISS_LIMIT.		
*/
int CheckSigCounter(void* param);

#endif /* ILRD_WD_HELPERS_H */
