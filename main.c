```c
#include <stdio.h>
#include <string.h>

#define MAX_GOALS 50

struct SavingsGoal {
    char goalName[35];
    float targetAmount;
    float savedAmount;
    float monthlyDeposit;
};

struct SavingsGoal goals[MAX_GOALS];
int count = 0;

void showGoal(int i) {
    float remaining = goals[i].targetAmount - goals[i].savedAmount;
    if (remaining < 0) {
        remaining = 0;
    }

    float percent = (goals[i].savedAmount / goals[i].targetAmount) * 100.0f;
    if (percent > 100.0f) {
        percent = 100.0f;
    }

    printf("\nGoal %d: %s\n", i + 1, goals[i].goalName);
    printf("Target Amount   : %.2f\n", goals[i].targetAmount);
    printf("Saved Amount    : %.2f\n", goals[i].savedAmount);
    printf("Remaining       : %.2f\n", remaining);
    printf("Monthly Deposit : %.2f\n", goals[i].monthlyDeposit);
    printf("Progress        : %.2f%%\n", percent);

    if (goals[i].savedAmount >= goals[i].targetAmount) {
        printf("Status          : Goal completed!\n");
    } else if (goals[i].monthlyDeposit <= 0) {
        printf("Warning         : Monthly deposit is 0 or negative. Cannot estimate months left.\n");
    } else {
        // ceil-style integer division: (a + b - 1) / b
        int remInt = (int)(remaining + 0.9999f);
        int depInt = (int)goals[i].monthlyDeposit;
        int months;

        if (depInt <= 0) {
            // for very small positive deposits like 0.5
            int remPaise = (int)(remaining * 100.0f + 0.5f);
            int depPaise = (int)(goals[i].monthlyDeposit * 100.0f + 0.5f);
            months = (remPaise + depPaise - 1) / depPaise;
        } else {
            months = (remInt + depInt - 1) / depInt;
        }
        printf("Months Needed   : %d month(s)\n", months);
    }
}

void createGoal() {
    if (count >= MAX_GOALS) {
        printf("Cannot add more goals. Limit reached.\n");
        return;
    }

    printf("\n--- Add New Savings Goal ---\n");
    printf("Enter goal name: ");
    getchar(); // clear newline left by scanf
    fgets(goals[count].goalName, 35, stdin);
    goals[count].goalName[strcspn(goals[count].goalName, "\n")] = '\0';

    if (strlen(goals[count].goalName) == 0) {
        printf("Goal name cannot be empty.\n");
        return;
    }

    printf("Enter target amount: ");
    scanf("%f", &goals[count].targetAmount);
    if (goals[count].targetAmount <= 0) {
        printf("Target amount must be greater than 0.\n");
        return;
    }

    printf("Enter already saved amount: ");
    scanf("%f", &goals[count].savedAmount);
    if (goals[count].savedAmount < 0) {
        printf("Saved amount cannot be negative.\n");
        return;
    }

    printf("Enter monthly deposit amount: ");
    scanf("%f", &goals[count].monthlyDeposit);
    if (goals[count].monthlyDeposit < 0) {
        printf("Monthly deposit cannot be negative.\n");
        return;
    }

    printf("Goal added successfully!\n");
    showGoal(count);
    count++;
}

void addDeposit() {
    if (count == 0) {
        printf("\nNo goals found. Please create a goal first.\n");
        return;
    }

    int choice;
    float amount;

    printf("\n--- Add Deposit ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Saved: %.2f / %.2f)\n", i + 1, goals[i].goalName, goals[i].savedAmount, goals[i].targetAmount);
    }

    printf("Select goal number: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    printf("Enter deposit amount: ");
    scanf("%f", &amount);
    if (amount <= 0) {
        printf("Deposit amount must be greater than 0.\n");
        return;
    }

    goals[choice - 1].savedAmount += amount;
    printf("Deposit added!\n");
    showGoal(choice - 1);
}

void updateMonthly() {
    if (count == 0) {
        printf("\nNo goals found. Please create a goal first.\n");
        return;
    }

    int choice;
    float newDeposit;

    printf("\n--- Update Monthly Deposit ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s (Current monthly: %.2f)\n", i + 1, goals[i].goalName, goals[i].monthlyDeposit);
    }

    printf("Select goal number: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    printf("Enter new monthly deposit: ");
    scanf("%f", &newDeposit);
    if (newDeposit < 0) {
        printf("Monthly deposit cannot be negative.\n");
        return;
    }

    goals[choice - 1].monthlyDeposit = newDeposit;
    printf("Monthly deposit updated!\n");
    showGoal(choice - 1);
}

void viewAllGoals() {
    if (count == 0) {
        printf("\nNo goals added yet.\n");
        return;
    }

    printf("\n--- All Savings Goals ---\n");
    for (int i = 0; i < count; i++) {
        showGoal(i);
    }
}

void simulateMonths() {
    if (count == 0) {
        printf("\nNo goals found. Please create a goal first.\n");
        return;
    }

    int choice;
    float testDeposit;

    printf("\n--- Simulate Monthly Contribution ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, goals[i].goalName);
    }

    printf("Select goal number: ");
    scanf("%d", &choice);
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    int idx = choice - 1;
    float remaining = goals[idx].targetAmount - goals[idx].savedAmount;
    if (remaining <= 0) {
        printf("This goal is already completed! 0 months needed.\n");
        return;
    }

    printf("Enter monthly deposit to test: ");
    scanf("%f", &testDeposit);
    if (testDeposit <= 0) {
        printf("Warning: Monthly deposit must be greater than 0 to estimate months left.\n");
        return;
    }

    int remInt = (int)(remaining + 0.9999f);
    int depInt = (int)testDeposit;
    int months;

    if (depInt <= 0) {
        int remPaise = (int)(remaining * 100.0f + 0.5f);
        int depPaise = (int)(testDeposit * 100.0f + 0.5f);
        months = (remPaise + depPaise - 1) / depPaise;
    } else {
        months = (remInt + depInt - 1) / depInt;
    }

    printf("Remaining amount : %.2f\n", remaining);
    printf("Estimated time   : %d month(s) with %.2f per month\n", months, testDeposit);
}

int main() {
    int choice;

    while (1) {
        printf("\n=== Savings Goal & Monthly Contribution Simulator ===\n");
        printf("1. Create Savings Goal\n");
        printf("2. Log Deposit\n");
        printf("3. Update Monthly Deposit\n");
        printf("4. View All Goals\n");
        printf("5. Simulate Monthly Deposit\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                createGoal();
                break;
            case 2:
                addDeposit();
                break;
            case 3:
                updateMonthly();
                break;
            case 4:
                viewAllGoals();
                break;
            case 5:
                simulateMonths();
                break;
            case 6:
                printf("Exiting program. Thank you!\n");
                return 0;
            default:
                printf("Invalid choice. Please enter 1 to 6.\n");
        }
    }

    return 0;
}
```
