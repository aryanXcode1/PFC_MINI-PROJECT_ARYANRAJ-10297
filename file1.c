/******************************************************************************
 * Project Title:  ATM Withdrawal Simulation
 * Name: [ARYAN RAJ]
 * Semester: 1st Semester (B.Tech CSE)
 * Tech stack: VS Code, C, GitHub
 * Logic: Nested If-Else, Switch-Case, While Loops
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>

int main() {
    // Variable Declarations
    float balance = 10000.50; // Initial Balance
    float amount;
    int choice;
    int enteredPin;
    int secretPin = 1234; // Default PIN
    int pinAttempts = 0;
    int transactionCount = 0;

    printf("==========================================\n");
    printf("     WELCOME TO THE TECH-BANK ATM        \n");
    printf("==========================================\n");

    // PIN Security Simulation
    while (pinAttempts < 3) {
        printf("\nPlease enter your 4-digit PIN: ");
        scanf("%d", &enteredPin);

        if (enteredPin == secretPin) {
            printf("Access Granted!\n");
            break;
        } else {
            pinAttempts++;
            printf("Incorrect PIN. Attempts remaining: %d\n", 3 - pinAttempts);
        }

        if (pinAttempts == 3) {
            printf("\nToo many failed attempts. Card Blocked!\n");
            return 0; // Exit program
        }
    }

    // Main ATM Menu Loop
    while (1) {
        printf("\n---------- ATM MAIN MENU ----------\n");
        printf("1. Check Balance\n");
        printf("2. Withdraw Cash\n");
        printf("3. Deposit Cash\n");
        printf("4. Exit\n");
        printf("-----------------------------------\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Balance Inquiry
                printf("\n>>> Your Current Balance is: $%.2f\n", balance);
                break;

            case 2:
                // Withdrawal Logic with Nested If
                printf("\nEnter amount to withdraw: ");
                scanf("%f", &amount);

                // Logic Requirement 1: Check if amount is positive
                if (amount > 0) {
                    
                    // Logic Requirement 2: Nested If for balance check
                    if (amount <= balance) {
                        balance -= amount;
                        transactionCount++;
                        printf("\n[SUCCESS] $%.2f withdrawn successfully.\n", amount);
                        printf("[NEW BALANCE] $%.2f\n", balance);
                    } 
                    else {
                        printf("\n[ERROR] Insufficient Funds! You only have $%.2f\n", balance);
                    }
                } 
                else {
                    printf("\n[ERROR] Invalid Amount. Please enter a positive value.\n");
                }
                break;

            case 3:
                // Deposit Logic
                printf("\nEnter amount to deposit: ");
                scanf("%f", &amount);
                if (amount > 0) {
                    balance += amount;
                    printf("\n[SUCCESS] $%.2f deposited.\n", amount);
                    printf("[NEW BALANCE] $%.2f\n", balance);
                } else {
                    printf("\n[ERROR] Invalid deposit amount.\n");
                }
                break;

            case 4:
                // Exit and Summary
                printf("\n==========================================\n");
                printf("   Thank you for using Tech-Bank ATM!    \n");
                printf("   Total Transactions Today: %d         \n", transactionCount);
                printf("==========================================\n");
                exit(0);

            default:
                printf("\n[INVALID] Please choose a valid menu option.\n");
        }
    }

    return 0;
}

