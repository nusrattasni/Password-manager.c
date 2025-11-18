#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100
#define USER_SIZE 50
#define PASS_SIZE 50

struct Credential {
    char username[USER_SIZE];
    char password[PASS_SIZE];
};


void clearBuffer();
void inputString(char *str, int size);
void encrypt(char *str);
void decrypt(char *str);
void addCredential();
void viewAll();
void searchCredential();

int main() {
    int choice;

    while (1) {
        printf("\n===== PASSWORD MANAGER =====\n");
        printf("1. Add Credential\n");
        printf("2. View All Credentials\n");
        printf("3. Search Credential\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            clearBuffer();
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: addCredential(); break;
            case 2: viewAll(); break;
            case 3: searchCredential(); break;
            case 4: return 0;
            default: printf("Invalid choice!\n");
        }
    }
}



void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void inputString(char *str, int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}


void encrypt(char *str) {
    while (*str) {
        *str = *str + 3;
        str++;
    }
}

void decrypt(char *str) {
    while (*str) {
        *str = *str - 3;
        str++;
    }
}

void addCredential() {
    FILE *fp = fopen("passwords.txt", "a");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    struct Credential c;

    printf("Enter Username: ");
    inputString(c.username, USER_SIZE);

    printf("Enter Password: ");
    inputString(c.password, PASS_SIZE);

    encrypt(c.username);
    encrypt(c.password);

    fprintf(fp, "%s %s\n", c.username, c.password);
    fclose(fp);

    printf("Credential saved (encrypted)!\n");
}

void viewAll() {
    FILE *fp = fopen("passwords.txt", "r");
    if (!fp) {
        printf("No stored credentials!\n");
        return;
    }

    struct Credential c;

    printf("\n===== SAVED CREDENTIALS =====\n");

    while (fscanf(fp, "%s %s", c.username, c.password) == 2) {
        decrypt(c.username);
        decrypt(c.password);

        printf("Username: %s\n", c.username);
        printf("Password: %s\n", c.password);
        printf("------------------------\n");
    }

    fclose(fp);
}

void searchCredential() {
    FILE *fp = fopen("passwords.txt", "r");
    if (!fp) {
        printf("No stored credentials!\n");
        return;
    }

    char query[USER_SIZE];
    struct Credential c;
    int found = 0;

    printf("Enter username to search: ");
    inputString(query, USER_SIZE);

    while (fscanf(fp, "%s %s", c.username, c.password) == 2) {
        decrypt(c.username);
        decrypt(c.password);

        if (strcmp(c.username, query) == 0) {
            printf("\nMATCH FOUND!\n");
            printf("Username: %s\n", c.username);
            printf("Password: %s\n", c.password);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("No credentials found for '%s'\n", query);
    }

    fclose(fp);
}
