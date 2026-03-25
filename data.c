#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <dirent.h>
#include "data.h"
#include "login.h"
#include "table.h"
#include "menu.h"
#include "order.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#define MKDIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#include <dirent.h>
#define MKDIR(path) mkdir(path, 0755)
#endif
BackupManager backupManager = {0};

void initializeSystem() {
    printf("正在初始化系统...\n");
    
    createDataDirectories();
    loadAllData();
    
    printf("初始化用户系统...\n");
    loadUserData();
    
    printf("初始化台桌系统...\n");
    initializeTables();
    
    printf("初始化菜单系统...\n");
    initializeMenu();
    
    printf("初始化订单系统...\n");
    initializeOrderSystem();
    
    printf("系统初始化完成！\n");
    pauseScreen();
}

void createDataDirectories() {
    struct stat st = {0};
    
    if (stat("data", &st) == -1) {
        if (MKDIR("data") == 0) {
            printf("创建数据目录成功\n");
        } else {
            printf("警告: 无法创建数据目录\n");
        }
    }
    if (stat("backup", &st) == -1) {
        if (MKDIR("backup") == 0) {
            printf("创建备份目录成功\n");
        } else {
            printf("警告: 无法创建备份目录\n");
        }
    }
}

void saveAllData() {
    printf("正在保存所有数据...\n");
    
    saveUserData();
    saveTableData();
    saveMenuData();
    saveOrderData();
    
    printf("数据保存完成！\n");
}

void loadAllData() {
    printf("正在加载数据...\n");
    
    loadUserData();
    loadTableData();
    loadMenuData();
    loadOrderData();
    
    printf("数据加载完成！\n");
}

void backupData() {
    printf("\n========================================\n");
    printf("           数据备份                    \n");
    printf("========================================\n");
    
    time_t now;
    time(&now);
    struct tm *timeinfo = localtime(&now);
    
    char backupSuffix[50];
    sprintf(backupSuffix, "%04d%02d%02d_%02d%02d%02d",
            timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
            timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    
    if (createBackup(backupSuffix)) {
        printf("数据备份成功！\n");
        printf("备份文件夹: backup/backup_%s/\n", backupSuffix);
        backupManager.lastBackupTime = now;
    } else {
        printf("数据备份失败！\n");
    }
    
    pauseScreen();
}

int createBackup(const char* suffix) {
    char backupDir[200];
    sprintf(backupDir, "backup/backup_%s", suffix);
    
    struct stat st = {0};
    if (stat(backupDir, &st) == -1) {
        if (MKDIR(backupDir) != 0) {
            return 0;
        }
    }
    
    const char* dataFiles[] = {
        "data/users.dat",
        "data/tables.dat",
        "data/menu.dat",
        "data/orders.dat"
    };
    
    int fileCount = sizeof(dataFiles) / sizeof(dataFiles[0]);
    
    for (int i = 0; i < fileCount; i++) {
        FILE* source = fopen(dataFiles[i], "rb");
        if (!source) continue;
        
        char destPath[300];
        sprintf(destPath, "%s/%s", backupDir, strrchr(dataFiles[i], '/') + 1);
        
        FILE* dest = fopen(destPath, "wb");
        if (!dest) {
            fclose(source);
            continue;
        }
        
        char buffer[1024];
        size_t bytesRead;
        while ((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0) {
            fwrite(buffer, 1, bytesRead, dest);
        }
        
        fclose(source);
        fclose(dest);
    }
    
    return 1;
}

void restoreData() {
    printf("\n========================================\n");
    printf("           数据恢复                    \n");
    printf("========================================\n");
    
    displayBackupList();
    
    char backupName[100];
    printf("\n请输入要恢复的备份名称: ");
    fgets(backupName, sizeof(backupName), stdin);
    backupName[strcspn(backupName, "\n")] = '\0';
    
    char backupPath[200];
    sprintf(backupPath, "backup/%s", backupName);
    
    printf("确认要恢复备份 \"%s\" 吗？这将覆盖当前数据！(y/n): ", backupName);
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        if (restoreFromBackup(backupPath)) {
            printf("数据恢复成功！\n");
            printf("请重新启动系统以加载恢复的数据\n");
        } else {
            printf("数据恢复失败！\n");
        }
    } else {
        printf("数据恢复已取消\n");
    }
    
    pauseScreen();
}

int restoreFromBackup(const char* backupPath) {
    const char* dataFiles[] = {
        "users.dat",
        "tables.dat",
        "menu.dat",
        "orders.dat"
    };
    
    int fileCount = sizeof(dataFiles) / sizeof(dataFiles[0]);
    
    for (int i = 0; i < fileCount; i++) {
        char sourcePath[300];
        sprintf(sourcePath, "%s/%s", backupPath, dataFiles[i]);
        
        FILE* source = fopen(sourcePath, "rb");
        if (!source) continue;
        
        char destPath[200];
        sprintf(destPath, "data/%s", dataFiles[i]);
        
        FILE* dest = fopen(destPath, "wb");
        if (!dest) {
            fclose(source);
            continue;
        }
        
        char buffer[1024];
        size_t bytesRead;
        while ((bytesRead = fread(buffer, 1, sizeof(buffer), source)) > 0) {
            fwrite(buffer, 1, bytesRead, dest);
        }
        
        fclose(source);
        fclose(dest);
    }
    
    return 1;
}

void displayBackupList() {
    printf("\n可用的备份列表:\n");
    printf("----------------------------------------\n");
#ifdef _WIN32
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA("backup/backup_*", &findData);
    int backupCount = 0;
    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                printf("%s\n", findData.cFileName);
                backupCount++;
            }
        } while (FindNextFileA(hFind, &findData));
        FindClose(hFind);
    }
    if (backupCount == 0) {
        printf("暂无可用备份\n");
    } else {
        printf("----------------------------------------\n");
        printf("共找到 %d 个备份\n", backupCount);
    }
