#include <stdio.h>
#include <math.h>
#include <ctype.h>

#define MAX_HISTORY 10

// Structure to store past calculations
typedef struct {
    double num1;
    double num2;
    char op;
    double result;
    int is_unary;
} HistoryEntry;

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void printHistory(HistoryEntry history[], int count) {
    printf("\n--- Calculation History (Last %d) ---\n", count);
    if (count == 0) {
        printf("No calculations yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        if (history[i].is_unary) {
            printf("%d: sqrt(%.2lf) = %.2lf\n", i + 1, history[i].num1, history[i].result);
        } else {
            printf("%d: %.2lf %c %.2lf = %.2lf\n", i + 1, history[i].num1, history[i].op, history[i].num2, history[i].result);
        }
    }
    printf("-------------------------------------\n");
}

int main() {
    char op;
    double num1, num2, result;
    HistoryEntry history[MAX_HISTORY];
    int historyCount = 0;

    printf("=== Advanced C Calculator ===\n");

    while (1) {
        printf("\nOperators: +  -  *  /  %%  ^  r (sqrt)\n");
        printf("Commands : h (history), q (quit)\n");
        printf("Enter operator or command: ");
        
        if (scanf(" %c", &op) != 1) {
            clearInputBuffer();
            continue;
        }
        op = tolower(op);

        // Feature 1: Exit condition for continuous loop
        if (op == 'q') {
            printf("Exiting calculator. Goodbye!\n");
            break;
        }

        // Feature 3: View History
        if (op == 'h') {
            printHistory(history, historyCount);
            continue;
        }

        // Feature 2: Square Root (Unary operation)
        if (op == 'r') {
            printf("Enter a number: ");
            if (scanf("%lf", &num1) != 1) {
                printf("Error! Invalid number input.\n");
                clearInputBuffer();
                continue;
            }
            if (num1 < 0) {
                printf("Error! Cannot calculate square root of a negative number.\n");
                continue;
            }
            result = sqrt(num1);
            printf("Result: sqrt(%.2lf) = %.2lf\n", num1, result);

            // Save to history
            if (historyCount < MAX_HISTORY) {
                history[historyCount++] = (HistoryEntry){num1, 0, op, result, 1};
            }
            continue;
        }

        // Standard Binary Operations
        printf("Enter two operands: ");
        if (scanf("%lf %lf", &num1, &num2) != 2) {
            printf("Error! Invalid number input.\n");
            clearInputBuffer();
            continue;
        }

        int valid = 1;
        switch (op) {
            case '+':
                result = num1 + num2;
                break;
            case '-':
                result = num1 - num2;
                break;
            case '*':
                result = num1 * num2;
                break;
            case '/':
                if (num2 != 0.0) {
                    result = num1 / num2;
                } else {
                    printf("Error! Division by zero.\n");
                    valid = 0;
                }
                break;
            case '%':
                if ((int)num2 != 0) {
                    result = fmod(num1, num2); // Better than casting to int
                } else {
                    printf("Error! Modulo by zero.\n");
                    valid = 0;
                }
                break;
            case '^':
                result = pow(num1, num2);
                break;
            default:
                printf("Error! Invalid operator '%c'.\n", op);
                valid = 0;
        }

        if (valid) {
            printf("Result: %.2lf %c %.2lf = %.2lf\n", num1, op, num2, result);
            // Save to history
            if (historyCount < MAX_HISTORY) {
                history[historyCount++] = (HistoryEntry){num1, num2, op, result, 0};
            }
        }
    }

    return 0;
}
