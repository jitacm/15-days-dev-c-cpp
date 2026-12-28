#include "election.h"
#include "utils.h"
#include <stdio.h>

int main(void) {
    Election poll = {0};
    puts("VoteTrack | Classroom simulation only. Use fictional IDs and names.");
    while (!feof(stdin) && !ferror(stdin)) {
        puts("\nVoteTrack  ---------------------------\n1. Register "
             "Candidate\n2. View Candidates\n3. Register Voter\n4. Cast "
             "Vote\n5. View Results\n6. Exit");
        int choice = number("Choice: ", 1, 6);
        if (!choice || choice == 6)
            break;
        switch (choice) {
        case 1:
            addCandidate(&poll);
            break;
        case 2:
            candidates(&poll);
            break;
        case 3:
            addVoter(&poll);
            break;
        case 4:
            cast(&poll);
            break;
        case 5:
            results(&poll);
            break;
        }
    }
    puts("Session closed.");
    return 0;
}
