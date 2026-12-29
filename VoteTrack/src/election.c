#include "election.h"
#include "utils.h"
#include <stdio.h>

static int candidateIndex(const Election *poll, int id) {
    for (int i = 0; i < poll->size; i++)
        if (poll->choices[i].id == id)
            return i;
    return -1;
}
static int voterIndex(const Election *poll, int id) {
    for (int i = 0; i < poll->registered; i++)
        if (poll->voters[i].id == id)
            return i;
    return -1;
}
void addCandidate(Election *poll) {
    if (poll->size == MAX_CANDIDATES) {
        puts("Candidate limit reached.");
        return;
    }
    Candidate c = {0};
    c.id = number("Candidate ID: ", 1, 999999);
    if (!c.id)
        return;
    if (candidateIndex(poll, c.id) >= 0) {
        puts("Duplicate candidate ID.");
        return;
    }
    if (!readText("Candidate name: ", c.name, sizeof c.name) ||
        !readText("Group: ", c.group, sizeof c.group))
        return;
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
        printf("%-7d %-31s %s\n", c->id, c->name, c->group);
    }
}
void addVoter(Election *poll) {
    if (poll->registered == MAX_VOTERS) {
        puts("Voter limit reached.");
        return;
    }
    Voter v = {0};
    v.id = number("Fictional voter ID: ", 1, 999999);
    if (!v.id)
        return;
    if (voterIndex(poll, v.id) >= 0) {
        puts("Duplicate voter ID.");
        return;
    }
    if (!readText("Voter name: ", v.name, sizeof v.name))
        return;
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
    int c = candidateIndex(poll, number("Candidate ID: ", 1, 999999));
    if (c < 0) {
        puts("Unknown candidate.");
        return;
    }
    printf("Selection: %s\n", poll->choices[c].name);
    if (!confirm("Submit vote [y/N]: ")) {
        puts("Vote cancelled.");
        return;
    }
    // Keep only a participation flag and aggregate counts in separate arrays.
    poll->choices[c].votes++;
    poll->voters[v].voted = 1;
    puts("Vote recorded.");
}
// Shares use votes cast as the denominator, rounded to one decimal place.
static void printShare(int votes, int total) {
    char text[16] = "-";
    if (total) {
        int tenths = (votes * 1000 + total / 2) / total;
        snprintf(text, sizeof text, "%d.%d%%", tenths / 10, tenths % 10);
    }
    printf("%-7s ", text);
}
void results(const Election *poll) {
    int highest = 0, leaders = 0, total = 0;
    for (int i = 0; i < poll->size; i++)
        total += poll->choices[i].votes;
    puts("ID      Votes   Share   Candidate");
    for (int i = 0; i < poll->size; i++) {
        const Candidate *c = &poll->choices[i];
        printf("%-7d %-7d ", c->id, c->votes);
        printShare(c->votes, total);
        puts(c->name);
        if (c->votes > highest) {
            highest = c->votes;
            leaders = 1;
        } else if (c->votes == highest)
            leaders++;
    }
    if (!highest) {
        puts("No votes cast.");
        return;
    }
    puts(leaders == 1 ? "Winner:" : "Tie:");
    for (int i = 0; i < poll->size; i++) {
        const Candidate *c = &poll->choices[i];
        if (c->votes == highest)
            printf("%s (ID %d)\n", c->name, c->id);
    }
}
