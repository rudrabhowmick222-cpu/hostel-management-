#include "hostel_ops.h"
#include "input_validation.h"
#include "auth_security.h"
#include "profile_storage.h"

#include <stdio.h>
#include <string.h>

void allocateRoom(void) {
    char targetUser[50], roomNo[20], seatNo[20];
    FILE *fp;

    printf("\n--- ALLOCATE ROOM TO STUDENT ---\n");
    readNonEmpty("Enter Student Username: ", targetUser, sizeof(targetUser));
    if (!isUsernameTaken(targetUser)) {
        printf("[WARNING] Username '%s' does not exist!\n", targetUser);
        return;
    }
    readNonEmpty("Enter Room Number (e.g., 302-B): ", roomNo, sizeof(roomNo));
    readNonEmpty("Enter Seat Number (e.g., Seat-2): ", seatNo, sizeof(seatNo));

    fp = fopen("rooms.txt", "a");
    if (fp == NULL) {
        printf("[WARNING] Could not open rooms.txt!\n");
        return;
    }
    fprintf(fp, "%s %s %s\n", targetUser, roomNo, seatNo);
    fclose(fp);

    {
        const char *row[4] = { targetUser, roomNo, seatNo, "Active" };
        appendCsvRow(CSV_ROOMS_FILE, "Student Username,Room No,Seat No,Status", row, 4);
    }

    printf("[SUCCESS] Room %s (%s) assigned to '%s'! (Saved to %s)\n",
           roomNo, seatNo, targetUser, CSV_ROOMS_FILE);
}

void viewStudentRoom(const char *username) {
    char fileUser[50], roomNo[20], seatNo[20];
    int found = 0;
    FILE *fp = fopen("rooms.txt", "r");

    printf("\n--- MY ROOM & SEAT STATUS ---\n");
    if (fp == NULL) {
        printf("Status: Not Allocated Yet (Contact Hostel Admin).\n");
        return;
    }

    while (fscanf(fp, "%49s %19s %19s", fileUser, roomNo, seatNo) == 3) {
        if (strcmp(fileUser, username) == 0) {
            printf("Assigned Room : %s\n", roomNo);
            printf("Assigned Seat : %s\n", seatNo);
            printf("Status        : Active\n");
            found = 1;
        }
    }
    fclose(fp);

    if (!found) {
        printf("Status: No room assigned to '%s' yet.\n", username);
    }
}

void viewAllRooms(void) {
    char fileUser[50], roomNo[20], seatNo[20];
    int count = 0;
    FILE *fp = fopen("rooms.txt", "r");

    printf("\n--- ALL ROOM ALLOCATIONS ---\n");
    if (fp == NULL) {
        printf("No room records found.\n");
        return;
    }
    printf("%-18s | %-12s | %-10s\n", "Student Username", "Room No", "Seat No");
    printf("----------------------------------------------\n");
    while (fscanf(fp, "%49s %19s %19s", fileUser, roomNo, seatNo) == 3) {
        printf("%-18s | %-12s | %-10s\n", fileUser, roomNo, seatNo);
        count++;
    }
    fclose(fp);
    if (count == 0) printf("No rooms allocated yet.\n");
}

