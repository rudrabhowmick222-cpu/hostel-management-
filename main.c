#include "input_validation.h"
#include "auth_security.h"
#include "hostel_ops.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int choice;

    srand((unsigned int)time(NULL));

    while (1) {
        printf("\n====================================\n");
        printf("     HOSTEL MANAGEMENT SYSTEM       \n");
        printf("====================================\n");
        printf("1. Login\n");
        printf("2. Registration\n");
        printf("3. Export All Data to CSV\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) {
                printf("\nInput stream closed. Exiting.\n");
                break;
            }
            clearBuffer();
            printf("\n[WARNING] Invalid input! Enter 1-4.\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1:
                loginUser();
                break;
            case 2:
                registerUser();
                break;
            case 3:
                exportAllDataToCsv();
                break;
            case 4:
                printf("\nExiting the system. Goodbye!\n");
                exit(0);
            default:
                printf("\n[WARNING] Invalid choice! Select 1-4.\n");
        }
    }

    return 0;
}
