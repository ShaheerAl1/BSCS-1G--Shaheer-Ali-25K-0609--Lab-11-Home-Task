#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    int roll;
    float marks[3];
    float percent;
    char grade[3];
};

void calc(struct Student *s) {
    float total = 0;
    for (int i = 0; i < 3; i++)
        total += s->marks[i];

    s->percent = total / 3.0;

    if (s->percent >= 90) strcpy(s->grade, "A+");
    else if (s->percent >= 80) strcpy(s->grade, "A");
    else if (s->percent >= 70) strcpy(s->grade, "B+");
    else if (s->percent >= 60) strcpy(s->grade, "B");
    else if (s->percent >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

void inputStudents(struct Student s[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter name: ");
        scanf(" %[^\n]", s[i].name);

        printf("Enter roll: ");
        scanf("%d", &s[i].roll);

        for (int j = 0; j < 3; j++) {
            printf("Marks for subject %d: ", j + 1);
            scanf("%f", &s[i].marks[j]);
            if (s[i].marks[j] < 0 || s[i].marks[j] > 100) {
                printf("Invalid, enter again: ");
                j--;
            }
        }
        calc(&s[i]);
    }
}

void display(struct Student s[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nName: %s", s[i].name);
        printf("\nRoll: %d", s[i].roll);
        printf("\nPercent: %.2f", s[i].percent);
        printf("\nGrade: %s\n", s[i].grade);
    }
}

void searchRoll(struct Student s[], int n) {
    int r;
    printf("Enter roll: ");
    scanf("%d", &r);

    for (int i = 0; i < n; i++) {
        if (s[i].roll == r) {
            printf("\nName: %s\nPercent: %.2f\nGrade: %s\n", 
                   s[i].name, s[i].percent, s[i].grade);
            return;
        }
    }
    printf("Not found.\n");
}

void searchName(struct Student s[], int n) {
    char nm[50];
    printf("Enter name: ");
    scanf(" %[^\n]", nm);

    for (int i = 0; i < n; i++) {
        if (strcmp(s[i].name, nm) == 0) {
            printf("\nRoll: %d\nPercent: %.2f\nGrade: %s\n",
                   s[i].roll, s[i].percent, s[i].grade);
            return;
        }
    }
    printf("Not found.\n");
}

float classAverage(struct Student s[], int n) {
    float sum = 0;
    for (int i = 0; i < n; i++)
        sum += s[i].percent;
    return sum / n;
}

void rankList(struct Student s[], int n) {
    struct Student temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (s[j].percent > s[i].percent) {
                temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }

    for (int i = 0; i < n; i++)
        printf("%d. %s  %.2f  %s\n", 
               i + 1, s[i].name, s[i].percent, s[i].grade);
}

int main() {
    struct Student s[100];
    int n, choice;

    printf("Enter number of students: ");
    scanf("%d", &n);

    inputStudents(s, n);

    while (1) {
        printf("\n1. Display All");
        printf("\n2. Search by Roll");
        printf("\n3. Search by Name");
        printf("\n4. Class Average");
        printf("\n5. Rank List");
        printf("\n6. Exit");
        printf("\nChoose: ");
        scanf("%d", &choice);

        if (choice == 1) display(s, n);
        else if (choice == 2) searchRoll(s, n);
        else if (choice == 3) searchName(s, n);
        else if (choice == 4) {
            float avg = classAverage(s, n);
            printf("Class Average: %.2f\n", avg);

            printf("\nAbove Average:\n");
            for (int i = 0; i < n; i++)
                if (s[i].percent > avg)
                    printf("%s %.2f\n", s[i].name, s[i].percent);

            printf("\nBelow Average:\n");
            for (int i = 0; i < n; i++)
                if (s[i].percent < avg)
                    printf("%s %.2f\n", s[i].name, s[i].percent);
        }
        else if (choice == 5) rankList(s, n);
        else if (choice == 6) break;
    }

    return 0;
}
