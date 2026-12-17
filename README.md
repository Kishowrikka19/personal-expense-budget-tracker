# Personal Expense and Budget Tracking System

A beginner-friendly C mini-project for recording daily expenses, checking a monthly budget, calculating remaining funds, and generating an expense report.

## Features
- Add expenses with date, category, amount, and payment type.
- Calculate total expenses.
- Set and check a monthly budget.
- Display a warning when the budget is exceeded.
- Generate an expense report.
- Save and reload expenses and the monthly budget using text files.

## Files
- `main.c` — menu, structures, union, functions, calculations, and file handling.
- `settings.c` — defines the shared `monthlyBudget` variable.
- `expenses.txt` — created automatically when the program saves expenses.
- `budget.txt` — created automatically when the program saves the budget.

## C concepts demonstrated
- **Arrays:** stores multiple expense records.
- **Functions:** separates adding, calculating, checking, reporting, and file operations.
- **Pointers:** passes an expense record using a structure pointer.
- **Structures:** defines `Expense`, `Budget`, and `Category`.
- **Union:** stores one active payment reference (cash, card, or UPI) in shared memory.
- **File handling:** uses `FILE *`, `fopen`, `fprintf`, `fscanf`, and `fclose`.
- **Storage classes:** uses `auto`, `register`, `static`, and `extern`.

## Compile and run

### GCC (Linux / macOS)
```bash
gcc main.c settings.c -o expense_tracker
./expense_tracker
```

### Windows (GCC / MinGW)
```bash
gcc main.c settings.c -o expense_tracker.exe
expense_tracker.exe
```

Both `.c` files must be compiled together because `main.c` uses the variable defined in `settings.c`.

## Team module plan
Divide the work among four members and make sure each member understands and uploads their own contribution:
1. Expense entry and display.
2. Total calculation and savings.
3. Monthly budget and budget alerts.
4. Reports and file handling.

The supplied program is a combined starter implementation. Your team should review it, test it, and split the work into separate modules according to your faculty's instructions.

## Important notes
- The program supports up to 100 expense records in one run.
- Use sample references such as `UPI001`; do not enter actual bank, card, or private payment credentials.
- The sample categories are entered as one word (for example, `Food` or `Travel`).
- This is an educational console project, not a financial application.