void manageStudentMeals(const char *username) {
    int choice, mealsToAdd;
    char fileUser[50];
    int mealCount, totalMeals = 0;
    FILE *fp;

    printf("\n--- MEAL MANAGEMENT ---\n");
    printf("1. View My Total Booked Meals\n");
    printf("2. Book / Add Meals\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) {
        clearBuffer();
        printf("[WARNING] Invalid input!\n");
        return;
    }
    clearBuffer();

    if (choice == 1) {
        fp = fopen("meals.txt", "r");
        if (fp != NULL) {
            while (fscanf(fp, "%49s %d", fileUser, &mealCount) == 2) {
                if (strcmp(fileUser, username) == 0) {
                    totalMeals += mealCount;
                }
            }
            fclose(fp);
        }
        printf("Total Booked Meals for %s: %d meals (Est. Cost: %d BDT @ 60 BDT/meal)\n",
               username, totalMeals, totalMeals * 60);
    } else if (choice == 2) {
        printf("How many meals do you want to book? ");
        if (scanf("%d", &mealsToAdd) != 1 || mealsToAdd <= 0) {
            clearBuffer();
            printf("[WARNING] Enter a valid positive number!\n");
            return;
        }
        clearBuffer();

        fp = fopen("meals.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "%s %d\n", username, mealsToAdd);
            fclose(fp);

            {
                char mealsStr[20], costStr[20];
                const char *row[4];
                snprintf(mealsStr, sizeof(mealsStr), "%d", mealsToAdd);
                snprintf(costStr, sizeof(costStr), "%d", mealsToAdd * 60);
                row[0] = username;
                row[1] = mealsStr;
                row[2] = "60";
                row[3] = costStr;
                appendCsvRow(CSV_MEALS_FILE, "Student Username,Meals Booked,Rate (BDT),Estimated Cost (BDT)", row, 4);
            }

            printf("[SUCCESS] %d meal(s) booked successfully! (Saved to %s)\n",
                   mealsToAdd, CSV_MEALS_FILE);
        }
    } else {
        printf("[WARNING] Invalid option!\n");
    }
}

void viewStudentFeeStatus(const char *username) {
    char fileUser[50], month[30], status[20];
    int amount, found = 0;
    FILE *fp = fopen("fees.txt", "r");

    printf("\n--- HOSTEL FEE & PAYMENT STATUS ---\n");
    printf("Standard Monthly Seat Rent: 3500 BDT\n");
    printf("--------------------------------------------\n");
    if (fp != NULL) {
        while (fscanf(fp, "%49s %29s %d %19s", fileUser, month, &amount, status) == 4) {
            if (strcmp(fileUser, username) == 0) {
                printf("Month: %-12s | Amount: %d BDT | Status: %s\n", month, amount, status);
                found = 1;
            }
        }
        fclose(fp);
    }
    if (!found) {
        printf("No payment history recorded yet. Current Status: Due (3500 BDT).\n");
    }
}

void updateFeeRecord(void) {
    char targetUser[50], month[30], status[20];
    int amount;
    FILE *fp;

    printf("\n--- RECORD / UPDATE STUDENT FEE ---\n");
    readNonEmpty("Enter Student Username: ", targetUser, sizeof(targetUser));
    if (!isUsernameTaken(targetUser)) {
        printf("[WARNING] Username '%s' not found!\n", targetUser);
        return;
    }
    readNonEmpty("Enter Month (e.g., December-2026): ", month, sizeof(month));
    printf("Enter Amount (BDT): ");
    if (scanf("%d", &amount) != 1) {
        clearBuffer();
        printf("[WARNING] Invalid amount!\n");
        return;
    }
    clearBuffer();
    readNonEmpty("Enter Status (Paid / Unpaid): ", status, sizeof(status));

    fp = fopen("fees.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s %s %d %s\n", targetUser, month, amount, status);
        fclose(fp);

        {
            char amountStr[20];
            const char *row[4];
            snprintf(amountStr, sizeof(amountStr), "%d", amount);
            row[0] = targetUser;
            row[1] = month;
            row[2] = amountStr;
            row[3] = status;
            appendCsvRow(CSV_FEES_FILE, "Student Username,Month,Amount (BDT),Payment Status", row, 4);
        }

        printf("[SUCCESS] Fee record updated for %s! (Saved to %s)\n",
               targetUser, CSV_FEES_FILE);
    }
}