#else
    DIR *dir = opendir("backup");
    if (!dir) {
        printf("无法打开备份目录\n");
        return;
    }
    struct dirent *entry;
    int backupCount = 0;
    while ((entry = readdir(dir)) != NULL) {
        char fullpath[256];
        snprintf(fullpath, sizeof(fullpath), "backup/%s", entry->d_name);
        struct stat st;
        if (stat(fullpath, &st) == 0 && S_ISDIR(st.st_mode) && strncmp(entry->d_name, "backup_", 7) == 0) {
            printf("%s\n", entry->d_name);
            backupCount++;
        }
    }
    closedir(dir);
    if (backupCount == 0) {
        printf("暂无可用备份\n");
    } else {
        printf("----------------------------------------\n");
        printf("共找到 %d 个备份\n", backupCount);
    }
#endif
}

void displaySystemInfo() {
    clearScreen();
    printf("\n========================================\n");
    printf("           系统信息                    \n");
    printf("========================================\n");
    
    printf("系统名称: 餐馆点菜系统\n");
    printf("版本号: 1.0.0\n");
    printf("开发者: Restaurant Management Team\n");
    
    time_t now;
    time(&now);
    printf("当前时间: %s", ctime(&now));
    
    printf("\n数据统计:\n");
    printf("用户数量: %d\n", userManager.userCount);
    printf("台桌数量: %d\n", tableManager.tableCount);
    printf("菜品数量: %d\n", menuManager.dishCount);
    printf("订单数量: %d\n", orderManager.orderCount);
    
    if (backupManager.lastBackupTime > 0) {
        printf("最后备份时间: %s", ctime(&backupManager.lastBackupTime));
    } else {
        printf("最后备份时间: 从未备份\n");
    }
    
    printf("\n存储信息:\n");
    displayStorageInfo();
    
    pauseScreen();
}

void displayStorageInfo() {
    const char* dataFiles[] = {
        "data/users.dat",
        "data/tables.dat",
        "data/menu.dat",
        "data/orders.dat"
    };
    
    int fileCount = sizeof(dataFiles) / sizeof(dataFiles[0]);
    long totalSize = 0;
    
    for (int i = 0; i < fileCount; i++) {
        FILE* file = fopen(dataFiles[i], "rb");
        if (file) {
            fseek(file, 0, SEEK_END);
            long fileSize = ftell(file);
            fclose(file);
            
            printf("%-15s: %ld 字节\n", strrchr(dataFiles[i], '/') + 1, fileSize);
            totalSize += fileSize;
        } else {
            printf("%-15s: 不存在\n", strrchr(dataFiles[i], '/') + 1);
        }
    }
    
    printf("总数据大小: %ld 字节\n", totalSize);
}

