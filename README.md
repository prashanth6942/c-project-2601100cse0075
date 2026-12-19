# Savings Goal & Monthly Contribution Simulator

**Course:** C Programming Language  
**Project #30** | **Roll Number:** `2601100cse0075`  
**Repository Name:** `c-project-2601100cse0075`

## What the Project Does

A menu-driven C program that helps you track multiple savings goals (such as a laptop, bike, or emergency fund) and project how many months are needed to reach each target.

### Key Features
- Uses the required `SavingsGoal` struct:
  - `char goalName[35]`
  - `float targetAmount`
  - `float savedAmount`
  - `float monthlyDeposit`
- Create up to 50 savings goals and validate all numeric inputs.
- Log new deposits toward any chosen goal and update planned monthly deposits.
- Calculate completion percentage `((savedAmount / targetAmount) * 100)` and remaining amount needed.
- Estimate months remaining using ceil-style integer division (`(remaining + deposit - 1) / deposit`) scaled to integer paise/cents so floating-point precision errors are avoided and no `-lm` flag is required.
- Simulate hypothetical monthly deposit amounts for any goal without changing its saved plan.
- Edge-case handling:
  - Caps display progress at `100.00%` when `savedAmount >= targetAmount` (and shows any surplus).
  - Warns clearly when `monthlyDeposit <= 0` while estimating months remaining.
  - Rejects invalid non-numeric input, negative amounts, and zero/negative targets or deposits.

## How to Compile and Run

### Requirements
- A standard C compiler such as `gcc` (C11 compatible).

### Compile
```bash
gcc -Wall -Wextra -Wpedantic -std=c11 main.c -o savings_sim
```

### Run
- **Linux / macOS:**
  ```bash
  ./savings_sim
  ```
- **Windows (PowerShell / Command Prompt):**
  ```cmd
  savings_sim.exe
  ```

## Sample Input and Output

### Sample Input Sequence
```text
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
4
5
2
8500
6
```

### Sample Output
```text
=== Create New Savings Goal ===
Enter goal name (max 34 chars): Laptop
Enter target amount (Rs.): 60000
Enter initial saved amount (Rs.): 15000
Enter planned monthly deposit (Rs.): 7000

Goal "Laptop" created successfully!

--- Goal #1: Laptop ---
Target Amount   : Rs. 60000.00
Saved Amount    : Rs. 15000.00
Remaining Need  : Rs. 45000.00
Monthly Deposit : Rs. 7000.00
Progress        : [#####---------------] 25.00%
Months Left     : 7 month(s) (estimated)

=== Create New Savings Goal ===
Enter goal name (max 34 chars): Emergency Fund
Enter target amount (Rs.): 50000
Enter initial saved amount (Rs.): 10000
Enter planned monthly deposit (Rs.): 0

Goal "Emergency Fund" created successfully!
Note: Monthly deposit is 0. Update it later to estimate months remaining.

--- Goal #2: Emergency Fund ---
Target Amount   : Rs. 50000.00
Saved Amount    : Rs. 10000.00
Remaining Need  : Rs. 40000.00
Monthly Deposit : Rs. 0.00
Progress        : [####----------------] 20.00%
Warning         : Monthly deposit is <= 0. Cannot estimate months remaining.

=== Log Deposit ===
Select goal number: 1
Enter deposit amount (Rs.): 50000

Deposited Rs. 50000.00 toward "Laptop".

--- Goal #1: Laptop ---
Target Amount   : Rs. 60000.00
Saved Amount    : Rs. 65000.00
Remaining Need  : Rs. 0.00
Monthly Deposit : Rs. 7000.00
Progress        : [####################] 100.00%
Status          : Goal Completed! (Progress capped at 100%)
Surplus Saved   : Rs. 5000.00

=== Monthly Contribution Simulator ===
Select goal number to simulate: 2
Enter hypothetical monthly deposit (Rs., or 0 to use current): 8500

--- Simulation for "Emergency Fund" ---
Current Progress    : 20.00% (Rs. 10000.00 / Rs. 50000.00)
Remaining Amount    : Rs. 40000.00
Simulated Deposit   : Rs. 8500.00 / month
Estimated Time Left : 5 month(s)
```