void submitComplaint(const char *username) {
    char issue[200];
    FILE *fp;

    printf("\n--- SUBMIT COMPLAINT / MAINTENANCE REQUEST ---\n");
    readNonEmpty("Describe your issue (e.g., Fan not working in Room 302): ", issue, sizeof(issue));

    fp = fopen("complaints.txt", "a");
    if (fp == NULL) {
        printf("[WARNING] Could not save complaint!\n");
        return;
    }
    fprintf(fp, "[By: %s] Issue: %s\n", username, issue);
    fclose(fp);

    {
        const char *row[3] = { username, issue, "Open" };
        appendCsvRow(CSV_COMPLAINTS_FILE, "Submitted By,Complaint / Issue,Status", row, 3);
    }

    printf("[SUCCESS] Your complaint has been submitted! (Saved to %s)\n", CSV_COMPLAINTS_FILE);
}

void viewAllComplaints(void) {
    char line[300];
    int count = 0;
    FILE *fp = fopen("complaints.txt", "r");

    printf("\n--- STUDENT COMPLAINTS & MAINTENANCE LOG ---\n");
    if (fp == NULL) {
        printf("No complaints found.\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%d. %s", ++count, line);
    }
    fclose(fp);
    if (count == 0) printf("No complaints submitted yet.\n");
}

void postNotice(const char *username) {
    char notice[250];
    FILE *fp;

    printf("\n--- POST HOSTEL NOTICE ---\n");
    readNonEmpty("Enter Notice Text: ", notice, sizeof(notice));

    fp = fopen("notices.txt", "a");
    if (fp == NULL) {
        printf("[WARNING] Could not save notice!\n");
        return;
    }
    fprintf(fp, "[Posted by %s]: %s\n", username, notice);
    fclose(fp);

    {
        const char *row[2] = { username, notice };
        appendCsvRow(CSV_NOTICES_FILE, "Posted By,Notice Text", row, 2);
    }

    printf("[SUCCESS] Notice published! (Saved to %s)\n", CSV_NOTICES_FILE);
}

void viewNotices(void) {
    char line[300];
    int count = 0;
    FILE *fp = fopen("notices.txt", "r");

    printf("\n============================================\n");
    printf("            HOSTEL NOTICE BOARD             \n");
    printf("============================================\n");
    if (fp == NULL) {
        printf("No notices published yet.\n");
        printf("============================================\n");
        return;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%d. %s", ++count, line);
    }
    fclose(fp);
    if (count == 0) printf("No notices available.\n");
    printf("============================================\n");
}

void viewAllUsers(void) {
    struct User u;
    int count = 0;
    FILE *fp = fopen("users.txt", "r");

    printf("\n--- ALL REGISTERED SYSTEM USERS ---\n");
    if (fp == NULL) {
        printf("No users found.\n");
        return;
    }
    printf("%-20s | %-15s\n", "Username", "Role");
    printf("--------------------------------------\n");
    while (fscanf(fp, "%49s %119s %29s", u.username, u.password, u.role) == 3) {
        printf("%-20s | %-15s\n", u.username, u.role);
        count++;
    }
    fclose(fp);
    printf("Total Users: %d\n", count);
}

