#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>

struct Employee {
    int id;
    char name[50];
    char dept[20];
    char desig[20];
    float salary;
    char joinDate[15];
    char phone[15];
    char email[50];
    int experience;
};

int calcExperience(char joinDate[15]) {
    int d, m, y;
    sscanf(joinDate, "%d/%d/%d", &d, &m, &y);

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    int years = tm.tm_year + 1900 - y;
    if (tm.tm_mon + 1 < m || (tm.tm_mon + 1 == m && tm.tm_mday < d)) years--;
    return years;
}

void inputEmployees(struct Employee e[], int n) {
    for (int i = 0; i < n; i++) {
        printf("\nEnter Employee ID: ");
        scanf("%d", &e[i].id);
        printf("Enter Name: ");
        scanf(" %[^\n]", e[i].name);
        printf("Enter Department (IT/HR/Finance/Marketing/Operations): ");
        scanf("%s", e[i].dept);
        printf("Enter Designation (Intern/Junior/Senior/Manager/Director): ");
        scanf("%s", e[i].desig);
        printf("Enter Salary: ");
        scanf("%f", &e[i].salary);
        printf("Enter Joining Date (DD/MM/YYYY): ");
        scanf("%s", e[i].joinDate);
        printf("Enter Phone: ");
        scanf("%s", e[i].phone);
        printf("Enter Email: ");
        scanf("%s", e[i].email);

        e[i].experience = calcExperience(e[i].joinDate);
    }
}

void showEmployee(struct Employee *e) {
    printf("\nID: %d\nName: %s\nDept: %s\nDesig: %s\nSalary: %.2f\nJoin Date: %s\nPhone: %s\nEmail: %s\nExperience: %d years\n",
           e->id, e->name, e->dept, e->desig, e->salary, e->joinDate, e->phone, e->email, e->experience);
}

void deptSalaryStats(struct Employee e[], int n) {
    char depts[5][20] = {"IT", "HR", "Finance", "Marketing", "Operations"};
    for (int d = 0; d < 5; d++) {
        float sum = 0; int count = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(e[i].dept, depts[d]) == 0) {
                sum += e[i].salary;
                count++;
            }
        }
        if (count > 0) printf("\nDepartment: %s  Average Salary: %.2f  Total Salary: %.2f  Employees: %d\n", depts[d], sum/count, sum, count);
    }
}

void annualAppraisal(struct Employee e[], int n) {
    for (int i = 0; i < n; i++) {
        float increment = (5 + rand()%11)/100.0; // 5% to 15%
        e[i].salary += e[i].salary * increment;
    }
    printf("Annual appraisal applied.\n");
}

void searchByDept(struct Employee e[], int n, char dept[]) {
    printf("\nEmployees in %s Department:\n", dept);
    for (int i = 0; i < n; i++) {
        if (strcmp(e[i].dept, dept) == 0) showEmployee(&e[i]);
    }
}

void searchByDesig(struct Employee e[], int n, char desig[]) {
    printf("\nEmployees with %s Designation:\n", desig);
    for (int i = 0; i < n; i++) {
        if (strcmp(e[i].desig, desig) == 0) showEmployee(&e[i]);
    }
}

void searchByExp(struct Employee e[], int n, int exp) {
    printf("\nEmployees with >= %d years experience:\n", exp);
    for (int i = 0; i < n; i++) {
        if (e[i].experience >= exp) showEmployee(&e[i]);
    }
}

void eligiblePromotion(struct Employee e[], int n) {
    printf("\nEmployees eligible for promotion (>3 years in current role):\n");
    for (int i = 0; i < n; i++) {
        if (e[i].experience > 3) showEmployee(&e[i]);
    }
}

int main() {
    struct Employee e[100];
    int n, choice;

    srand(time(NULL)); // seed random number generator for appraisal

    printf("Enter number of employees: ");
    scanf("%d", &n);

    inputEmployees(e, n);

    while (1) {
        printf("\n1. Show All Employees");
        printf("\n2. Department Salary Stats");
        printf("\n3. Annual Appraisal");
        printf("\n4. Search by Department");
        printf("\n5. Search by Designation");
        printf("\n6. Search by Experience");
        printf("\n7. Employees Eligible for Promotion");
        printf("\n8. Exit\nChoose: ");
        scanf("%d", &choice);

        if (choice == 1) {
            for (int i = 0; i < n; i++) showEmployee(&e[i]);
        } else if (choice == 2) deptSalaryStats(e, n);
        else if (choice == 3) annualAppraisal(e, n);
        else if (choice == 4) {
            char dept[20];
            printf("Enter department: ");
            scanf("%s", dept);
            searchByDept(e, n, dept);
        } else if (choice == 5) {
            char desig[20];
            printf("Enter designation: ");
            scanf("%s", desig);
            searchByDesig(e, n, desig);
        } else if (choice == 6) {
            int exp;
            printf("Enter minimum experience: ");
            scanf("%d", &exp);
            searchByExp(e, n, exp);
        } else if (choice == 7) eligiblePromotion(e, n);
        else if (choice == 8) break;
    }

    return 0;
}
