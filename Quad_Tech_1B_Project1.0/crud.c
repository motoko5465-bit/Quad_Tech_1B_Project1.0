#include "functions.h"

int isValidStudentID(char id[]) {

    if(strlen(id) != 10)
        return 0;

    for(int i = 0; i < 10; i++) {

        if(id[i] < '0' || id[i] > '9')
            return 0;
    }

    return 1;
}

int hasAlreadyVoted(char id[]) {

    for(int i = 0; i < totalVoters; i++) {

        if(strcmp(records[i].studentID, id) == 0)
            return 1;
    }

    return 0;
}

void showCandidates(char *candidates[], int size) {

    for(int i = 0; i < size; i++) {

        printf("%d. %s\n", i + 1, candidates[i]);
    }
}

void recomputeVotes(void) {

    memset(votes_pres, 0, sizeof(votes_pres));
    memset(votes_vp, 0, sizeof(votes_vp));
    memset(votes_sec, 0, sizeof(votes_sec));
    memset(votes_pio, 0, sizeof(votes_pio));
    memset(votes_audit, 0, sizeof(votes_audit));
    memset(votes_treas, 0, sizeof(votes_treas));

    for(int i = 0; i < totalVoters; i++) {

        votes_pres[records[i].president]++;
        votes_vp[records[i].vp]++;
        votes_sec[records[i].secretary]++;
        votes_pio[records[i].pio]++;
        votes_audit[records[i].auditor]++;
        votes_treas[records[i].treasurer]++;
    }
}

void createVote(void) {

    VoteRecord temp;

    int choice;

    printf("\nEnter Student ID: ");

    scanf("%10s", temp.studentID);

    if(!isValidStudentID(temp.studentID)) {

        printf("INVALID ID!\n");

        return;
    }

    if(hasAlreadyVoted(temp.studentID)) {

        printf("Already voted!\n");

        return;
    }

    while(1) {

        printf("\nPRESIDENT\n");

        showCandidates(president, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.president = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    while(1) {

        printf("\nVICE PRESIDENT\n");

        showCandidates(vp, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.vp = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    while(1) {

        printf("\nSECRETARY\n");

        showCandidates(sec, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.secretary = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    while(1) {

        printf("\nPIO\n");

        showCandidates(pio, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.pio = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    while(1) {

        printf("\nAUDITOR\n");

        showCandidates(auditor, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.auditor = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    while(1) {

        printf("\nTREASURER\n");

        showCandidates(treasurer, 3);

        printf("Choice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        if(choice >= 1 && choice <= 3) {

            temp.treasurer = choice - 1;

            break;
        }

        printf("Invalid choice!\n");
    }

    records[totalVoters] = temp;

    totalVoters++;

    recomputeVotes();

    saveDataToFiles();

    printf("\nVote Saved Successfully!\n");
}

void readVotes(void) {

    printf("\n========== RESULTS ==========\n");

    printf("\nPRESIDENT\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        president[i],
        votes_pres[i]);
    }

    printf("\nVICE PRESIDENT\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        vp[i],
        votes_vp[i]);
    }

    printf("\nSECRETARY\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        sec[i],
        votes_sec[i]);
    }

    printf("\nPIO\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        pio[i],
        votes_pio[i]);
    }

    printf("\nAUDITOR\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        auditor[i],
        votes_audit[i]);
    }

    printf("\nTREASURER\n");

    for(int i = 0; i < 3; i++) {

        printf("%d. %s = %d\n",
        i + 1,
        treasurer[i],
        votes_treas[i]);
    }
}

void updateVote(void) {

    char id[STUDENT_ID_LENGTH];

    printf("\nEnter Student ID to update: ");

    scanf("%10s", id);

    for(int i = 0; i < totalVoters; i++) {

        if(strcmp(records[i].studentID, id) == 0) {

            for(int j = i; j < totalVoters - 1; j++) {

                records[j] = records[j + 1];
            }

            totalVoters--;

            recomputeVotes();

            saveDataToFiles();

            printf("\nPrevious vote removed.\n");

            createVote();

            return;
        }
    }

    printf("Student ID not found!\n");
}

void deleteVote(void) {

    char id[STUDENT_ID_LENGTH];

    printf("\nEnter Student ID to delete: ");

    scanf("%10s", id);

    for(int i = 0; i < totalVoters; i++) {

        if(strcmp(records[i].studentID, id) == 0) {

            for(int j = i; j < totalVoters - 1; j++) {

                records[j] = records[j + 1];
            }

            totalVoters--;

            recomputeVotes();

            saveDataToFiles();

            printf("Vote Deleted Successfully!\n");

            return;
        }
    }

    printf("Student ID not found!\n");
}