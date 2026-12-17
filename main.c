#include <stdio.h>
#include <string.h>

#define MAX_EXPENSES 100

extern double monthlyBudget;
static int expenseCount = 0;

struct Expense {
    char date[15];
    char category[30];
    float amount;
    char paymentType[10];
    union {
        char cashReference[20];
        char cardReference[20];
        char upiReference[20];
    } payment;
};

struct Budget {
    double limit;
};

struct Category {
    char name[30];
    float total;
};

struct Expense expenses[MAX_EXPENSES];

void addExpense(void);
float calculateTotal(void);
void setBudget(void);
void checkBudget(void);
void generateReport(void);
void saveExpenses(void);
void loadExpenses(void);
void saveBudget(void);
void loadBudget(void);

int main(void) {
    int choice;

    loadBudget();
    loadExpenses();

    do {
        printf("\\n===== PERSONAL EXPENSE AND BUDGET TRACKER =====\\n");
        printf("1. Add Expense\\n");
        printf("2. Calculate Total Expenses\\n");
        printf("3. Set Monthly Budget\\n");
        printf("4. Check Budget\\n");
        printf("5. Generate Expense Report\\n");
        printf("6. Save and Exit\\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\\n");
            while (getchar() != '\\n') { }
            continue;
        }

        switch (choice) {
            case 1:
                addExpense();
                break;
            case 2:
                printf("Total expenses: Rs. %.2f\\n", calculateTotal());
                break;
            case 3:
                setBudget();
                break;
            case 4:
                checkBudget();
                break;
            case 5:
                generateReport();
                break;
            case 6:
                saveExpenses();
                saveBudget();
                printf("Data saved. Thank you!\\n");
                break;
            default:
                printf("Invalid choice. Try again.\\n");
        }
    } while (choice != 6);

    return 0;
}

void addExpense(void) {
    struct Expense *ptr;
    char paymentType[10];

    if (expenseCount >= MAX_EXPENSES) {
        printf("Expense storage is full.\\n");
        return;
    }

    ptr = &expenses[expenseCount];

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%14s", ptr->date);

    printf("Enter category (Food/Travel/Education/Shopping/Other): ");
    scanf("%29s", ptr->category);

    printf("Enter amount: ");
    if (scanf("%f", &ptr->amount) != 1 || ptr->amount < 0) {
        printf("Invalid amount. Expense was not added.\\n");
        while (getchar() != '\\n') { }
        return;
    }

    printf("Payment type (Cash/Card/UPI): ");
    scanf("%9s", paymentType);

    if (strcmp(paymentType, "Cash") == 0 ||
        strcmp(paymentType, "cash") == 0) {
        strcpy(ptr->paymentType, "Cash");
        printf("Enter a short cash reference (e.g. CASH1): ");
        scanf("%19s", ptr->payment.cashReference);
    } else if (strcmp(paymentType, "Card") == 0 ||
               strcmp(paymentType, "card") == 0) {
        strcpy(ptr->paymentType, "Card");
        printf("Enter a short card reference (do not enter card number): ");
        scanf("%19s", ptr->payment.cardReference);
    } else if (strcmp(paymentType, "UPI") == 0 ||
               strcmp(paymentType, "upi") == 0) {
        strcpy(ptr->paymentType, "UPI");
        printf("Enter a short UPI reference (do not enter private details): ");
        scanf("%19s", ptr->payment.upiReference);
    } else {
        printf("Invalid payment type. Expense was not added.\\n");
        return;
    }

    expenseCount++;
    printf("Expense added successfully!\\n");
}

float calculateTotal(void) {
    auto float total = 0.0f;
    register int i;

    for (i = 0; i < expenseCount; i++) {
        total += expenses[i].amount;
    }
    return total;
}

void setBudget(void) {
    printf("Enter monthly budget: Rs. ");
    if (scanf("%lf", &monthlyBudget) != 1 || monthlyBudget < 0) {
        printf("Invalid budget.\\n");
        while (getchar() != '\\n') { }
        return;
    }
    saveBudget();
    printf("Monthly budget updated.\\n");
}

