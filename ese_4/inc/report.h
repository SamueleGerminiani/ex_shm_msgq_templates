#ifndef _REPORT_HH
#define _REPORT_HH

/* Release report code: you do not need to read or modify this file :)
 *
 * report_served is called for every query executed, with its priority and
 * its text; report_waiting every time the batch was found incomplete.
 * report_check reveals code #4 when a batch of at least six queries was
 * executed by priority, not by arrival. Call it before removing the queue.
 * The code is bound to the current user and machine.
 */
void report_served(long type, const char *sql);
void report_waiting(void);
void report_check(int msqid, int expected);

#endif