void dailySalesStatistics() {
    clearScreen();
    printf("\n========================================\n");
    printf("           日营业额统计                \n");
    printf("========================================\n");
    
    time_t now;
    time(&now);
    struct tm *today = localtime(&now);
    
    printf("统计日期: %04d-%02d-%02d\n", 
           today->tm_year + 1900, today->tm_mon + 1, today->tm_mday);
    
    float totalSales = 0.0;
    int orderCount = 0;
    int dishCount = 0;
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        struct tm *orderTime = localtime(&order->orderTime);
        
        if (orderTime->tm_year == today->tm_year &&
            orderTime->tm_mon == today->tm_mon &&
            orderTime->tm_mday == today->tm_mday &&
            order->status == ORDER_COMPLETED) {
            
            totalSales += order->finalAmount;
            orderCount++;
            dishCount += order->itemCount;
        }
    }
    
    printf("----------------------------------------\n");
    printf("完成订单数: %d\n", orderCount);
    printf("销售菜品数: %d\n", dishCount);
    printf("营业额: %.2f 元\n", totalSales);
    
    if (orderCount > 0) {
        printf("平均订单金额: %.2f 元\n", totalSales / orderCount);
    }
    
    printf("\n今日热门菜品:\n");
    printf("%-20s %-8s\n", "菜品名称", "销量");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (menuManager.dishes[i].soldToday > 0) {
            printf("%-20s %-8d\n", 
                   menuManager.dishes[i].name, 
                   menuManager.dishes[i].soldToday);
        }
    }
    
    pauseScreen();
}

void monthlySalesStatistics() {
    clearScreen();
    printf("\n========================================\n");
    printf("           月营业额统计                \n");
    printf("========================================\n");
    
    time_t now;
    time(&now);
    struct tm *thisMonth = localtime(&now);
    
    printf("统计月份: %04d-%02d\n", 
           thisMonth->tm_year + 1900, thisMonth->tm_mon + 1);
    
    float totalSales = 0.0;
    int orderCount = 0;
    int dayCount[31] = {0};
    float daySales[31] = {0.0};
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        struct tm *orderTime = localtime(&order->orderTime);
        
        if (orderTime->tm_year == thisMonth->tm_year &&
            orderTime->tm_mon == thisMonth->tm_mon &&
            order->status == ORDER_COMPLETED) {
            
            totalSales += order->finalAmount;
            orderCount++;
            
            int day = orderTime->tm_mday - 1;
            if (day >= 0 && day < 31) {
                dayCount[day]++;
                daySales[day] += order->finalAmount;
            }
        }
    }
    
    printf("----------------------------------------\n");
    printf("本月总订单数: %d\n", orderCount);
    printf("本月总营业额: %.2f 元\n", totalSales);
    
    if (orderCount > 0) {
        printf("月平均订单金额: %.2f 元\n", totalSales / orderCount);
    }
    
    printf("\n每日营业额明细:\n");
    printf("%-6s %-10s %-10s\n", "日期", "订单数", "营业额");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < 31; i++) {
        if (dayCount[i] > 0) {
            printf("%-6d %-10d %-10.2f\n", i + 1, dayCount[i], daySales[i]);
        }
    }
    
    pauseScreen();
}

void dishSalesRanking() {
    clearScreen();
    printf("\n========================================\n");
    printf("           菜品销售排行                \n");
    printf("========================================\n");
    
    Dish tempDishes[MAX_DISHES];
    for (int i = 0; i < menuManager.dishCount; i++) {
        tempDishes[i] = menuManager.dishes[i];
    }
    
    for (int i = 0; i < menuManager.dishCount - 1; i++) {
        for (int j = i + 1; j < menuManager.dishCount; j++) {
            if (tempDishes[i].popularity < tempDishes[j].popularity) {
                Dish temp = tempDishes[i];
                tempDishes[i] = tempDishes[j];
                tempDishes[j] = temp;
            }
        }
    }
    
    printf("%-4s %-20s %-8s %-8s %-8s %-10s\n", 
           "排名", "菜品名称", "销量", "人气", "价格", "总收入");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < menuManager.dishCount && i < 20; i++) {
        float totalRevenue = tempDishes[i].soldToday * tempDishes[i].price;
        printf("%-4d %-20s %-8d %-8d %-8.2f %-10.2f\n", 
               i + 1,
               tempDishes[i].name,
               tempDishes[i].soldToday,
               tempDishes[i].popularity,
               tempDishes[i].price,
               totalRevenue);
    }
    
    pauseScreen();
}

