#ifndef INPUT_VALIDATION_H
#define INPUT_VALIDATION_H

#include <stddef.h>

void clearBuffer(void);
void trimSpaces(char *str);
void readLine(char *buffer, int size);
int readPasswordMasked(const char *prompt, char *buffer, int size);

void readNonEmpty(const char *prompt, char *buffer, int size);
void readValidName(const char *prompt, char *buffer, int size);
void readValidPhone(const char *prompt, char *buffer, int size);

int isValidEmailFormat(const char *email);
int verifyEmail(char *email, int size);

#endif /* INPUT_VALIDATION_H */
