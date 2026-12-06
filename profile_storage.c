#include "profile_storage.h"
#include "input_validation.h"

#include <stdio.h>
#include <string.h>

int isCsvEmpty(const char *filename) {
    FILE *fp = fopen(filename, "r");
    int ch;
    if (fp == NULL) return 1;
    ch = fgetc(fp);
    fclose(fp);
    return (ch == EOF) ? 1 : 0;
}

void writeCsvField(FILE *fp, const char *text) {
    size_t i;
    fputc('"', fp);
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] == '"') fputc('"', fp);
        fputc(text[i], fp);
    }
    fputc('"', fp);
}

int appendCsvRow(const char *filename, const char *headerLine, const char **fields, int fieldCount) {
    int i;
    int needHeader = isCsvEmpty(filename);
    FILE *fp = fopen(filename, "a");
    if (fp == NULL) return 0;

    if (needHeader && headerLine != NULL) {
        fprintf(fp, "%s\n", headerLine);
    }

    for (i = 0; i < fieldCount; i++) {
        if (i > 0) fputc(',', fp);
        writeCsvField(fp, fields[i] != NULL ? fields[i] : "");
    }
    fputc('\n', fp);

    fclose(fp);
    return 1;
}

int saveRecordToCsv(const char *role,
                    const char *username,
                    const char *hiddenPassword,
                    const char *fullName,
                    const char *idOrStaff,
                    const char *deptOrHostel,
                    const char *email,
                    const char *phone,
                    const char *guardianInfo,
                    const char *address) {
    const char *header = "Role,Username,Password,Full Name,ID/Staff ID,Dept/Hostel/Designation,Email,Phone,Guardian,Address";
    const char *row[10] = {
        role, username, hiddenPassword, fullName, idOrStaff,
        deptOrHostel, email, phone, guardianInfo, address
    };
    return appendCsvRow(CSV_USERS_FILE, header, row, 10);
}

void showUserProfile(const char *username, const char *role) {
    char filename[30];
    char line[500];
    char fileUser[50];
    int foundProfile = 0;
    FILE *fp;

    if (strcmp(role, "Student") == 0) {
        strcpy(filename, "students.txt");
    } else if (strcmp(role, "Admin") == 0) {
        strcpy(filename, "admins.txt");
    } else if (strcmp(role, "Hostel_Admin") == 0) {
        strcpy(filename, "hostel_admins.txt");
    } else if (strcmp(role, "Management") == 0) {
        strcpy(filename, "management.txt");
    } else {
        return;
    }

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("\n[WARNING] Profile details not found!\n");
        return;
    }

    printf("\n============================================\n");
    printf("            YOUR PROFILE DETAILS            \n");
    printf("============================================\n");
    printf("Role           : %s\n", role);

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (sscanf(line, "Username: %49s", fileUser) == 1) {
            if (strcmp(fileUser, username) == 0) {
                char *token = strtok(line, "|");
                while (token != NULL) {
                    trimSpaces(token);
                    if (strlen(token) > 0) {
                        printf("%s\n", token);
                    }
                    token = strtok(NULL, "|");
                }
                foundProfile = 1;
                break;
            }
        }
    }

    if (!foundProfile) {
        printf("[WARNING] No matching profile record found for %s.\n", username);
    }

    printf("============================================\n");
    fclose(fp);
}
