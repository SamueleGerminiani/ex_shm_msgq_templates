#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "errExit.h"
#include "query.h"

// The text of a query of each priority (given)
static const char *SQL[] = {
    "SELECT * FROM accounts WHERE id = 7",      // 1: interactive
    "COPY accounts TO '/backup/accounts.csv'",  // 2: batch
    "VACUUM accounts",                          // 3: maintenance
};

int main(int argc, char *argv[]) {
    // Check command line input arguments using 'argc'
    if (argc != 2) {
        printf("Usage: %s <queries>\n", argv[0]);
        return 1;
    }

    // Convert argv[1] to an integer using 'atoi': the queries to send
    int queries = 0;
    if (queries <= 0 || queries > 64) {
        printf("The number of queries must be between 1 and 64!\n");
        return 1;
    }

    // The key of the queue: 'ftok' with "." and 'q', exactly as the
    // postmaster (use 'errExit' if it fails)
    key_t key = -1;


    // Open the existing queue using 'msgget' with the key and the flags
    // S_IRUSR | S_IWUSR (no IPC_CREAT): it fails with "No such file or
    // directory" if the postmaster is not running (use 'errExit')
    int msqid = -1;


    // Seed the random number generator with the PID using 'srand'


    for (int k = 1; k <= queries; k++) {
        // Draw the priority at random using 'rand': 1, 2 or 3
        long priority = 1;

        // Fill the message: the priority as type, the PID of this process,
        // the text "#<k> <SQL[priority - 1]>" written with 'snprintf' into
        // sql (at most sizeof(q.sql) characters): k is the arrival order
        struct query q;




        // Send it using 'msgsnd' with the size QUERY_SIZE and flags 0
        // (use 'errExit' if it fails)


        printf("client %d: sent #%d [priority %ld]\n", getpid(), k, priority);
    }

    printf("client %d: %d queries sent to the postmaster\n", getpid(), queries);
    return 0;
}
