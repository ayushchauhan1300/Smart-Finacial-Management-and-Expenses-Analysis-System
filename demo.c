#include <stdio.h>
#include <stdlib.h>

#define MAX 100

float amount[MAX];
int type[MAX];
int category[MAX];
int n = 0;
float budget = 0;

char *names[6] = {"", "Food", "Transport", "Shopping", "Bills", "Other"};

int getInt(int min, int max) {
    int x, c;
    while (scanf("%d", &x) != 1 || x < min || x > max) {
        if (feof(stdin)) exit(0);
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Invalid! Enter a number from %d to %d: ", min, max);
    }
    while ((c = getchar()) != '\n' && c != EOF);
    return x;
}

float getAmount() {
    float x;
    int c;
    while (scanf("%f", &x) != 1 || x <= 0) {
        if (feof(stdin)) exit(0);
        while ((c = getchar()) != '\n' && c != EOF);
        printf("Invalid! Enter an amount greater than 0: ");
    }
    while ((c = getchar()) != '\n' && c != EOF);
    return x;
}

void addRecord(int t) {
    if (n >= MAX) {
        printf("Storage is full!\n");
        return;
    }

    printf("Enter amount: ");
    amount[n] = getAmount();
    type[n] = t;

    if (t == 2) {
        printf("Category: 1.Food 2.Transport 3.Shopping 4.Bills 5.Other\n");
        printf("Choose category (1-5): ");
        category[n] = getInt(1, 5);
    } else {
        category[n] = 0;
    }

    n++;
    printf("Record added.\n");
}

void viewAll() {
    int i;

    if (n == 0) {
        printf("No records yet.\n");
        return;
    }

    printf("\nNo.  Type     Category    Amount\n");
    printf("-------------------------------------\n");

    for (i = 0; i < n; i++) {
        if (type[i] == 1)
            printf("%-4d Income   -           %.2f\n", i + 1, amount[i]);
        else
            printf("%-4d Expense  %-10s  %.2f\n",
                   i + 1, names[category[i]], amount[i]);
    }
}

void summary() {
    int i;
    float income = 0, expense = 0, balance;

    for (i = 0; i < n; i++) {
        if (type[i] == 1)
            income += amount[i];
        else
            expense += amount[i];
    }

    balance = income - expense;

    printf("\n----- SUMMARY -----\n");
    printf("Total Income  : %.2f\n", income);
    printf("Total Expense : %.2f\n", expense);
    printf("Balance       : %.2f\n", balance);

    if (income > 0) {
        printf("Savings Rate  : %.1f%%\n", balance / income * 100);

        if (balance < 0)
            printf("Tip: You are spending more than you earn!\n");
        else if (balance / income < 0.2)
            printf("Tip: Try to save at least 20%% of your income.\n");
        else
            printf("Tip: Good saving habit!\n");
    }

    if (budget > 0) {
        if (expense > budget)
            printf("ALERT: Budget crossed by %.2f\n", expense - budget);
        else
            printf("Budget left: %.2f\n", budget - expense);
    }
}

void analysis() {
    float total[6] = {0};
    float sum = 0;
    int i, top = 1;

    for (i = 0; i < n; i++) {
        if (type[i] == 2) {
            total[category[i]] += amount[i];
            sum += amount[i];
        }
    }

    if (sum == 0) {
        printf("No expenses to analyse.\n");
        return;
    }

    printf("\n----- CATEGORY ANALYSIS -----\n");

    for (i = 1; i <= 5; i++) {
        printf("%-10s %10.2f  (%.1f%%)\n",
               names[i], total[i], total[i] / sum * 100);

        if (total[i] > total[top])
            top = i;
    }

    printf("Highest spending: %s\n", names[top]);
}

int main() {
    int choice;

    do {
        printf("\n===== SMART FINANCIAL MANAGER =====\n");
        printf("1. Add Income\n");
        printf("2. Add Expense\n");
        printf("3. View All Records\n");
        printf("4. Summary\n");
        printf("5. Category Analysis\n");
        printf("6. Set Monthly Budget\n");
        printf("7. Exit\n");
        printf("Enter choice (1-7): ");

        choice = getInt(1, 7);

        switch (choice) {
            case 1:
                addRecord(1);
                break;

            case 2:
                addRecord(2);
                break;

            case 3:
                viewAll();
                break;

            case 4:
                summary();
                break;

            case 5:
                analysis();
                break;

            case 6:
                printf("Enter monthly budget: ");
                budget = getAmount();
                printf("Budget set.\n");
                break;

            case 7:
                printf("Thank you!\n");
                break;
        }

    } while (choice != 7);

    return 0;
}