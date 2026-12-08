#include <stdio.h>

void ohms_law(void) {
    int choice;
    double v, i, r;

    printf("\n--- Ohm's Law ---\n");
    printf("1. Find Voltage (V = I * R)\n");
    printf("2. Find Current (I = V / R)\n");
    printf("3. Find Resistance (R = V / I)\n");
    printf("Choose: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Enter Current (A) and Resistance (Ohms): ");
        scanf("%lf %lf", &i, &r);
        printf("Voltage = %.4f V\n", i * r);
    } else if (choice == 2) {
        printf("Enter Voltage (V) and Resistance (Ohms): ");
        scanf("%lf %lf", &v, &r);
        if (r == 0.0) {
            printf("Error: Resistance cannot be zero.\n");
        } else {
            printf("Current = %.4f A\n", v / r);
        }
    } else if (choice == 3) {
        printf("Enter Voltage (V) and Current (A): ");
        scanf("%lf %lf", &v, &i);
        if (i == 0.0) {
            printf("Error: Current cannot be zero.\n");
        } else {
            printf("Resistance = %.4f Ohms\n", v / i);
        }
    } else {
        printf("Invalid selection.\n");
    }
}

void dc_power(void) {
    double v, i;
    printf("\n--- DC Power ---\n");
    printf("Enter Voltage (V) and Current (A): ");
    scanf("%lf %lf", &v, &i);
    printf("Power = %.4f W\n", v * i);
}

void two_resistors(void) {
    double r1, r2;
    printf("\n--- Two Resistors ---\n");
    printf("Enter R1 and R2 (Ohms): ");
    scanf("%lf %lf", &r1, &r2);

    printf("Series Total = %.4f Ohms\n", r1 + r2);
    if ((r1 + r2) == 0.0) {
        printf("Parallel Total = Undefined\n");
    } else {
        printf("Parallel Total = %.4f Ohms\n", (r1 * r2) / (r1 + r2));
    }
}

void rc_time_constant(void) {
    double r, c_micro;
    printf("\n--- RC Time Constant ---\n");
    printf("Enter Resistance (Ohms) and Capacitance (uF): ");
    scanf("%lf %lf", &r, &c_micro);

    double tau = r * (c_micro * 1e-6);
    printf("Time Constant (tau) = %.6f s (%.3f ms)\n", tau, tau * 1000.0);
}

int main(void) {
    int option;

    do {
        printf("\n=== Electrical Engineering Calculator ===\n");
        printf("1. Ohm's Law\n");
        printf("2. DC Power\n");
        printf("3. Series & Parallel Resistors (2 resistors)\n");
        printf("4. RC Time Constant\n");
        printf("0. Exit\n");
        printf("Enter option: ");
        scanf("%d", &option);

        switch (option) {
            case 1:
                ohms_law();
                break;
            case 2:
                dc_power();
                break;
            case 3:
                two_resistors();
                break;
            case 4:
                rc_time_constant();
                break;
            case 0:
                printf("Exiting.\n");
                break;
            default:
                printf("Invalid option.\n");
        }
    } while (option != 0);

    return 0;
}
