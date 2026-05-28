#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_VOTERS 100
#define STUDENT_ID_LENGTH 11

typedef struct {

    char studentID[STUDENT_ID_LENGTH];

    int president;
    int vp;
    int secretary;
    int pio;
    int auditor;
    int treasurer;

} VoteRecord;

extern char *president[];
extern char *vp[];
extern char *sec[];
extern char *pio[];
extern char *auditor[];
extern char *treasurer[];

extern int votes_pres[3];
extern int votes_vp[3];
extern int votes_sec[3];
extern int votes_pio[3];
extern int votes_audit[3];
extern int votes_treas[3];

extern VoteRecord records[MAX_VOTERS];

extern int totalVoters;

int isValidStudentID(char id[]);

int hasAlreadyVoted(char id[]);

void showCandidates(char *candidates[], int size);

void createVote(void);

void readVotes(void);

void updateVote(void);

void deleteVote(void);

void recomputeVotes(void);

void saveDataToFiles(void);

void loadDataFromFiles(void);

void initializeData(void);

#endif