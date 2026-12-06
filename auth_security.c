#include "auth_security.h"
#include "input_validation.h"
#include "profile_storage.h"
#include "dashboards.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void encryptToHex(const char *plain, char *hexOut, size_t outSize, unsigned char key) {
    size_t i;
    size_t pos = 0;

    if (outSize == 0) {
        return;
    }

    for (i = 0; plain[i] != '\0'; i++) {
        unsigned char enc = (unsigned char)plain[i] ^ key;
        if (pos + 3 <= outSize) {
            pos += (size_t)snprintf(hexOut + pos, outSize - pos, "%02x", enc);
        }
    }
    hexOut[pos < outSize ? pos : outSize - 1] = '\0';
}

int generateSixDigitOtp(void) {
    unsigned int r1 = (unsigned int)rand();
    unsigned int r2 = (unsigned int)rand();
    unsigned int combined = (r1 << 15) ^ r2;
    return 100000 + (int)(combined % 900000U);
}

void securityCheck(void) {
    int code;
    int userInput;

    while (1) {
        if (feof(stdin)) return;
        code = 10000 + (rand() % 90000);
        printf("\n--- SECURITY VERIFICATION ---\n");
        printf("Security Code: %d\n", code);
        printf("Enter the 5-digit security code to try again: ");

        if (scanf("%d", &userInput) != 1) {
            if (feof(stdin)) return;
            clearBuffer();
            printf("[WARNING] Invalid input! Enter numbers only.\n");
            continue;
        }
        clearBuffer();

        if (userInput == code) {
            printf("Verification Successful! Redirecting to Login...\n");
            break;
        } else {
            printf("[WARNING] Wrong security code! Generating a new code...\n");
        }
    }
}

