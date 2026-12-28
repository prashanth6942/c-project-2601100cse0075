# Savings Goal & Monthly Contribution Simulator

**Roll No:** 2601100cse0075 **Project No:** 30 **Course:** Computational Problem Solving through C

## What the Project Does

This is a simple C program to track multiple savings goals (like a laptop, bike, or emergency fund). You can add new goals, log deposits, update monthly deposits, view progress percentages, and check how many months are needed to reach each goal.

It uses a `SavingsGoal` struct with:

* `char goalName[35]`
* `float targetAmount`
* `float savedAmount`
* `float monthlyDeposit`

### Features & Validations

* Add multiple savings goals and add deposits to a selected goal.
* Calculates remaining amount and completion percentage `(savedAmount / targetAmount) * 100`.
* Caps progress at `100.00%` when `savedAmount >= targetAmount`.
* Estimates months remaining using ceil-style integer division `(remaining + deposit - 1) / deposit` when `monthlyDeposit > 0`.
* Shows a warning message if `monthlyDeposit <= 0` when estimating months left.
* Rejects zero/negative target amount and negative saved/deposit amounts.

## How to Compile and Run

1. Open terminal in the project folder.
2. Compile the program:

    gcc main.c -o savings

3. Run the program:

* On Linux / Mac:

    ./savings

* On Windows:

    savings.exe

## Sample Input and Output

### Sample Input

    1
    Laptop
    60000
    15000
    7000
    1
    Emergency Fund
    50000
    10000
    0
    2
    1
    50000
    5
    2
    8500
    6

### Sample Output

    Goal 1: Laptop
    Target Amount   : 60000.00
    Saved Amount    : 15000.00
    Remaining       : 45000.00
    Monthly Deposit : 7000.00
    Progress        : 25.00%
    Months Needed   : 7 month(s)

    Goal 2: Emergency Fund
    Target Amount   : 50000.00
    Saved Amount    : 10000.00
    Remaining       : 40000.00
    Monthly Deposit : 0.00
    Progress        : 20.00%
    Warning         : Monthly deposit is 0 or negative. Cannot estimate months left.

    Deposit added!
    Goal 1: Laptop
    Target Amount   : 60000.00
    Saved Amount    : 65000.00
    Remaining       : 0.00
    Monthly Deposit : 7000.00
    Progress        : 100.00%
    Status          : Goal completed!

    Remaining amount : 40000.00
    Estimated time   : 5 month(s) with 8500.00 per month

