#ifndef PROFILE_STORAGE_H
#define PROFILE_STORAGE_H

#include <stdio.h>

#define CSV_USERS_FILE      "hostel_records.csv"
#define CSV_ROOMS_FILE      "rooms_records.csv"
#define CSV_MEALS_FILE      "meals_records.csv"
#define CSV_FEES_FILE       "fees_records.csv"
#define CSV_COMPLAINTS_FILE "complaints_records.csv"
#define CSV_NOTICES_FILE    "notices_records.csv"

struct Student {
    char username[50];
    char fullName[100];
    char studentId[30];
    char department[50];
    char email[100];
    char phone[20];
    char guardianName[100];
    char guardianPhone[20];
    char address[150];
};

struct Admin {
    char username[50];
    char fullName[100];
    char adminId[30];
    char email[100];
    char phone[20];
    char designation[50];
};

struct HostelAdmin {
    char username[50];
    char fullName[100];
    char staffId[30];
    char email[100];
    char phone[20];
    char hostelName[50];
};

struct Management {
    char username[50];
    char fullName[100];
    char empId[30];
    char email[100];
    char phone[20];
    char department[50];
};

int isCsvEmpty(const char *filename);
void writeCsvField(FILE *fp, const char *text);
int appendCsvRow(const char *filename, const char *headerLine, const char **fields, int fieldCount);

int saveRecordToCsv(const char *role,
                    const char *username,
                    const char *hiddenPassword,
                    const char *fullName,
                    const char *idOrStaff,
                    const char *deptOrHostel,
                    const char *email,
                    const char *phone,
                    const char *guardianInfo,
                    const char *address);

void showUserProfile(const char *username, const char *role);

#endif /* PROFILE_STORAGE_H */
