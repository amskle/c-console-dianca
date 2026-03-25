#include "utils.h"
#include <ctype.h>
#include <unistd.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MKDIR(path) mkdir(path, 0755)
#endif

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    printf("\n按任意键继续...");
    getchar();
}

void printHeader(const char* title) {
    printf("\n========================================\n");
    printf("        %s\n", title);
    printf("========================================\n");
}

void printSeparator() {
    printf("----------------------------------------\n");
}

void printError(const char* message) {
    printf("[错误] %s\n", message);
}

void printSuccess(const char* message) {
    printf("[成功] %s\n", message);
}

void printWarning(const char* message) {
    printf("[警告] %s\n", message);
}

void printInfo(const char* message) {
    printf("[信息] %s\n", message);
}

void getCurrentDateTime(char* dateTimeStr) {
    time_t now;
    time(&now);
    struct tm *timeinfo = localtime(&now);
    
    sprintf(dateTimeStr, "%04d-%02d-%02d %02d:%02d:%02d",
            timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
            timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

void formatCurrency(float amount, char* formattedStr) {
    sprintf(formattedStr, "%.2f 元", amount);
}

void formatTime(time_t timestamp, char* formattedStr) {
    struct tm *timeinfo = localtime(&timestamp);
    sprintf(formattedStr, "%02d:%02d:%02d",
            timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
}

void formatDate(time_t timestamp, char* formattedStr) {
    struct tm *timeinfo = localtime(&timestamp);
    sprintf(formattedStr, "%04d-%02d-%02d",
            timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday);
}

int getValidatedInteger(const char* prompt, int min, int max) {
    int value;
    char input[MAX_INPUT_LENGTH];
    
    while (1) {
        printf("%s (%d-%d): ", prompt, min, max);
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%d", &value) == 1) {
            if (value >= min && value <= max) {
                return value;
            } else {
                printf("请输入 %d 到 %d 之间的数字\n", min, max);
            }
        } else {
            printf("请输入有效的数字\n");
        }
    }
}

float getValidatedFloat(const char* prompt, float min, float max) {
    float value;
    char input[MAX_INPUT_LENGTH];
    
    while (1) {
        printf("%s (%.2f-%.2f): ", prompt, min, max);
        fgets(input, sizeof(input), stdin);
        
        if (sscanf(input, "%f", &value) == 1) {
            if (value >= min && value <= max) {
                return value;
            } else {
                printf("请输入 %.2f 到 %.2f 之间的数字\n", min, max);
            }
        } else {
            printf("请输入有效的数字\n");
        }
    }
}

void getValidatedString(const char* prompt, char* output, int maxLength) {
    while (1) {
        printf("%s: ", prompt);
        fgets(output, maxLength, stdin);
        output[strcspn(output, "\n")] = '\0';
        
        if (strlen(output) > 0) {
            return;
        } else {
            printf("输入不能为空\n");
        }
    }
}

int confirmAction(const char* prompt) {
    char response;
    printf("%s (y/n): ", prompt);
    scanf("%c", &response);
    getchar();
    
    return (response == 'y' || response == 'Y');
}

void displayProgressBar(int current, int total, const char* label) {
    int barWidth = 50;
    float progress = (float)current / total;
    int pos = (int)(barWidth * progress);
    
    printf("%s [", label);
    for (int i = 0; i < barWidth; i++) {
        if (i < pos) printf("=");
        else if (i == pos) printf(">");
        else printf(" ");
    }
    printf("] %d/%d (%.1f%%)\r", current, total, progress * 100);
    fflush(stdout);
    
    if (current == total) {
        printf("\n");
    }
}

void trim(char* str) {
    char* start = str;
    while (isspace(*start)) start++;
    
    if (*start == 0) {
        *str = 0;
        return;
    }
    
    char* end = str + strlen(str) - 1;
    while (end > start && isspace(*end)) end--;
    
    end[1] = 0;
    
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void toUpperCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

void toLowerCase(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isValidEmail(const char* email) {
    const char* at = strchr(email, '@');
    const char* dot = strrchr(email, '.');
    
    return (at != NULL && dot != NULL && at < dot && at > email && dot < email + strlen(email) - 1);
}

int isValidPhone(const char* phone) {
    int len = strlen(phone);
    if (len < 10 || len > 15) return 0;
    
    for (int i = 0; i < len; i++) {
        if (!isdigit(phone[i]) && phone[i] != '-' && phone[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

int isValidDate(int year, int month, int day) {
    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    if (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) {
        daysInMonth[1] = 29;
    }
    
    return day <= daysInMonth[month - 1];
}

void generateRandomString(char* output, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    
    for (int i = 0; i < length; i++) {
        int key = rand() % (sizeof(charset) - 1);
        output[i] = charset[key];
    }
    output[length] = '\0';
}

void encryptString(char* input, char* output) {
    int shift = 3;
    int len = strlen(input);
    
    for (int i = 0; i < len; i++) {
        output[i] = input[i] + shift;
    }
    output[len] = '\0';
}

void decryptString(char* input, char* output) {
    int shift = 3;
    int len = strlen(input);
    
    for (int i = 0; i < len; i++) {
        output[i] = input[i] - shift;
    }
    output[len] = '\0';
}

int calculateAge(int year, int month, int day) {
    time_t now;
    time(&now);
    struct tm *today = localtime(&now);
    
    int age = today->tm_year + 1900 - year;
    
    if (today->tm_mon + 1 < month || 
        (today->tm_mon + 1 == month && today->tm_mday < day)) {
        age--;
    }
    
    return age;
}

float calculateDiscount(float originalPrice, float discountPercent) {
    return originalPrice * (discountPercent / 100.0);
}

void logActivity(const char* username, const char* action) {
    FILE* logFile = fopen("logs/activity.log", "a");
    if (logFile) {
        time_t now;
        time(&now);
        fprintf(logFile, "%s - 用户: %s, 操作: %s\n", ctime(&now), username, action);
        fclose(logFile);
    }
}

void writeLogFile(const char* filename, const char* message) {
    FILE* file = fopen(filename, "a");
    if (file) {
        time_t now;
        time(&now);
        fprintf(file, "%s - %s\n", ctime(&now), message);
        fclose(file);
    }
}

void displayTable(char headers[][50], char data[][10][50], int rows, int cols) {
    for (int i = 0; i < cols; i++) {
        printf("%-15s ", headers[i]);
    }
    printf("\n");
    
    for (int i = 0; i < cols * 16; i++) {
        printf("-");
    }
    printf("\n");
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%-15s ", data[i][j]);
        }
        printf("\n");
    }
}

void sortStringArray(char arr[][50], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (strcmp(arr[i], arr[j]) > 0) {
                char temp[50];
                strcpy(temp, arr[i]);
                strcpy(arr[i], arr[j]);
                strcpy(arr[j], temp);
            }
        }
    }
}

void sortIntArray(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void sortFloatArray(float arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] > arr[j]) {
                float temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int binarySearch(int arr[], int n, int target) {
    int left = 0, right = n - 1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    
    return -1;
}

void swapIntegers(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swapFloats(float* a, float* b) {
    float temp = *a;
    *a = *b;
    *b = temp;
}

void swapStrings(char* a, char* b) {
    char temp[256];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

int stringToInt(const char* str) {
    return atoi(str);
}

float stringToFloat(const char* str) {
    return atof(str);
}

void intToString(int num, char* str) {
    sprintf(str, "%d", num);
}

void floatToString(float num, char* str, int decimals) {
    sprintf(str, "%.*f", decimals, num);
}

int isNumeric(const char* str) {
    for (int i = 0; str[i]; i++) {
        if (!isdigit(str[i]) && str[i] != '.' && str[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int isAlpha(const char* str) {
    for (int i = 0; str[i]; i++) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

int isAlphaNumeric(const char* str) {
    for (int i = 0; str[i]; i++) {
        if (!isalnum(str[i])) {
            return 0;
        }
    }
    return 1;
}

void removeSpaces(char* str) {
    int i = 0, j = 0;
    while (str[i]) {
        if (str[i] != ' ') {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

void replaceChar(char* str, char oldChar, char newChar) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == oldChar) {
            str[i] = newChar;
        }
    }
}

int countOccurrences(const char* str, char ch) {
    int count = 0;
    for (int i = 0; str[i]; i++) {
        if (str[i] == ch) {
            count++;
        }
    }
    return count;
}

void reverseString(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

int isPalindrome(const char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0;
        }
    }
    return 1;
}

void generateUniqueId(char* id) {
    time_t now;
    time(&now);
    sprintf(id, "%ld%d", now, rand() % 1000);
}

void copyFile(const char* source, const char* destination) {
    FILE* src = fopen(source, "rb");
    FILE* dest = fopen(destination, "wb");
    
    if (src && dest) {
        char buffer[1024];
        size_t bytesRead;
        
        while ((bytesRead = fread(buffer, 1, sizeof(buffer), src)) > 0) {
            fwrite(buffer, 1, bytesRead, dest);
        }
    }
    
    if (src) fclose(src);
    if (dest) fclose(dest);
}

int fileExists(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file) {
        fclose(file);
        return 1;
    }
    return 0;
}

long getFileSize(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) return -1;
    
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fclose(file);
    
    return size;
}

void createDirectory(const char* path) {
    MKDIR(path);
}

void deleteFile(const char* filename) {
    remove(filename);
}

void renameFile(const char* oldName, const char* newName) {
    rename(oldName, newName);
}

void displayMemoryUsage() {
    printf("内存使用情况功能需要系统特定实现\n");
}

void displaySystemTime() {
    time_t now;
    time(&now);
    printf("当前时间: %s", ctime(&now));
}

void displaySystemDate() {
    time_t now;
    time(&now);
    struct tm *timeinfo = localtime(&now);
    printf("当前日期: %04d-%02d-%02d\n", 
           timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday);
}

void beep() {
    printf("\a");
    fflush(stdout);
}

void playSound(const char* soundFile) {
    printf("播放声音: %s (功能需要音频库支持)\n", soundFile);
}