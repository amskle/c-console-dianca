#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "login.h"

#define MAX_INPUT_LENGTH 256
#define MAX_LINE_LENGTH 1024

void clearScreen();
void pauseScreen();
void printHeader(const char* title);
void printSeparator();
void printError(const char* message);
void printSuccess(const char* message);
void printWarning(const char* message);
void printInfo(const char* message);
void getCurrentDateTime(char* dateTimeStr);
void formatCurrency(float amount, char* formattedStr);
void formatTime(time_t timestamp, char* formattedStr);
void formatDate(time_t timestamp, char* formattedStr);
int getValidatedInteger(const char* prompt, int min, int max);
float getValidatedFloat(const char* prompt, float min, float max);
void getValidatedString(const char* prompt, char* output, int maxLength);
int confirmAction(const char* prompt);
void displayProgressBar(int current, int total, const char* label);
void trim(char* str);
void toUpperCase(char* str);
void toLowerCase(char* str);
int isValidEmail(const char* email);
int isValidPhone(const char* phone);
int isValidDate(int year, int month, int day);
void generateRandomString(char* output, int length);
void encryptString(char* input, char* output);
void decryptString(char* input, char* output);
int calculateAge(int year, int month, int day);
float calculateDiscount(float originalPrice, float discountPercent);
void logActivity(const char* username, const char* action);
void writeLogFile(const char* filename, const char* message);
void readConfigFile(const char* filename);
void writeConfigFile(const char* filename);
void displayTable(char headers[][50], char data[][10][50], int rows, int cols);
void sortStringArray(char arr[][50], int n);
void sortIntArray(int arr[], int n);
void sortFloatArray(float arr[], int n);
int binarySearch(int arr[], int n, int target);
void swapIntegers(int* a, int* b);
void swapFloats(float* a, float* b);
void swapStrings(char* a, char* b);
int stringToInt(const char* str);
float stringToFloat(const char* str);
void intToString(int num, char* str);
void floatToString(float num, char* str, int decimals);
int isNumeric(const char* str);
int isAlpha(const char* str);
int isAlphaNumeric(const char* str);
void removeSpaces(char* str);
void replaceChar(char* str, char oldChar, char newChar);
int countOccurrences(const char* str, char ch);
void reverseString(char* str);
int isPalindrome(const char* str);
void generateUniqueId(char* id);
void copyFile(const char* source, const char* destination);
int fileExists(const char* filename);
long getFileSize(const char* filename);
void createDirectory(const char* path);
void deleteFile(const char* filename);
void renameFile(const char* oldName, const char* newName);
void displayMemoryUsage();
void displaySystemTime();
void displaySystemDate();
void beep();
void playSound(const char* soundFile);

#endif