void tableUsageStatistics() {
    clearScreen();
    printf("\n========================================\n");
    printf("           台桌使用率统计              \n");
    printf("========================================\n");
    
    int totalTables = tableManager.tableCount;
    int emptyTables = 0;
    int occupiedTables = 0;
    int reservedTables = 0;
    int cleaningTables = 0;
    
    for (int i = 0; i < totalTables; i++) {
        switch (tableManager.tables[i].status) {
            case TABLE_EMPTY:
                emptyTables++;
                break;
            case TABLE_OCCUPIED:
                occupiedTables++;
                break;
            case TABLE_RESERVED:
                reservedTables++;
                break;
            case TABLE_CLEANING:
                cleaningTables++;
                break;
        }
    }
    
    printf("台桌总数: %d\n", totalTables);
    printf("空闲台桌: %d (%.1f%%)\n", emptyTables, (float)emptyTables / totalTables * 100);
    printf("占用台桌: %d (%.1f%%)\n", occupiedTables, (float)occupiedTables / totalTables * 100);
    printf("预订台桌: %d (%.1f%%)\n", reservedTables, (float)reservedTables / totalTables * 100);
    printf("清理台桌: %d (%.1f%%)\n", cleaningTables, (float)cleaningTables / totalTables * 100);
    
    printf("\n台桌使用率: %.1f%%\n", (float)occupiedTables / totalTables * 100);
    
    printf("\n各台桌详细信息:\n");
    printf("%-6s %-8s %-10s %-15s %-10s\n", 
           "台号", "容量", "状态", "客户", "消费");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < totalTables; i++) {
        printf("%-6d %-8d ", 
               tableManager.tables[i].tableNumber,
               tableManager.tables[i].capacity);
        
        displayTableStatus(tableManager.tables[i].status);
        printf(" %-15s %-10.2f\n", 
               tableManager.tables[i].customerName,
               tableManager.tables[i].currentBill);
    }
    
    pauseScreen();
}

void employeePerformance() {
    clearScreen();
    printf("\n========================================\n");
    printf("           员工业绩统计                \n");
    printf("========================================\n");
    
    char waiters[20][MAX_USERNAME_LENGTH];
    int waiterOrderCount[20] = {0};
    float waiterSales[20] = {0.0};
    int waiterCount = 0;
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        if (order->status != ORDER_COMPLETED) continue;
        
        int waiterIndex = -1;
        for (int j = 0; j < waiterCount; j++) {
            if (strcmp(waiters[j], order->waiterName) == 0) {
                waiterIndex = j;
                break;
            }
        }
        
        if (waiterIndex == -1) {
            if (waiterCount < 20) {
                strcpy(waiters[waiterCount], order->waiterName);
                waiterIndex = waiterCount;
                waiterCount++;
            }
        }
        
        if (waiterIndex != -1) {
            waiterOrderCount[waiterIndex]++;
            waiterSales[waiterIndex] += order->finalAmount;
        }
    }
    
    for (int i = 0; i < waiterCount - 1; i++) {
        for (int j = i + 1; j < waiterCount; j++) {
            if (waiterSales[i] < waiterSales[j]) {
                char tempName[MAX_USERNAME_LENGTH];
                strcpy(tempName, waiters[i]);
                strcpy(waiters[i], waiters[j]);
                strcpy(waiters[j], tempName);
                
                int tempCount = waiterOrderCount[i];
                waiterOrderCount[i] = waiterOrderCount[j];
                waiterOrderCount[j] = tempCount;
                
                float tempSales = waiterSales[i];
                waiterSales[i] = waiterSales[j];
                waiterSales[j] = tempSales;
            }
        }
    }
    
    printf("%-4s %-15s %-10s %-12s %-12s\n", 
           "排名", "员工姓名", "订单数", "销售额", "平均订单额");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < waiterCount; i++) {
        float avgOrder = waiterOrderCount[i] > 0 ? waiterSales[i] / waiterOrderCount[i] : 0;
        printf("%-4d %-15s %-10d %-12.2f %-12.2f\n", 
               i + 1,
               waiters[i],
               waiterOrderCount[i],
               waiterSales[i],
               avgOrder);
    }
    
    if (waiterCount == 0) {
        printf("暂无员工业绩数据\n");
    }
    
    pauseScreen();
}