int isUsernameTaken(const char *username) {
    struct User u;
    FILE *fp;

    fp = fopen("users.txt", "r");
    if (fp == NULL) {
        return 0;
    }
    while (fscanf(fp, "%49s %119s %29s", u.username, u.password, u.role) == 3) {
        if (strcmp(u.username, username) == 0) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

void registerUser(void) {
    struct User u;
    struct Student s;
    struct Admin a;
    struct HostelAdmin ha;
    struct Management m;
    char rawPass[50];
    char confirmPass[50];
    int roleChoice;
    FILE *fp;
    FILE *fpUser;

    printf("\n--- REGISTRATION ---\n");
    printf("Select your role:\n");
    printf("1. Student\n");
    printf("2. Admin\n");
    printf("3. Hostel Admin\n");
    printf("4. Management\n");
    printf("Enter choice (1-4): ");

    if (scanf("%d", &roleChoice) != 1) {
        if (!feof(stdin)) {
            clearBuffer();
            printf("\n[WARNING] Invalid input! Enter a number between 1 and 4.\n");
        }
        return;
    }
    clearBuffer();

    if (feof(stdin)) return;

    if (roleChoice < 1 || roleChoice > 4) {
        printf("\n[WARNING] Invalid role choice! Select 1, 2, 3, or 4.\n");
        return;
    }

    if (roleChoice == 1) {
        strcpy(u.role, "Student");
        printf("\n--- Enter Student Information ---\n");
        readValidName("Full Name: ", s.fullName, sizeof(s.fullName));
        readNonEmpty("Student ID: ", s.studentId, sizeof(s.studentId));
        readNonEmpty("Department: ", s.department, sizeof(s.department));
        if (!verifyEmail(s.email, sizeof(s.email))) return;
        readValidPhone("Phone Number (11 digits): ", s.phone, sizeof(s.phone));
        readValidName("Guardian Name: ", s.guardianName, sizeof(s.guardianName));
        readValidPhone("Guardian Phone Number (11 digits): ", s.guardianPhone, sizeof(s.guardianPhone));
        readNonEmpty("Permanent Address: ", s.address, sizeof(s.address));
    } else if (roleChoice == 2) {
        strcpy(u.role, "Admin");
        printf("\n--- Enter Admin Information ---\n");
        readValidName("Full Name: ", a.fullName, sizeof(a.fullName));
        readNonEmpty("Admin ID: ", a.adminId, sizeof(a.adminId));
        readNonEmpty("Designation: ", a.designation, sizeof(a.designation));
        if (!verifyEmail(a.email, sizeof(a.email))) return;
        readValidPhone("Phone Number (11 digits): ", a.phone, sizeof(a.phone));
    } else if (roleChoice == 3) {
        strcpy(u.role, "Hostel_Admin");
        printf("\n--- Enter Hostel Admin Information ---\n");
        readValidName("Full Name: ", ha.fullName, sizeof(ha.fullName));
        readNonEmpty("Staff ID: ", ha.staffId, sizeof(ha.staffId));
        readNonEmpty("Assigned Hostel/Block Name: ", ha.hostelName, sizeof(ha.hostelName));
        if (!verifyEmail(ha.email, sizeof(ha.email))) return;
        readValidPhone("Phone Number (11 digits): ", ha.phone, sizeof(ha.phone));
    } else if (roleChoice == 4) {
        strcpy(u.role, "Management");
        printf("\n--- Enter Management Information ---\n");
        readValidName("Full Name: ", m.fullName, sizeof(m.fullName));
        readNonEmpty("Employee ID: ", m.empId, sizeof(m.empId));
        readNonEmpty("Department: ", m.department, sizeof(m.department));
        if (!verifyEmail(m.email, sizeof(m.email))) return;
        readValidPhone("Phone Number (11 digits): ", m.phone, sizeof(m.phone));
    }

    if (feof(stdin)) return;

    printf("\n--- Set Your Login Credentials (Final Step) ---\n");
    while (1) {
        if (feof(stdin)) return;
        printf("Enter Username (min 3 chars, no spaces): ");
        readLine(u.username, sizeof(u.username));

        if (strlen(u.username) < 3) {
            if (feof(stdin)) return;
            printf("[WARNING] Username is too short! Must be at least 3 characters.\n");
        } else if (strchr(u.username, ' ') != NULL) {
            printf("[WARNING] Username cannot contain spaces!\n");
        } else if (isUsernameTaken(u.username)) {
            printf("[WARNING] This username is already taken! Choose another one.\n");
        } else {
            break;
        }
    }

    while (1) {
        if (feof(stdin)) return;
        if (!readPasswordMasked("Enter Password (min 4 chars, no spaces): ", rawPass, sizeof(rawPass))) {
            printf("[WARNING] Password input cancelled! Try again.\n");
            continue;
        }

        if (strlen(rawPass) < 4) {
            printf("[WARNING] Password is too weak! Must be at least 4 characters.\n");
            continue;
        }
        if (strchr(rawPass, ' ') != NULL) {
            printf("[WARNING] Password cannot contain spaces!\n");
            continue;
        }

        if (!readPasswordMasked("Confirm Password: ", confirmPass, sizeof(confirmPass))) {
            printf("[WARNING] Confirm password cancelled! Try again.\n");
            continue;
        }

        if (strcmp(rawPass, confirmPass) == 0) {
            encryptToHex(rawPass, u.password, sizeof(u.password), SECRET_KEY);
            break;
        } else {
            printf("[WARNING] Passwords do not match! Try again.\n");
        }
    }

    if (feof(stdin)) return;

    fp = NULL;
    if (roleChoice == 1) {
        char guardianCombined[140];
        strcpy(s.username, u.username);
        snprintf(guardianCombined, sizeof(guardianCombined), "%s (%s)", s.guardianName, s.guardianPhone);
        fp = fopen("students.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "Username: %s | Name: %s | ID: %s | Dept: %s | Email: %s | Phone: %s | Guardian: %s (%s) | Address: %s\n",
                    s.username, s.fullName, s.studentId, s.department, s.email, s.phone, s.guardianName, s.guardianPhone, s.address);
            fclose(fp);
        } else {
            printf("\n[WARNING] Error saving student profile!\n");
            return;
        }
        if (!saveRecordToCsv(u.role, s.username, u.password, s.fullName, s.studentId, s.department,
                             s.email, s.phone, guardianCombined, s.address)) {
            printf("\n[WARNING] Error saving to %s!\n", CSV_USERS_FILE);
        }
    } else if (roleChoice == 2) {
        strcpy(a.username, u.username);
        fp = fopen("admins.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "Username: %s | Name: %s | ID: %s | Designation: %s | Email: %s | Phone: %s\n",
                    a.username, a.fullName, a.adminId, a.designation, a.email, a.phone);
            fclose(fp);
        } else {
            printf("\n[WARNING] Error saving admin profile!\n");
            return;
        }
        if (!saveRecordToCsv(u.role, a.username, u.password, a.fullName, a.adminId, a.designation,
                             a.email, a.phone, "", "")) {
            printf("\n[WARNING] Error saving to %s!\n", CSV_USERS_FILE);
        }
    } else if (roleChoice == 3) {
        strcpy(ha.username, u.username);
        fp = fopen("hostel_admins.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "Username: %s | Name: %s | Staff ID: %s | Hostel: %s | Email: %s | Phone: %s\n",
                    ha.username, ha.fullName, ha.staffId, ha.hostelName, ha.email, ha.phone);
            fclose(fp);
        } else {
            printf("\n[WARNING] Error saving hostel admin profile!\n");
            return;
        }
        if (!saveRecordToCsv(u.role, ha.username, u.password, ha.fullName, ha.staffId, ha.hostelName,
                             ha.email, ha.phone, "", "")) {
            printf("\n[WARNING] Error saving to %s!\n", CSV_USERS_FILE);
        }
    } else if (roleChoice == 4) {
        strcpy(m.username, u.username);
        fp = fopen("management.txt", "a");
        if (fp != NULL) {
            fprintf(fp, "Username: %s | Name: %s | Emp ID: %s | Dept: %s | Email: %s | Phone: %s\n",
                    m.username, m.fullName, m.empId, m.department, m.email, m.phone);
            fclose(fp);
        } else {
            printf("\n[WARNING] Error saving management profile!\n");
            return;
        }
        if (!saveRecordToCsv(u.role, m.username, u.password, m.fullName, m.empId, m.department,
                             m.email, m.phone, "", "")) {
            printf("\n[WARNING] Error saving to %s!\n", CSV_USERS_FILE);
        }
    }

    fpUser = fopen("users.txt", "a");
    if (fpUser == NULL) {
        printf("\n[WARNING] Error saving login credentials!\n");
        return;
    }
    fprintf(fpUser, "%s %s %s\n", u.username, u.password, u.role);
    fclose(fpUser);

    printf("\n============================================\n");
    printf("      REGISTRATION SUCCESSFUL! PROFILE      \n");
    printf("============================================\n");
    printf("Role           : %s\n", u.role);
    printf("Username       : %s\n", u.username);

    if (roleChoice == 1) {
        printf("Full Name      : %s\n", s.fullName);
        printf("Student ID     : %s\n", s.studentId);
        printf("Department     : %s\n", s.department);
        printf("Email          : %s (Verified)\n", s.email);
        printf("Phone Number   : %s\n", s.phone);
        printf("Guardian Name  : %s\n", s.guardianName);
        printf("Guardian Phone : %s\n", s.guardianPhone);
        printf("Address        : %s\n", s.address);
    } else if (roleChoice == 2) {
        printf("Full Name      : %s\n", a.fullName);
        printf("Admin ID       : %s\n", a.adminId);
        printf("Designation    : %s\n", a.designation);
        printf("Email          : %s (Verified)\n", a.email);
        printf("Phone Number   : %s\n", a.phone);
    } else if (roleChoice == 3) {
        printf("Full Name      : %s\n", ha.fullName);
        printf("Staff ID       : %s\n", ha.staffId);
        printf("Assigned Hostel: %s\n", ha.hostelName);
        printf("Email          : %s (Verified)\n", ha.email);
        printf("Phone Number   : %s\n", ha.phone);
    } else if (roleChoice == 4) {
        printf("Full Name      : %s\n", m.fullName);
        printf("Employee ID    : %s\n", m.empId);
        printf("Department     : %s\n", m.department);
        printf("Email          : %s (Verified)\n", m.email);
        printf("Phone Number   : %s\n", m.phone);
    }
    printf("============================================\n");
    printf("[CSV SAVED] User data backed up to %s\n", CSV_USERS_FILE);
    printf("You can now login using your Username and Password.\n");
}

