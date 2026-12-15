#include <stdio.h>

int main() {
    int a, b, c;

    // Input three numbers
    printf("Enter three integers (a, b, c): ");
    scanf("%d %d %d", &a, &b, &c);

    
    printf("\n--- Arithmetic Operations (on a and b) ---\n");
    printf("Addition (a + b)       : %d\n", a + b);
    printf("Subtraction (a - b)    : %d\n", a - b);
    printf("Multiplication (a * b) : %d\n", a * b);
     printf("Multiplication (a * b) : %d\n", a * b);

    if (b != 0) {
        printf("Integer Division (a / b) : %d\n", a / b);
        printf("Float Division (a / b)   : %.2f\n", (float)a / b);
        printf("Modulus/Remainder (a %% b): %d\n", a % b);
    } else {
        printf("Division and Modulus by zero are undefined.\n");
    }

    // 2. Increment and Decrement Operators
    printf("\n--- Increment & Decrement ---\n");
    printf("Pre-increment (++a) : %d\n", ++a);
    printf("Pre-decrement (--b) : %d\n", --b);

    // 3. Finding the Biggest (Largest) of the Three Numbers
    printf("\n--- Biggest Number Check ---\n");
    if (a >= b && a >= c) {
        printf("Biggest number is: %d\n", a);
    } else if (b >= a && b >= c) {
        printf("Biggest number is: %d\n", b);
    } else {
        printf("Biggest number is: %d\n", c);
    }

    return 0;
}

