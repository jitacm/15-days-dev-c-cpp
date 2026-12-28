
#include "election.h"
#include "utils.h"
#include <stdio.h>

/* Find a candidate using their unique ID. */
static int candidateIndex(const Election *poll, int id) {
    for (int i = 0; i < poll->size; i++) {
        if (poll->choices[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Find a voter using their unique ID. */
static int voterIndex(const Election *poll, int id) {
    for (int i = 0; i < poll->registered; i++) {
        if (poll->voters[i].id == id) {
            return i;
        }
    }
    return -1;
}

/*
 * Build a separate ranking order using candidate indices.
 * Insertion sort is stable, so equal vote counts retain
 * their original registration order.
 */
static void buildRanking(const Election *poll, int order[]) {
    for (int i = 0; i < poll->size; i++) {
        order[i] = i;
    }

    for (int i = 1; i < poll->size; i++) {
        int key = order[i];
        int j = i - 1;

        while (j >= 0 &&
               poll->choices[order[j]].votes <
               poll->choices[key].votes) {
            order[j + 1] = order[j];
            j--;
        }

        order[j + 1] = key;
    }
}

void addCandidate(Election *poll) {
    if (poll->size == MAX_CANDIDATES) {
        puts("Candidate limit reached.");
        return;
    }

    Candidate c = {0};

    c.id = number("Candidate ID: ", 1, 999999);
    if (!c.id) {
        return;
    }

    if (candidateIndex(poll, c.id) >= 0) {
        puts("Duplicate candidate ID.");
        return;
    }

    if (!readText("Candidate name: ", c.name, sizeof c.name) ||
        !readText("Group: ", c.group, sizeof c.group)) {
        return;
    }

    poll->choices[poll->size++] = c;
    puts("Candidate registered.");
}

void candidates(const Election *poll) {
    if (!poll->size) {
        puts("No candidates.");
        return;
    }

    puts("ID      Candidate                       Group");

    for (int i = 0; i < poll->size; i++) {
        const Candidate *c = &poll->choices[i];

        printf("%-7d %-31s %s\n",
               c->id, c->name, c->group);
    }
}

void addVoter(Election *poll) {
    if (poll->registered == MAX_VOTERS) {
        puts("Voter limit reached.");
        return;
    }

    Voter v = {0};

    v.id = number("Fictional voter ID: ", 1, 999999);
    if (!v.id) {
        return;
    }

    if (voterIndex(poll, v.id) >= 0) {
        puts("Duplicate voter ID.");
        return;
    }

    if (!readText("Voter name: ", v.name, sizeof v.name)) {
        return;
    }

    poll->voters[poll->registered++] = v;
    puts("Voter registered.");
}

void cast(Election *poll) {
    if (!poll->size) {
        puts("Register candidates first.");
        return;
    }

    int v = voterIndex(poll, number("Voter ID: ", 1, 999999));

    if (v < 0) {
        puts("Unknown voter.");
        return;
    }

    if (poll->voters[v].voted) {
        puts("Already voted.");
        return;
    }

    candidates(poll);

    int c = candidateIndex(
        poll, number("Candidate ID: ", 1, 999999)
    );

    if (c < 0) {
        puts("Unknown candidate.");
        return;
    }

    printf("Selection: %s\n", poll->choices[c].name);

    if (!confirm("Submit vote [y/N]: ")) {
        puts("Vote cancelled.");
        return;
    }

    /* Store only participation status and aggregate counts. */
    poll->choices[c].votes++;
    poll->voters[v].voted = 1;

    puts("Vote recorded.");
}

void results(const Election *poll) {
    int order[MAX_CANDIDATES];
    int highest = 0;
    int leaders = 0;
    int previousVotes = -1;
    int rank = 0;

    if (!poll->size) {
        puts("No candidates.");
        puts("No votes cast.");
        return;
    }

    buildRanking(poll, order);

    puts("\nElection Results");
    puts("-----------------------------------------------");
    puts("Rank    ID      Votes   Candidate");
    puts("-----------------------------------------------");

    for (int i = 0; i < poll->size; i++) {
        const Candidate *c = &poll->choices[order[i]];

        /* Competition ranking: 1, 1, 3 for a tied first place. */
        if (i == 0 || c->votes != previousVotes) {
            rank = i + 1;
        }

        printf("%-7d %-7d %-7d %s\n",
               rank, c->id, c->votes, c->name);

        previousVotes = c->votes;

        if (c->votes > highest) {
            highest = c->votes;
            leaders = 1;
        } else if (c->votes == highest) {
            leaders++;
        }
    }

    puts("-----------------------------------------------");

    if (!highest) {
        puts("No votes cast.");
        return;
    }

    puts(leaders == 1 ? "Winner:" : "Tie:");

    for (int i = 0; i < poll->size; i++) {
        const Candidate *c = &poll->choices[order[i]];

        if (c->votes == highest) {
            printf("%s (ID %d)\n", c->name, c->id);
        }
    }
}
