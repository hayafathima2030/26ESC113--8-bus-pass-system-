#include <stdio.h>
#include <string.h>

#define MAX 50

int main(void)
{
    char name[MAX][30];
    char route[MAX][30];

    int validTill[MAX];
    int fare[MAX];

    int count = 0;
    int choice, i, routeChoice;
    int sno, currentMonth, ok, ch;

    /* Fixed route list */
    char routes[4][30] =
    {
        "Koovappally-Erumely",
        "Koovappally-Kanjirappally",
        "Koovappally-Erattupetta",
        "Koovappally-Pala"
    };

    /* Sample fares */
    int fares[4] = {20, 15, 25, 40};

    do
    {
        printf("\n===== STUDENT BUS PASS SYSTEM =====\n");
        printf("1. Issue Pass\n");
        printf("2. View All Passes\n");
        printf("3. Search Pass by S.No.\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");

        ok = scanf("%d", &choice);

        while ((ch = getchar()) != '\n' && ch != EOF)
            ;

        if (ok != 1)
        {
            printf("Invalid input. Enter a number.\n");
            choice = 0;
            continue;
        }

        switch (choice)
        {
            /* FUNCTIONALITY 1: ISSUE PASS */

            case 1:

                if (count >= MAX)
                {
                    printf("Bus pass limit reached.\n");
                    break;
                }

                printf("Enter student name: ");

                fgets(name[count], sizeof(name[count]), stdin);

                name[count][strcspn(name[count], "\n")] = '\0';

                if (strlen(name[count]) == 0)
                {
                    printf("Student name cannot be empty.\n");
                    break;
                }

                printf("\nAvailable Routes:\n");

                for (i = 0; i < 4; i++)
                {
                    printf("%d. %-30s Fare: Rs.%d\n",
                           i + 1, routes[i], fares[i]);
                }

                printf("Select route (1-4): ");

                ok = scanf("%d", &routeChoice);

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (ok != 1 || routeChoice < 1 ||
                    routeChoice > 4)
                {
                    printf("Invalid route selection.\n");
                    break;
                }

                strcpy(route[count], routes[routeChoice - 1]);

                fare[count] = fares[routeChoice - 1];

                printf("Enter Valid Till Month (1-12): ");

                ok = scanf("%d", &validTill[count]);

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (ok != 1 || validTill[count] < 1 ||
                    validTill[count] > 12)
                {
                    printf("Invalid month. Pass not issued.\n");
                    break;
                }

                count++;

                printf("\nPass issued successfully!\n");
                printf("S.No. = %d\n", count);

                break;


            /* FUNCTIONALITY 2: VIEW ALL PASSES */

            case 2:

                if (count == 0)
                {
                    printf("No passes issued yet.\n");
                    break;
                }

                printf("Enter Current Month (1-12): ");

                ok = scanf("%d", &currentMonth);

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (ok != 1 || currentMonth < 1 ||
                    currentMonth > 12)
                {
                    printf("Invalid current month.\n");
                    break;
                }

                printf("\n%-6s %-18s %-27s %-8s %-12s %-10s\n",
                       "S.No.", "Student Name", "Route",
                       "Fare", "Valid Till", "Status");

                printf("--------------------------------------------------------------------------\n");

                for (i = 0; i < count; i++)
                {
                    printf("%-6d %-18s %-27s Rs.%-4d %-12d %-10s\n",
                           i + 1,
                           name[i],
                           route[i],
                           fare[i],
                           validTill[i],
                           currentMonth <= validTill[i]
                               ? "Valid" : "Expired");
                }

                break;


            /* FUNCTIONALITY 3: SEARCH PASS */

            case 3:

                printf("Enter S.No. to search: ");

                ok = scanf("%d", &sno);

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (ok != 1)
                {
                    printf("Invalid input. Enter a number.\n");
                    break;
                }

                if (sno < 1 || sno > count)
                {
                    printf("S.No. %d does not exist.\n", sno);
                    break;
                }

                printf("Enter Current Month (1-12): ");

                ok = scanf("%d", &currentMonth);

                while ((ch = getchar()) != '\n' && ch != EOF)
                    ;

                if (ok != 1 || currentMonth < 1 ||
                    currentMonth > 12)
                {
                    printf("Invalid current month.\n");
                    break;
                }

                printf("\n----- STUDENT BUS PASS DETAILS -----\n");

                printf("S.No.        : %d\n", sno);
                printf("Student Name : %s\n", name[sno - 1]);
                printf("Route        : %s\n", route[sno - 1]);
                printf("Fare         : Rs.%d\n", fare[sno - 1]);
                printf("Valid Till   : Month %d\n", validTill[sno - 1]);

                if (currentMonth <= validTill[sno - 1])
                {
                    printf("Status       : Valid\n");
                }
                else
                {
                    printf("Status       : Expired\n");
                }

                break;


            /* FUNCTIONALITY 4: EXIT */

            case 4:

                printf("Thank you. Exiting...\n");
                break;


            default:

                printf("Invalid choice. Please enter 1-4.\n");
        }

    } while (choice != 4);

    return 0;
}
