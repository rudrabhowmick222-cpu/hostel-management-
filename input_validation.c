#include "input_validation.h"
#include "auth_security.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

void clearBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void trimSpaces(char *str) {
    int start = 0;
    int len = (int)strlen(str);

    while (start < len && (str[start] == ' ' || str[start] == '\t' || str[start] == '\r' || str[start] == '\n')) {
        start++;
    }
    if (start > 0) {
        memmove(str, str + start, strlen(str + start) + 1);
    }

    len = (int)strlen(str);
    while (len > 0 && (str[len - 1] == ' ' || str[len - 1] == '\t' || str[len - 1] == '\r' || str[len - 1] == '\n')) {
        str[len - 1] = '\0';
        len--;
    }
}

void readLine(char *buffer, int size) {
    if (size <= 0) {
        return;
    }
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        trimSpaces(buffer);
    } else {
        buffer[0] = '\0';
    }
}

#ifndef _WIN32
static int getchUnix(void) {
    struct termios oldt, newt;
    int ch;

    if (tcgetattr(STDIN_FILENO, &oldt) != 0) {
        return getchar();
    }
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#endif

int readPasswordMasked(const char *prompt, char *buffer, int size) {
    int idx = 0;
    int ch;

    if (size <= 0) {
        return 0;
    }

    printf("%s", prompt);
    fflush(stdout);

    while (1) {
#ifdef _WIN32
        ch = _getch();
        if (ch == 0 || ch == 0xE0) {
            (void)_getch();
            continue;
        }
#else
        ch = getchUnix();
        if (ch == EOF) {
            buffer[0] = '\0';
            printf("\n");
            return 0;
        }
#endif

        if (ch == '\r' || ch == '\n') {
            printf("\n");
            break;
        } else if (ch == 8 || ch == 127) {
            if (idx > 0) {
                idx--;
                printf("\b \b");
                fflush(stdout);
            }
        } else if (ch == 3) {
            buffer[0] = '\0';
            printf("\n");
            return 0;
        } else if (ch >= 32 && ch <= 126 && idx < size - 1) {
            buffer[idx++] = (char)ch;
            printf("*");
            fflush(stdout);
        }
    }

    buffer[idx] = '\0';
    return 1;
}

void readNonEmpty(const char *prompt, char *buffer, int size) {
    while (1) {
        if (feof(stdin)) {
            if (size > 0) buffer[0] = '\0';
            return;
        }
        printf("%s", prompt);
        readLine(buffer, size);
        if (strlen(buffer) == 0) {
            if (feof(stdin)) return;
            printf("[WARNING] This field cannot be empty! Please enter a value.\n");
        } else {
            break;
        }
    }
}

void readValidName(const char *prompt, char *buffer, int size) {
    int i, valid;
    while (1) {
        if (feof(stdin)) {
            if (size > 0) buffer[0] = '\0';
            return;
        }
        printf("%s", prompt);
        readLine(buffer, size);

        if (strlen(buffer) == 0) {
            if (feof(stdin)) return;
            printf("[WARNING] Name cannot be empty! Please try again.\n");
            continue;
        }

        valid = 1;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (!isalpha((unsigned char)buffer[i]) && buffer[i] != ' ' && buffer[i] != '.' && buffer[i] != '-') {
                valid = 0;
                break;
            }
        }

        if (valid) {
            break;
        } else {
            printf("[WARNING] Invalid name! Use letters only.\n");
        }
    }
}

void readValidPhone(const char *prompt, char *buffer, int size) {
    int i, valid;
    while (1) {
        if (feof(stdin)) {
            if (size > 0) buffer[0] = '\0';
            return;
        }
        printf("%s", prompt);
        readLine(buffer, size);

        if (strlen(buffer) != 11) {
            if (feof(stdin)) return;
            printf("[WARNING] Invalid phone number! Must be 11 digits.\n");
            continue;
        }

        valid = 1;
        for (i = 0; buffer[i] != '\0'; i++) {
            if (!isdigit((unsigned char)buffer[i])) {
                valid = 0;
                break;
            }
        }

        if (valid) {
            break;
        } else {
            printf("[WARNING] Invalid phone number! Enter digits only.\n");
        }
    }
}

int isValidEmailFormat(const char *email) {
    const char *atPtr = strchr(email, '@');
    const char *dotPtr;

    if (atPtr == NULL || atPtr == email) {
        return 0;
    }
    if (strchr(atPtr + 1, '@') != NULL) {
        return 0;
    }
    dotPtr = strchr(atPtr + 1, '.');
    if (dotPtr == NULL || dotPtr == atPtr + 1 || *(dotPtr + 1) == '\0') {
        return 0;
    }
    return 1;
}

int verifyEmail(char *email, int size) {
    int otp;
    int enteredOtp;
    FILE *fpMail;

    while (1) {
        if (feof(stdin)) return 0;
        printf("Email: ");
        readLine(email, size);

        if (strlen(email) == 0) {
            if (feof(stdin)) return 0;
            printf("[WARNING] Email cannot be empty!\n");
        } else if (strchr(email, ' ') != NULL) {
            printf("[WARNING] Email cannot contain spaces!\n");
        } else if (!isValidEmailFormat(email)) {
            printf("[WARNING] Invalid email format! Example: name@gmail.com\n");
        } else {
            break;
        }
    }

    while (1) {
        if (feof(stdin)) return 0;
        otp = generateSixDigitOtp();

        fpMail = fopen("inbox.txt", "w");
        if (fpMail != NULL) {
            fprintf(fpMail, "To: %s\nSubject: Verification Code\nOTP: %d\n", email, otp);
            fclose(fpMail);
        } else {
            printf("[WARNING] Could not write to inbox.txt, using console OTP.\n");
        }

        printf("\n[EMAIL SENT] Verification code sent to %s\n", email);
        printf("[Simulated Inbox] Your Verification Code is: %d\n", otp);
        printf("Enter verification code: ");

        if (scanf("%d", &enteredOtp) != 1) {
            if (feof(stdin)) return 0;
            clearBuffer();
            printf("[WARNING] Invalid input! Enter numbers only.\n");
            continue;
        }
        clearBuffer();

        if (enteredOtp == otp) {
            printf("Email Verified Successfully!\n\n");
            return 1;
        } else {
            printf("[WARNING] Wrong code! Sending a new code...\n");
        }
    }
}
