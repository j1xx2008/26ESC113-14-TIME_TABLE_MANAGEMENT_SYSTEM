#include <stdio.h>
#include <string.h>

int  sno[50];
char day[50][20];
int  period[50];
char subject[50][20];
int  count = 0;

/* The seven valid days, in order */
char weekDays[7][20] = {"Monday", "Tuesday", "Wednesday", "Thursday",
                        "Friday", "Saturday", "Sunday"};

/* Compares two words ignoring capital/small letters.
   Returns 1 if same, 0 if different. */
int sameIgnoreCase(char a[], char b[])
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0')
    {
        char ca = a[i];
        char cb = b[i];
        if (ca >= 'A' && ca <= 'Z') ca = ca + 32;   /* make small letter */
        if (cb >= 'A' && cb <= 'Z') cb = cb + 32;
        if (ca != cb) return 0;
        i++;
    }
    return a[i] == '\0' && b[i] == '\0';
}

/* Returns 1 if the word is a real day name, otherwise 0 */
int isValidDay(char d[])
{
    int i;
    for (i = 0; i < 7; i++)
    {
        if (sameIgnoreCase(d, weekDays[i]) == 1)
            return 1;
    }
    return 0;
}

/* F1: Add a period */
void addPeriod()
{
    char newDay[20];
    int  newPeriod;
    int  i;

    if (count >= 50)
    {
        printf("Timetable is full.\n");
        return;
    }

    printf("Enter day: ");
    scanf("%s", newDay);

    if (isValidDay(newDay) == 0)
    {
        printf("Invalid day. Enter Monday to Sunday.\n");
        return;
    }

    printf("Enter period number (1-8): ");
    scanf("%d", &newPeriod);
    getchar();   /* removes the extra newline left by scanf */

    if (newPeriod < 1 || newPeriod > 8)
    {
        printf("Period must be between 1 and 8.\n");
        return;
    }

    /* Clash check: same day and same period already used? */
    for (i = 0; i < count; i++)
    {
        if (sameIgnoreCase(day[i], newDay) == 1 && period[i] == newPeriod)
        {
            printf("Clash! %s already has a class in period %d.\n", newDay, newPeriod);
            return;
        }
    }

    /* fgets reads the whole line, so subjects with spaces work */
    printf("Enter subject: ");
    fgets(subject[count], 20, stdin);
    subject[count][strcspn(subject[count], "\n")] = '\0';   /* remove '\n' */

    sno[count] = count + 1;
    strcpy(day[count], newDay);
    period[count] = newPeriod;
    count++;

    printf("Period added.\n");
}

/* F2: View timetable as a day-wise grid */
void viewTimetable()
{
    int  i, w, p;
    int  maxPeriod = 0;
    char cell[20];

    if (count == 0)
    {
        printf("Timetable is empty.\n");
        return;
    }

    /* find the biggest period number used */
    for (i = 0; i < count; i++)
    {
        if (period[i] > maxPeriod)
            maxPeriod = period[i];
    }

    /* heading row: Day | P1 | P2 | ... */
    printf("\n%-12s", "Day");
    for (p = 1; p <= maxPeriod; p++)
        printf("| P%-18d", p);
    printf("\n");

    for (i = 0; i < 12 + maxPeriod * 21; i++)
        printf("-");
    printf("\n");

    /* one row for each day */
    for (w = 0; w < 7; w++)
    {
        printf("%-12s", weekDays[w]);
        for (p = 1; p <= maxPeriod; p++)
        {
            strcpy(cell, "-");   /* "-" means free period */
            for (i = 0; i < count; i++)
            {
                if (sameIgnoreCase(day[i], weekDays[w]) == 1 && period[i] == p)
                    strcpy(cell, subject[i]);
            }
            printf("| %-19s", cell);
        }
        printf("\n");
    }
}

void searchBySubject()
{
    char key[20];
    int  i, found = 0;

    if (count == 0)
    {
        printf("Timetable is empty.\n");
        return;
    }

    getchar();   /* removes the extra newline from the menu choice */
    printf("Enter subject to search: ");
    fgets(key, 20, stdin);
    key[strcspn(key, "\n")] = '\0';

    for (i = 0; i < count; i++)
    {
        if (sameIgnoreCase(subject[i], key) == 1)
        {
            if (found == 0)
            {
                printf("\nDay         Period  Subject\n");
                printf("-----------------------------\n");
            }
            printf("%-11s %-7d %s\n", day[i], period[i], subject[i]);
            found = 1;
        }
    }

    if (found == 0)
        printf("No periods found for %s.\n", key);
}

void searchByDay()
{
    char key[20];
    int  i, found = 0;

    if (count == 0)
    {
        printf("Timetable is empty.\n");
        return;
    }

    printf("Enter day to search: ");
    scanf("%s", key);

    for (i = 0; i < count; i++)
    {
        if (sameIgnoreCase(day[i], key) == 1)
        {
            if (found == 0)
            {
                printf("\nDay         Period  Subject\n");
                printf("-----------------------------\n");
            }
            printf("%-11s %-7d %s\n", day[i], period[i], subject[i]);
            found = 1;
        }
    }

    if (found == 0)
        printf("No periods found for %s.\n", key);
}

int main()
{
    int choice;

    do
    {
        printf("\n--- CLASS TIMETABLE ---\n");
        printf("1. Add period\n");
        printf("2. View timetable\n");
        printf("3. Search by subject\n");
        printf("4. Search by day\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: addPeriod();       break;
            case 2: viewTimetable();   break;
            case 3: searchBySubject(); break;
            case 4: searchByDay();     break;
            case 5: printf("\nExiting the program. Goodbye!\n"); break;
            default: printf("\nInvalid choice. Please enter 1 to 5.\n");
        }
    } while (choice != 5);

    return 0;
}
