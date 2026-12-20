#ifndef AUTH_SECURITY_H
#define AUTH_SECURITY_H

#include <stddef.h>


#define SECRET_KEY 0x5A
//
struct User {
    char username[50];
    char password[120];
    char role[30];
};

void encryptToHex(const char *plain, char *hexOut, size_t outSize, unsigned char key);
int generateSixDigitOtp(void);
void securityCheck(void);
int isUsernameTaken(const char *username);

void registerUser(void);
void loginUser(void);

#endif /* AUTH_SECURITY_H */
