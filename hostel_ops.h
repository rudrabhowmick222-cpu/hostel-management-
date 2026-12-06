#ifndef HOSTEL_OPS_H
#define HOSTEL_OPS_H

void allocateRoom(void);
void viewStudentRoom(const char *username);
void viewAllRooms(void);

void manageStudentMeals(const char *username);

void viewStudentFeeStatus(const char *username);
void updateFeeRecord(void);

void submitComplaint(const char *username);
void viewAllComplaints(void);

void postNotice(const char *username);
void viewNotices(void);

void viewAllUsers(void);
void exportAllDataToCsv(void);

#endif /* HOSTEL_OPS_H */
