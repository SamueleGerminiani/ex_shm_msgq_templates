/* Release report code: you do not need to read or modify this file :)
 *
 * The confirmation code is encrypted: it can only be decrypted with a key
 * computed from the correct result of the exercise.
 * The revealed code is bound to the current user and machine.
 */
#include "report.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/shm.h>
#include <unistd.h>

#define FNV_START 2166136261u

static unsigned int mix(unsigned int h, unsigned int v) {
    for (int i = 0; i < 4; i++) {
        h ^= (v >> (8 * i)) & 0xff;
        h *= 16777619u;
    }
    return h;
}

static unsigned int next_byte(unsigned int *s) {
    *s ^= *s << 13;
    *s ^= *s >> 17;
    *s ^= *s << 5;
    return *s & 0xff;
}

/* Decrypts 'len' bytes of 'enc' into 'out' and returns its checksum */
static unsigned int decrypt(unsigned int key, const unsigned char *enc, int len, char *out) {
    unsigned int s = key ? key : 1;
    unsigned int h = FNV_START;
    for (int i = 0; i < len; i++) {
        out[i] = enc[i] ^ next_byte(&s);
        h = mix(h, (unsigned char)out[i]);
    }
    out[len] = '\0';
    return h;
}

/* Appends to 'word' a code bound to the current user and machine */
static void bind_to_user(char *out, size_t size, const char *word) {
    const char *user = getenv("USER");
    char host[256] = "";
    char id[600];

    if (user == NULL || user[0] == '\0')
        user = "unknown";
    if (gethostname(host, sizeof(host)) != 0 || host[0] == '\0')
        strcpy(host, "unknown");
    host[sizeof(host) - 1] = '\0';

    snprintf(id, sizeof(id), "%s:%s@%s", word, user, host);
    unsigned int h = FNV_START;
    for (const char *c = id; *c != '\0'; c++) {
        h ^= (unsigned char)*c;
        h *= 16777619u;
    }
    snprintf(out, size, "%s-%04X", word, h & 0xffff);
}

static void reveal(int number, unsigned int key, const unsigned char *enc, int len, unsigned int check) {
    char word[32];
    char bound[48];
    if (decrypt(key, enc, len, word) != check)
        return;
    bind_to_user(bound, sizeof(bound), word);
    printf("\n*** Release report, code #%d of 5: \"%s\" ***\n", number, bound);
}

/* Code #4: a batch of at least six queries, all queued before the first
 * receive, executed by priority (the types never decrease) although they
 * did not arrive in that order (the sequence numbers in the text do) */
static long types[64];
static int seqs[64];
static int served = 0, waits = 0;

void report_served(long type, const char *sql) {
    if (served < 64) {
        types[served] = type;
        seqs[served] = (sql != NULL && sql[0] == '#') ? atoi(sql + 1) : 0;
    }
    served++;
}

void report_waiting(void) {
    waits++;
}

void report_check(int msqid, int expected) {
    static const unsigned char enc[] = {0x89, 0x20, 0x74, 0xee, 0xdd, 0xc8, 0x14};
    struct msqid_ds ds;
    int ok = expected >= 6 && expected <= 64 && served == expected && waits >= 1;
    int reordered = 0;
    for (int i = 1; ok && i < served; i++) {
        if (types[i] < types[i - 1])
            ok = 0;             /* not by priority */
        if (seqs[i] < seqs[i - 1])
            reordered = 1;      /* the arrival order was not kept */
    }
    if (ok && !reordered) {
        printf("report: the queries happened to arrive already sorted by priority, run the client again\n");
        ok = 0;
    }
    if (ok && (msgctl(msqid, IPC_STAT, &ds) == -1 || ds.msg_qnum != 0 || ds.msg_lrpid != getpid()))
        ok = 0;
    unsigned int key = mix(mix(FNV_START, 0x64), ok);
    reveal(4, key, enc, sizeof(enc), 0xb8e73d38u);
}
