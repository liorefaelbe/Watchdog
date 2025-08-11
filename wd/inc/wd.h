#ifndef ILRD_WD_H
#define ILRD_WD_H

typedef enum {WD_SUCCESS = 0, WD_FAILURE = 1} wd_status_t;

/*
- FUNCTION NAME: WDStart
- DESCRIPTION:	 Starts the watchdog protection mechanism.
- ARGUMENTS:	 1. argv: A pointer to the array of arguments for the main process.
						  The user should check that the pointr isn't NULL.
- RETURN VALUE:	 wd_status_t: status - 0 for WD_SUCCESS, 1 for WD_FAILURE.
- TIME COMPLEXITY:	 O(1).
- SPACE COMPLEXITY:	 O(1).		
*/
wd_status_t WDStart(char* argv[]);

/*
- FUNCTION NAME: WDStop
- DESCRIPTION:	 Stops the watchdog protection mechanism, and destroys all allocated resources.
- ARGUMENTS:	 None.
- RETURN VALUE:	 void: Returns nothing.		
- TIME COMPLEXITY:	 O(1).
- SPACE COMPLEXITY:	 O(1).		
*/
void WDStop(void);

#endif /* ILRD_WD_H */
