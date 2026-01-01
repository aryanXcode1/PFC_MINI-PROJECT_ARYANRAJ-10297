#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to hold User Data
typedef struct {
    char name[50];
    int pin;
    float balance;
} User;

// Function Prototypes
void deposit(User *u);
void withdraw(User *u);
void checkBalance(User u);
void saveToFile(User u);
void loadFromFile(User *u);
void logTransaction(char *type, float amt);

int main() {
    User currentUser = {"Student User", 0, 0.0};
    int enteredPin, attempts = 0;
    int choice;

    loadFromFile(&currentUser); // Load last saved balance

    printf("==========================================\n");
    printf("     WELCOME TO THE TECH-RESERVE ATM      \n");
    printf("==========================================\n");

    // Login Logic
    while (attempts < 3) {
        printf("\nEnter 4-digit PIN: ");
        scanf("%d", &enteredPin);

        if (enteredPin == currentUser.pin) {
            printf("\nLogin Successful! Welcome, %s.\n", currentUser.name);
            break;
        } else {
            attempts++;
            printf("Incorrect PIN. Attempts remaining: %d\n", 3 - attempts);
        }
        if (attempts == 3) {
            printf("Account Locked. Please contact the bank.\n");
            return 0;
        }
    }

    // Main Menu Loop
    do {
        printf("\n------- ATM DASHBOARD -------\n");
        printf("1. Check Balance\n");
        printf("2. Deposit Cash\n");
        printf("3. Withdraw Cash\n");
        printf("4. View Transaction Log\n");
        printf("5. Exit\n");
        printf("-----------------------------\n");
        printf("Select Option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: checkBalance(currentUser); break;
            case 2: deposit(&currentUser); break;
            case 3: withdraw(&currentUser); break;
            case 4: 
                printf("\n--- Recent Transactions ---\n");
                char c;
                FILE *fptr = fopen("log.txt", "r");
                if (fptr) {
                    while ((c = fgetc(fptr)) != EOF) printf("%c", c);
                    fclose(fptr);
                } else printf("No logs found.\n");
                break;
            case 5: 
                saveToFile(currentUser);
                printf("Data Saved. Thank you for using our service!\n");
                break;
            default: printf("Invalid Selection.\n");
        }
    } while (choice != 5);

    return 0;
}

// --- Logic Modules ---

void deposit(User *u) {
    float amt;
    printf("Enter deposit amount: $");
    scanf("%f", &amt);
    if (amt > 0) {
        u->balance += amt;
        printf("Successfully deposited $%.2f\n", amt);
        logTransaction("DEPOSIT", amt);
    } else printf("Invalid amount.\n");
}

void withdraw(User *u) {
    float amt;
    printf("Enter withdrawal amount: $");
    scanf("%f", &amt);
    if (amt > u->balance) {
        printf("Error: Insufficient Funds!\n");
    } else if (amt <= 0) {
        printf("Error: Invalid Amount.\n");
    } else {
        u->balance -= amt;
        printf("Processing... Please collect $%.2f\n", amt);
        logTransaction("WITHDRAW", amt);
    }
}

void checkBalance(User u) {
    printf("\n>>> Current Available Balance: $%.2f\n", u.balance);
}

void logTransaction(char *type, float amt) {
    FILE *fptr = fopen("log.txt", "a");
    time_t now = time(NULL);
    fprintf(fptr, "%s: $%.2f | Date: %s", type, amt, ctime(&now));
    fclose(fptr);
}

void saveToFile(User u) {
    FILE *fptr = fopen("user_data.dat", "wb");
    if (fptr != NULL) {
        fwrite(&u, sizeof(User), 1, fptr);
        fclose(fptr);
    }
}

void loadFromFile(User *u) {
    FILE *fptr = fopen("user_data.dat", "rb");
    if (fptr == NULL) {
        // Default data if file doesn't exist
        strcpy(u->name, "B.Tech Student");
        u->pin = 1234;
        u->balance = 1000.0;
    } else {
        fread(u, sizeof(User), 1, fptr);
        fclose(fptr);
    }
}