void checkBudget(void) {
    float total = calculateTotal();

    printf("\\nMonthly budget: Rs. %.2f\\n", monthlyBudget);
    printf("Total expenses: Rs. %.2f\\n", total);

    if (total > monthlyBudget) {
        printf("Warning: You have exceeded your budget by Rs. %.2f\\n",
               total - monthlyBudget);
    } else {
        printf("You are within your budget.\\n");
        printf("Remaining budget: Rs. %.2f\\n", monthlyBudget - total);
    }
}

void generateReport(void) {
    static int reportCount = 0;
    int i;

    reportCount++;
    printf("\\n=============== EXPENSE REPORT ===============\\n");

    if (expenseCount == 0) {
        printf("No expenses recorded yet.\\n");
    }

    for (i = 0; i < expenseCount; i++) {
        printf("%d. Date: %s | Category: %s | Amount: Rs. %.2f | Payment: %s\\n",
               i + 1, expenses[i].date, expenses[i].category,
               expenses[i].amount, expenses[i].paymentType);
    }

    printf("-----------------------------------------------\\n");
    printf("Total expenses: Rs. %.2f\\n", calculateTotal());
    printf("Monthly budget: Rs. %.2f\\n", monthlyBudget);
    printf("Savings/remaining budget: Rs. %.2f\\n",
           monthlyBudget - calculateTotal());
    printf("Reports generated in this run: %d\\n", reportCount);
}

void saveExpenses(void) {
    FILE *fp = fopen("expenses.txt", "w");
    int i;
    char reference[20];

    if (fp == NULL) {
        printf("Could not save expenses file.\\n");
        return;
    }

    for (i = 0; i < expenseCount; i++) {
        if (strcmp(expenses[i].paymentType, "Cash") == 0) {
            strcpy(reference, expenses[i].payment.cashReference);
        } else if (strcmp(expenses[i].paymentType, "Card") == 0) {
            strcpy(reference, expenses[i].payment.cardReference);
        } else {
            strcpy(reference, expenses[i].payment.upiReference);
        }

        fprintf(fp, "%s %s %.2f %s %s\\n",
                expenses[i].date, expenses[i].category,
                expenses[i].amount, expenses[i].paymentType, reference);
    }

    fclose(fp);
}

void loadExpenses(void) {
    FILE *fp = fopen("expenses.txt", "r");
    char reference[20];

    if (fp == NULL) {
        return;
    }

    while (expenseCount < MAX_EXPENSES &&
           fscanf(fp, "%14s %29s %f %9s %19s",
                  expenses[expenseCount].date,
                  expenses[expenseCount].category,
                  &expenses[expenseCount].amount,
                  expenses[expenseCount].paymentType,
                  reference) == 5) {

        if (strcmp(expenses[expenseCount].paymentType, "Cash") == 0) {
            strcpy(expenses[expenseCount].payment.cashReference, reference);
        } else if (strcmp(expenses[expenseCount].paymentType, "Card") == 0) {
            strcpy(expenses[expenseCount].payment.cardReference, reference);
        } else if (strcmp(expenses[expenseCount].paymentType, "UPI") == 0) {
            strcpy(expenses[expenseCount].payment.upiReference, reference);
        } else {
            continue;
        }
        expenseCount++;
    }

    fclose(fp);
}

void saveBudget(void) {
    FILE *fp = fopen("budget.txt", "w");

    if (fp == NULL) {
        printf("Could not save budget file.\\n");
        return;
    }

    fprintf(fp, "%.2f\\n", monthlyBudget);
    fclose(fp);
}

void loadBudget(void) {
    FILE *fp = fopen("budget.txt", "r");

    if (fp == NULL) {
        return;
    }

    fscanf(fp, "%lf", &monthlyBudget);
    fclose(fp);
}
