#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GOALS 50
#define NAME_LEN 35
#define INPUT_BUF 128

typedef struct {
    char goalName[NAME_LEN];
    float targetAmount;
    float savedAmount;
    float monthlyDeposit;
} SavingsGoal;

static void trimNewline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

static int readLine(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }
    if (strchr(buffer, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard remaining characters on the line */
        }
    }
    trimNewline(buffer);
    return 1;
}

static int readInt(const char *prompt, int *outValue) {
    char buf[INPUT_BUF];
    char *endPtr = NULL;

    while (1) {
        if (!readLine(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0') {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }
        long val = strtol(buf, &endPtr, 10);
        while (*endPtr == ' ' || *endPtr == '\t') {
            endPtr++;
        }
        if (*endPtr != '\0') {
            printf("Invalid input. Please enter a whole number.\n");
            continue;
        }
        *outValue = (int)val;
        return 1;
    }
}

static int readFloat(const char *prompt, float *outValue) {
    char buf[INPUT_BUF];
    char *endPtr = NULL;

    while (1) {
        if (!readLine(prompt, buf, sizeof(buf))) {
            return 0;
        }
        if (buf[0] == '\0') {
            printf("Invalid input. Please enter a valid number.\n");
            continue;
        }
        float val = strtof(buf, &endPtr);
        while (*endPtr == ' ' || *endPtr == '\t') {
            endPtr++;
        }
        if (*endPtr != '\0') {
            printf("Invalid input. Please enter a valid number.\n");
            continue;
        }
        *outValue = val;
        return 1;
    }
}

/* Convert amount to integer minor units (paise/cents) for safe ceil division */
static long long toMinorUnits(float amount) {
    return (long long)(amount * 100.0f + 0.5f);
}

/* Calculate completion percentage capped at 100% */
static float calculateCompletionPercentage(const SavingsGoal *goal) {
    if (goal->targetAmount <= 0.0f) {
        return 0.0f;
    }
    if (goal->savedAmount >= goal->targetAmount) {
        return 100.0f;
    }
    return (goal->savedAmount / goal->targetAmount) * 100.0f;
}

static float calculateRemainingAmount(const SavingsGoal *goal) {
    float remaining = goal->targetAmount - goal->savedAmount;
    return (remaining > 0.0f) ? remaining : 0.0f;
}

/* Estimate months remaining using ceil-style integer division: (a + b - 1) / b */
static long long estimateMonthsRemaining(float remaining, float monthlyDeposit) {
    long long remUnits = toMinorUnits(remaining);
    long long depUnits = toMinorUnits(monthlyDeposit);

    if (remUnits <= 0) {
        return 0;
    }
    if (depUnits <= 0) {
        return -1;
    }
    return (remUnits + depUnits - 1) / depUnits;
}

static void printProgressBar(float percentage) {
    int width = 20;
    int filled = (int)((percentage / 100.0f) * width + 0.5f);
    if (filled < 0) filled = 0;
    if (filled > width) filled = width;

    putchar('[');
    for (int i = 0; i < width; i++) {
        putchar(i < filled ? '#' : '-');
    }
    putchar(']');
}

static void displayGoalSummary(const SavingsGoal *goal, int index) {
    float remaining = calculateRemainingAmount(goal);
    float percentage = calculateCompletionPercentage(goal);

    printf("\n--- Goal #%d: %s ---\n", index + 1, goal->goalName);
    printf("Target Amount   : Rs. %.2f\n", goal->targetAmount);
    printf("Saved Amount    : Rs. %.2f\n", goal->savedAmount);
    printf("Remaining Need  : Rs. %.2f\n", remaining);
    printf("Monthly Deposit : Rs. %.2f\n", goal->monthlyDeposit);
    printf("Progress        : ");
    printProgressBar(percentage);
    printf(" %.2f%%\n", percentage);

    if (goal->savedAmount >= goal->targetAmount) {
        printf("Status          : Goal Completed! (Progress capped at 100%%)\n");
        if (goal->savedAmount > goal->targetAmount) {
            printf("Surplus Saved   : Rs. %.2f\n", goal->savedAmount - goal->targetAmount);
        }
    } else if (goal->monthlyDeposit <= 0.0f) {
        printf("Warning         : Monthly deposit is <= 0. Cannot estimate months remaining.\n");
    } else {
        long long months = estimateMonthsRemaining(remaining, goal->monthlyDeposit);
        printf("Months Left     : %lld month(s) (estimated)\n", months);
    }
}

static void listGoalNames(const SavingsGoal goals[], int count) {
    printf("\nAvailable Savings Goals:\n");
    for (int i = 0; i < count; i++) {
        float pct = calculateCompletionPercentage(&goals[i]);
        printf("  %d. %s (Saved: Rs. %.2f / Rs. %.2f | %.2f%%)\n",
               i + 1, goals[i].goalName, goals[i].savedAmount,
               goals[i].targetAmount, pct);
    }
}

static void createGoal(SavingsGoal goals[], int *count) {
    if (*count >= MAX_GOALS) {
        printf("\nError: Maximum limit of %d savings goals reached.\n", MAX_GOALS);
        return;
    }

    SavingsGoal g;
    memset(&g, 0, sizeof(g));

    printf("\n=== Create New Savings Goal ===\n");
    while (1) {
        if (!readLine("Enter goal name (max 34 chars): ", g.goalName, sizeof(g.goalName))) {
            return;
        }
        if (g.goalName[0] == '\0') {
            printf("Goal name cannot be empty. Please try again.\n");
            continue;
        }
        break;
    }

    while (1) {
        if (!readFloat("Enter target amount (Rs.): ", &g.targetAmount)) {
            return;
        }
        if (g.targetAmount <= 0.0f) {
            printf("Target amount must be greater than 0.\n");
            continue;
        }
        break;
    }

    while (1) {
        if (!readFloat("Enter initial saved amount (Rs.): ", &g.savedAmount)) {
            return;
        }
        if (g.savedAmount < 0.0f) {
            printf("Saved amount cannot be negative.\n");
            continue;
        }
        break;
    }

    while (1) {
        if (!readFloat("Enter planned monthly deposit (Rs.): ", &g.monthlyDeposit)) {
            return;
        }
        if (g.monthlyDeposit < 0.0f) {
            printf("Monthly deposit cannot be negative.\n");
            continue;
        }
        break;
    }

    goals[*count] = g;
    (*count)++;

    printf("\nGoal \"%s\" created successfully!\n", g.goalName);
    if (g.monthlyDeposit <= 0.0f && g.savedAmount < g.targetAmount) {
        printf("Note: Monthly deposit is 0. Update it later to estimate months remaining.\n");
    }
    displayGoalSummary(&goals[*count - 1], *count - 1);
}

static void logDeposit(SavingsGoal goals[], int count) {
    if (count == 0) {
        printf("\nNo savings goals found. Please create a goal first.\n");
        return;
    }

    printf("\n=== Log Deposit ===\n");
    listGoalNames(goals, count);

    int choice = 0;
    if (!readInt("Select goal number: ", &choice)) {
        return;
    }
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    float deposit = 0.0f;
    if (!readFloat("Enter deposit amount (Rs.): ", &deposit)) {
        return;
    }
    if (deposit <= 0.0f) {
        printf("Error: Deposit amount must be greater than 0.\n");
        return;
    }

    int idx = choice - 1;
    goals[idx].savedAmount += deposit;

    printf("\nDeposited Rs. %.2f toward \"%s\".\n", deposit, goals[idx].goalName);
    displayGoalSummary(&goals[idx], idx);
}

static void updateMonthlyDeposit(SavingsGoal goals[], int count) {
    if (count == 0) {
        printf("\nNo savings goals found. Please create a goal first.\n");
        return;
    }

    printf("\n=== Update Monthly Deposit ===\n");
    listGoalNames(goals, count);

    int choice = 0;
    if (!readInt("Select goal number: ", &choice)) {
        return;
    }
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    float newMonthly = 0.0f;
    if (!readFloat("Enter new monthly deposit (Rs.): ", &newMonthly)) {
        return;
    }
    if (newMonthly < 0.0f) {
        printf("Error: Monthly deposit cannot be negative.\n");
        return;
    }

    int idx = choice - 1;
    goals[idx].monthlyDeposit = newMonthly;

    printf("\nUpdated monthly deposit for \"%s\" to Rs. %.2f.\n",
           goals[idx].goalName, newMonthly);
    displayGoalSummary(&goals[idx], idx);
}

static void viewAllGoals(const SavingsGoal goals[], int count) {
    if (count == 0) {
        printf("\nNo savings goals added yet. Create one to get started!\n");
        return;
    }

    printf("\n============================================\n");
    printf("   ALL SAVINGS GOALS & PROJECTIONS (%d)\n", count);
    printf("============================================\n");

    for (int i = 0; i < count; i++) {
        displayGoalSummary(&goals[i], i);
    }
}

static void simulateGoalContribution(const SavingsGoal goals[], int count) {
    if (count == 0) {
        printf("\nNo savings goals found. Please create a goal first.\n");
        return;
    }

    printf("\n=== Monthly Contribution Simulator ===\n");
    listGoalNames(goals, count);

    int choice = 0;
    if (!readInt("Select goal number to simulate: ", &choice)) {
        return;
    }
    if (choice < 1 || choice > count) {
        printf("Invalid goal number.\n");
        return;
    }

    const SavingsGoal *g = &goals[choice - 1];
    float simDeposit = 0.0f;
    if (!readFloat("Enter hypothetical monthly deposit (Rs., or 0 to use current): ", &simDeposit)) {
        return;
    }
    if (simDeposit < 0.0f) {
        printf("Error: Monthly deposit cannot be negative.\n");
        return;
    }
    if (simDeposit == 0.0f) {
        simDeposit = g->monthlyDeposit;
    }

    float remaining = calculateRemainingAmount(g);
    float percentage = calculateCompletionPercentage(g);

    printf("\n--- Simulation for \"%s\" ---\n", g->goalName);
    printf("Current Progress    : %.2f%% (Rs. %.2f / Rs. %.2f)\n",
           percentage, g->savedAmount, g->targetAmount);
    printf("Remaining Amount    : Rs. %.2f\n", remaining);
    printf("Simulated Deposit   : Rs. %.2f / month\n", simDeposit);

    if (remaining <= 0.0f) {
        printf("Result              : Goal already completed! 0 months remaining.\n");
    } else if (simDeposit <= 0.0f) {
        printf("Warning             : Monthly deposit is <= 0. Cannot estimate months left.\n");
    } else {
        long long months = estimateMonthsRemaining(remaining, simDeposit);
        long long years = months / 12;
        long long extraMonths = months % 12;
        printf("Estimated Time Left : %lld month(s)", months);
        if (years > 0) {
            printf(" (%lld year(s) and %lld month(s))", years, extraMonths);
        }
        printf("\n");
    }
}

static void printMenu(void) {
    printf("\n============================================\n");
    printf("  Savings Goal & Monthly Contribution Sim\n");
    printf("============================================\n");
    printf("1. Create a new savings goal\n");
    printf("2. Log a deposit toward a goal\n");
    printf("3. Update monthly deposit for a goal\n");
    printf("4. View all savings goals & projections\n");
    printf("5. Simulate monthly contribution\n");
    printf("6. Exit\n");
}

int main(void) {
    SavingsGoal goals[MAX_GOALS];
    int goalCount = 0;
    int choice = 0;

    while (1) {
        printMenu();
        if (!readInt("Enter your choice (1-6): ", &choice)) {
            printf("\nInput ended. Exiting program.\n");
            break;
        }

        switch (choice) {
            case 1:
                createGoal(goals, &goalCount);
                break;
            case 2:
                logDeposit(goals, goalCount);
                break;
            case 3:
                updateMonthlyDeposit(goals, goalCount);
                break;
            case 4:
                viewAllGoals(goals, goalCount);
                break;
            case 5:
                simulateGoalContribution(goals, goalCount);
                break;
            case 6:
                printf("\nThank you for using the Savings Goal Simulator!\n");
                return 0;
            default:
                printf("\nInvalid choice. Please enter a number between 1 and 6.\n");
                break;
        }
    }

    return 0;
}
