#ifndef ELECTION_H
#define ELECTION_H
#define MAX_CANDIDATES 30
#define MAX_VOTERS 500
typedef struct {
    int id;
    char name[31];
    char group[21];
    int votes;
} Candidate;
typedef struct {
    int id;
    char name[31];
    int voted;
} Voter;
typedef struct {
    Candidate choices[MAX_CANDIDATES];
    Voter voters[MAX_VOTERS];
    int size;
    int registered;
} Election;
void addCandidate(Election *poll);
void candidates(const Election *poll);
void addVoter(Election *poll);
void cast(Election *poll);
void results(const Election *poll);
void turnout(const Election *poll);
#endif

