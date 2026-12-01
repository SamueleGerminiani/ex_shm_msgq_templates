#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "errExit.h"
#include "query.h"
#include "report.h"

int main(int argc, char *argv[]) {
    // Check command line input arguments using 'argc'
    if (argc != 2) {
        printf("Usage: %s <queries>\n", argv[0]);
        return 1;
    }

    // Convert argv[1] to an integer using 'atoi': the queries to execute
    int queries = 0;
    if (queries <= 0) {
        printf("The number of queries must be greater than 0!\n");
        return 1;
    }

    // The key of the queue: 'ftok' with "." and 'q' (use 'errExit')
    key_t key = -1;


    // Create the queue using 'msgget' with the key and the flags
    // IPC_CREAT | S_IRUSR | S_IWUSR (use 'errExit' if it fails)
    int msqid = -1;


    printf("postmaster %d: queue %d ready, waiting for %d queries\n", getpid(), msqid, queries);
    fflush(stdout);

    // Wait until the whole batch is on the queue: read the number of
    // messages waiting with 'msgctl' and IPC_STAT (field msg_qnum of a
    // struct msqid_ds; use 'errExit' if it fails). While it is below
    // queries, print "waiting: <n> of <queries> queries queued", call
    // report_waiting (given) and 'sleep' 1 second, then read it again
    struct msqid_ds ds;
    do {








    } while (0 /*change this*/);

    printf("all %d queries queued, executing by priority\n", queries);
    fflush(stdout);

    for (int served = 0; served < queries; served++) {
        // Receive the most urgent query using 'msgrcv': size QUERY_SIZE,
        // type -3 (the lowest type not above 3), flags 0 (use 'errExit')
        struct query q;


        // Execute the query (given)
        printQuery(&q);
        report_served(q.mtype, q.sql);
    }

    // Release report (given): reveals code #4 when a batch of at least six
    // queries was executed by priority, not in the order of arrival
    report_check(msqid, queries);

    // Remove the queue using 'msgctl' and IPC_RMID (use 'errExit' if it fails)

    printf("postmaster: queue removed\n");

    return 0;
}
