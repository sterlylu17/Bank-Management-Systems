#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "bank_records.txt"

struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

void createAccount();
void viewAllAccounts();
void searchAccount();
void depositMoney();
void withdrawMoney();
void deleteAccount();

int main() {
    int choice;

    while (1) {
        printf("\n===== BANK MANAGEMENT SYSTEM =====\n");
        printf("1. Create Account\n");
        printf("2. View All Accounts\n");
        printf("3. Search Account\n");
        printf("4. Deposit Money\n");
        printf("5. Withdraw Money\n");
        printf("6. Delete Account\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: viewAllAccounts(); break;
            case 3: searchAccount(); break;
            case 4: depositMoney(); break;
            case 5: withdrawMoney(); break;
            case 6: deleteAccount(); break;
            case 7:
                printf("\nThank you for using the Bank Management System!\n");
                exit(0);
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }
    return 0;
}

void createAccount() {
    FILE *fp = fopen(FILE_NAME, "a");
    struct Account acc;

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &acc.accountNumber);
    printf("Enter name: ");
    scanf("%s", acc.name);
    printf("Enter initial balance: ");
    scanf("%f", &acc.balance);

    fprintf(fp, "%d %s %.2f\n", acc.accountNumber, acc.name, acc.balance);
    fclose(fp);

    printf("\n Account created successfully!\n");
}

void viewAllAccounts() {
    FILE *fp = fopen(FILE_NAME, "r");
    struct Account acc;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nAccount Number\tName\tBalance\n");
    printf("------------------------------------\n");
    while (fscanf(fp, "%d %s %f", &acc.accountNumber, acc.name, &acc.balance) != EOF) {
        printf("%d\t\t%s\t%.2f\n", acc.accountNumber, acc.name, acc.balance);
    }
    fclose(fp);
}

void searchAccount() {
    FILE *fp = fopen(FILE_NAME, "r");
    struct Account acc;
    int accNo, found = 0;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter account number to search: ");
    scanf("%d", &accNo);

    while (fscanf(fp, "%d %s %f", &acc.accountNumber, acc.name, &acc.balance) != EOF) {
        if (acc.accountNumber == accNo) {
            printf("\nAccount found!\n");
            printf("Account Number: %d\nName: %s\nBalance: %.2f\n", acc.accountNumber, acc.name, acc.balance);
            found = 1;
            break;
        }
    }

    if (!found) printf("\n Account not found!\n");
    fclose(fp);
}

void depositMoney() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Account acc;
    int accNo, found = 0;
    float amount;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &accNo);
    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    while (fscanf(fp, "%d %s %f", &acc.accountNumber, acc.name, &acc.balance) != EOF) {
        if (acc.accountNumber == accNo) {
            acc.balance += amount;
            found = 1;
            printf("\n Amount deposited successfully! New Balance: %.2f\n", acc.balance);
        }
        fprintf(temp, "%d %s %.2f\n", acc.accountNumber, acc.name, acc.balance);
    }

    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (!found) printf("\n Account not found!\n");
}

void withdrawMoney() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Account acc;
    int accNo, found = 0;
    float amount;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &accNo);
    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    while (fscanf(fp, "%d %s %f", &acc.accountNumber, acc.name, &acc.balance) != EOF) {
        if (acc.accountNumber == accNo) {
            if (acc.balance >= amount) {
                acc.balance -= amount;
                printf("\n Withdrawal successful! New Balance: %.2f\n", acc.balance);
            } else {
                printf("\n Insufficient balance!\n");
            }
            found = 1;
        }
        fprintf(temp, "%d %s %.2f\n", acc.accountNumber, acc.name, acc.balance);
    }

    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (!found) printf("\n Account not found!\n");
}

void deleteAccount() {
    FILE *fp = fopen(FILE_NAME, "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Account acc;
    int accNo, found = 0;

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\nEnter account number to delete: ");
    scanf("%d", &accNo);

    while (fscanf(fp, "%d %s %f", &acc.accountNumber, acc.name, &acc.balance) != EOF) {
        if (acc.accountNumber != accNo) {
            fprintf(temp, "%d %s %.2f\n", acc.accountNumber, acc.name, acc.balance);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove(FILE_NAME);
    rename("temp.txt", FILE_NAME);

    if (found)
        printf("\n Account deleted successfully!\n");
    else
        printf("\n Account not found!\n");
}