// Re-exports all .txt data files into clean CSV spreadsheets on demand
void exportAllDataToCsv(void) {
    FILE *inFp, *outFp;
    char user[50], col2[50], col3[50], col4[30];
    char line[400];
    int num;

    // 1. Rooms -> rooms_records.csv
    inFp = fopen("rooms.txt", "r");
    if (inFp != NULL) {
        outFp = fopen(CSV_ROOMS_FILE, "w");
        if (outFp != NULL) {
            fprintf(outFp, "Student Username,Room No,Seat No,Status\n");
            while (fscanf(inFp, "%49s %19s %19s", user, col2, col3) == 3) {
                writeCsvField(outFp, user); fputc(',', outFp);
                writeCsvField(outFp, col2); fputc(',', outFp);
                writeCsvField(outFp, col3); fputc(',', outFp);
                writeCsvField(outFp, "Active"); fputc('\n', outFp);
            }
            fclose(outFp);
        }
        fclose(inFp);
    }

    // 2. Meals -> meals_records.csv
    inFp = fopen("meals.txt", "r");
    if (inFp != NULL) {
        outFp = fopen(CSV_MEALS_FILE, "w");
        if (outFp != NULL) {
            fprintf(outFp, "Student Username,Meals Booked,Rate (BDT),Estimated Cost (BDT)\n");
            while (fscanf(inFp, "%49s %d", user, &num) == 2) {
                char mealsStr[20], costStr[20];
                snprintf(mealsStr, sizeof(mealsStr), "%d", num);
                snprintf(costStr, sizeof(costStr), "%d", num * 60);
                writeCsvField(outFp, user); fputc(',', outFp);
                writeCsvField(outFp, mealsStr); fputc(',', outFp);
                writeCsvField(outFp, "60"); fputc(',', outFp);
                writeCsvField(outFp, costStr); fputc('\n', outFp);
            }
            fclose(outFp);
        }
        fclose(inFp);
    }

    // 3. Fees -> fees_records.csv
    inFp = fopen("fees.txt", "r");
    if (inFp != NULL) {
        outFp = fopen(CSV_FEES_FILE, "w");
        if (outFp != NULL) {
            fprintf(outFp, "Student Username,Month,Amount (BDT),Payment Status\n");
            while (fscanf(inFp, "%49s %29s %d %19s", user, col2, &num, col4) == 4) {
                char amtStr[20];
                snprintf(amtStr, sizeof(amtStr), "%d", num);
                writeCsvField(outFp, user); fputc(',', outFp);
                writeCsvField(outFp, col2); fputc(',', outFp);
                writeCsvField(outFp, amtStr); fputc(',', outFp);
                writeCsvField(outFp, col4); fputc('\n', outFp);
            }
            fclose(outFp);
        }
        fclose(inFp);
    }

    // 4. Complaints -> complaints_records.csv
    inFp = fopen("complaints.txt", "r");
    if (inFp != NULL) {
        outFp = fopen(CSV_COMPLAINTS_FILE, "w");
        if (outFp != NULL) {
            fprintf(outFp, "Submitted By,Complaint / Issue,Status\n");
            while (fgets(line, sizeof(line), inFp) != NULL) {
                char *endBracket = strstr(line, "] Issue: ");
                line[strcspn(line, "\r\n")] = '\0';
                if (strncmp(line, "[By: ", 5) == 0 && endBracket != NULL) {
                    *endBracket = '\0';
                    writeCsvField(outFp, line + 5); fputc(',', outFp);
                    writeCsvField(outFp, endBracket + 9); fputc(',', outFp);
                    writeCsvField(outFp, "Open"); fputc('\n', outFp);
                }
            }
            fclose(outFp);
        }
        fclose(inFp);
    }

    // 5. Notices -> notices_records.csv
    inFp = fopen("notices.txt", "r");
    if (inFp != NULL) {
        outFp = fopen(CSV_NOTICES_FILE, "w");
        if (outFp != NULL) {
            fprintf(outFp, "Posted By,Notice Text\n");
            while (fgets(line, sizeof(line), inFp) != NULL) {
                char *endBracket = strstr(line, "]: ");
                line[strcspn(line, "\r\n")] = '\0';
                if (strncmp(line, "[Posted by ", 11) == 0 && endBracket != NULL) {
                    *endBracket = '\0';
                    writeCsvField(outFp, line + 11); fputc(',', outFp);
                    writeCsvField(outFp, endBracket + 3); fputc('\n', outFp);
                }
            }
            fclose(outFp);
        }
        fclose(inFp);
    }

    printf("\n============================================\n");
    printf("       ALL DATA EXPORTED TO CSV FILES       \n");
    printf("============================================\n");
    printf("1. Users/Profiles : %s\n", CSV_USERS_FILE);
    printf("2. Room Records   : %s\n", CSV_ROOMS_FILE);
    printf("3. Meal Records   : %s\n", CSV_MEALS_FILE);
    printf("4. Fee Records    : %s\n", CSV_FEES_FILE);
    printf("5. Complaints     : %s\n", CSV_COMPLAINTS_FILE);
    printf("6. Notices        : %s\n", CSV_NOTICES_FILE);
    printf("============================================\n");
}
