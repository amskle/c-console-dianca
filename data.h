#ifndef DATA_H
#define DATA_H

#include <time.h>

#define MAX_BACKUP_FILES 10
#define BACKUP_PATH "backup/"
#define DATA_PATH "data/"

typedef struct {
    char filename[100];
    char filepath[200];
    time_t lastModified;
    long fileSize;
} FileInfo;

typedef struct {
    FileInfo files[MAX_BACKUP_FILES];
    int fileCount;
    time_t lastBackupTime;
} BackupManager;

extern BackupManager backupManager;

void initializeSystem();
void saveAllData();
void loadAllData();
void backupData();
void restoreData();
void displaySystemInfo();
void createDataDirectories();
void syncData();
void exportData();
void importData();
void checkDataIntegrity();
void repairData();
void clearAllData();
void displayStorageInfo();
void compactData();
void archiveOldData();
void generateSystemReport();
void displayBackupList();
void deleteOldBackups();
void scheduleBackup();
void autoBackup();
void validateDataFiles();
int createBackup(const char* suffix);
int restoreFromBackup(const char* backupPath);
void displayDataStatistics();
void optimizeDatabase();
void defragmentFiles();
void cleanupTempFiles();
void checkDiskSpace();
void displayFileInfo(const char* filename);

// 数据统计函数
void dailySalesStatistics();
void monthlySalesStatistics();
void dishSalesRanking();
void tableUsageStatistics();
void employeePerformance();

#endif