#include "dashboards.h"
#include "input_validation.h"
#include "profile_storage.h"
#include "hostel_ops.h"

#include <stdio.h>

void studentDashboard(const char *username) {
    int choice;
    while (1) {
        if (feof(stdin)) return;
        printf("\n====================================\n");
        printf("      STUDENT HOSTEL DASHBOARD      \n");
        printf("====================================\n");
        printf("1. View My Profile\n");
        printf("2. My Room & Seat Status\n");
        printf("3. Meal Management (Book / Check)\n");
        printf("4. Hostel Fee & Payment Status\n");
        printf("5. Submit Complaint / Maintenance\n");
        printf("6. View Hostel Notice Board\n");
        printf("7. Logout\n");
        printf("Enter your choice (1-7): ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) return;
            clearBuffer();
            printf("[WARNING] Invalid input! Enter 1-7.\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: showUserProfile(username, "Student"); break;
            case 2: viewStudentRoom(username); break;
            case 3: manageStudentMeals(username); break;
            case 4: viewStudentFeeStatus(username); break;
            case 5: submitComplaint(username); break;
            case 6: viewNotices(); break;
            case 7: printf("\nLogging out...\n"); return;
            default: printf("[WARNING] Invalid choice! Select 1-7.\n");
        }
    }
}

void hostelAdminDashboard(const char *username) {
    int choice;
    while (1) {
        if (feof(stdin)) return;
        printf("\n====================================\n");
        printf("    HOSTEL ADMIN DASHBOARD          \n");
        printf("====================================\n");
        printf("1. View My Profile\n");
        printf("2. Allocate Room to Student\n");
        printf("3. View All Room Allocations\n");
        printf("4. View Student Complaints\n");
        printf("5. Post Hostel Notice\n");
        printf("6. View Notice Board\n");
        printf("7. Export All Data to CSV\n");
        printf("8. Logout\n");
        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) return;
            clearBuffer();
            printf("[WARNING] Invalid input! Enter 1-8.\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: showUserProfile(username, "Hostel_Admin"); break;
            case 2: allocateRoom(); break;
            case 3: viewAllRooms(); break;
            case 4: viewAllComplaints(); break;
            case 5: postNotice(username); break;
            case 6: viewNotices(); break;
            case 7: exportAllDataToCsv(); break;
            case 8: printf("\nLogging out...\n"); return;
            default: printf("[WARNING] Invalid choice! Select 1-8.\n");
        }
    }
}

void adminManagementDashboard(const char *username, const char *role) {
    int choice;
    while (1) {
        if (feof(stdin)) return;
        printf("\n====================================\n");
        printf("   %s DASHBOARD\n", role);
        printf("====================================\n");
        printf("1. View My Profile\n");
        printf("2. View All Registered Users\n");
        printf("3. View All Room Allocations\n");
        printf("4. Update Student Fee Record\n");
        printf("5. View Student Complaints\n");
        printf("6. Post Hostel Notice\n");
        printf("7. Export All Data to CSV\n");
        printf("8. Logout\n");
        printf("Enter your choice (1-8): ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin)) return;
            clearBuffer();
            printf("[WARNING] Invalid input! Enter 1-8.\n");
            continue;
        }
        clearBuffer();

        switch (choice) {
            case 1: showUserProfile(username, role); break;
            case 2: viewAllUsers(); break;
            case 3: viewAllRooms(); break;
            case 4: updateFeeRecord(); break;
            case 5: viewAllComplaints(); break;
            case 6: postNotice(username); break;
            case 7: exportAllDataToCsv(); break;
            case 8: printf("\nLogging out...\n"); return;
            default: printf("[WARNING] Invalid choice! Select 1-8.\n");
        }
    }
}
