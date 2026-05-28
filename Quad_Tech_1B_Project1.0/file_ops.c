#include "functions.h"

void saveDataToFiles(void) {

    FILE *fp;

    fp = fopen("votes.txt", "w");

    if(fp == NULL) {

        printf("File error!\n");

        return;
    }

    for(int i = 0; i < totalVoters; i++) {

        fprintf(fp,
        "%s %d %d %d %d %d %d\n",

        records[i].studentID,
        records[i].president,
        records[i].vp,
        records[i].secretary,
        records[i].pio,
        records[i].auditor,
        records[i].treasurer);
    }

    fclose(fp);
}

void loadDataFromFiles(void) {

    FILE *fp;

    fp = fopen("votes.txt", "r");

    if(fp == NULL)
        return;

    totalVoters = 0;

    while(fscanf(fp,
    "%10s %d %d %d %d %d %d",

    records[totalVoters].studentID,
    &records[totalVoters].president,
    &records[totalVoters].vp,
    &records[totalVoters].secretary,
    &records[totalVoters].pio,
    &records[totalVoters].auditor,
    &records[totalVoters].treasurer) == 7) {

        totalVoters++;
    }

    fclose(fp);

    recomputeVotes();
}

void initializeData(void) {

    memset(records, 0, sizeof(records));

    totalVoters = 0;

    loadDataFromFiles();
}