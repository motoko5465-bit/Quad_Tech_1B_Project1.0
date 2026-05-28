#include "functions.h"

char *president[] = {
    "Alice",
    "Bob",
    "Charlie"
};

char *vp[] = {
    "David",
    "Emma",
    "Frank"
};

char *sec[] = {
    "Gina",
    "Henry",
    "Ivy"
};

char *pio[] = {
    "Jake",
    "Kyla",
    "Liam"
};

char *auditor[] = {
    "Mona",
    "Niko",
    "Owen"
};

char *treasurer[] = {
    "Pia",
    "Quinn",
    "Rica"
};

int votes_pres[3] = {0};
int votes_vp[3] = {0};
int votes_sec[3] = {0};
int votes_pio[3] = {0};
int votes_audit[3] = {0};
int votes_treas[3] = {0};

VoteRecord records[MAX_VOTERS];

int totalVoters = 0;

int main() {

    int choice;

    initializeData();

    while(1) {

        printf("\n========== CLASSROOM VOTING SYSTEM ==========\n");

        printf("\n1. CREATE Vote");
        printf("\n2. READ Results");
        printf("\n3. UPDATE Vote");
        printf("\n4. DELETE Vote");
        printf("\n5. Exit");

        printf("\n\nChoice: ");

        if(scanf("%d", &choice) != 1) {

            while(getchar() != '\n');

            printf("Invalid choice!\n");

            continue;
        }

        switch(choice) {

            case 1:

                createVote();

                break;

            case 2: {

                char password[20];

                printf("\nEnter Password: ");

                scanf("%19s", password);

                if(strcmp(password, "admin123") == 0) {

                    readVotes();
                }
                else {

                    printf("Access Denied!\n");
                }

                break;
            }

            case 3:

                updateVote();

                break;

            case 4:

                deleteVote();

                break;

            case 5:

                saveDataToFiles();

                printf("Program exited.\n");

                return 0;

            default:

                printf("Invalid choice!\n");
        }
    }

    return 0;
}