void loginUser(void) {
    struct User u;
    char inputUser[50], inputPass[50], encInputPass[120];
    int found;
    FILE *fp;

    while (1) {
        if (feof(stdin)) return;
        found = 0;
        fp = fopen("users.txt", "r");
        if (fp == NULL) {
            printf("\n[WARNING] No users registered yet! Please register first.\n");
            return;
        }

        printf("\n--- LOGIN ---\n");
        printf("Enter Username: ");
        readLine(inputUser, sizeof(inputUser));

        if (!readPasswordMasked("Enter Password: ", inputPass, sizeof(inputPass))) {
            printf("[WARNING] Password input cancelled! Try again.\n");
            continue;
        }

        encryptToHex(inputPass, encInputPass, sizeof(encInputPass), SECRET_KEY);

        while (fscanf(fp, "%49s %119s %29s", u.username, u.password, u.role) == 3) {
            if (strcmp(inputUser, u.username) == 0 && strcmp(encInputPass, u.password) == 0) {
                found = 1;
                break;
            }
        }
        fclose(fp);

        if (found == 1) {
            printf("\nLogin Successful!\n");
            printf("Welcome, %s! [Role: %s]\n", u.username, u.role);
            showUserProfile(u.username, u.role);

            if (strcmp(u.role, "Student") == 0) {
                studentDashboard(u.username);
            } else if (strcmp(u.role, "Hostel_Admin") == 0) {
                hostelAdminDashboard(u.username);
            } else if (strcmp(u.role, "Admin") == 0 || strcmp(u.role, "Management") == 0) {
                adminManagementDashboard(u.username, u.role);
            }
            break;
        } else {
            printf("\n[WARNING] Invalid Username or Password!\n");
            securityCheck();
        }
    }
}
