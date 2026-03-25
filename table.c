#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "table.h"
#include "utils.h"

TableManager tableManager = {0};

void initializeTables() {
    loadTableData();
    if (tableManager.tableCount == 0) {
        for (int i = 0; i < 20; i++) {
            tableManager.tables[i].tableNumber = i + 1;
            tableManager.tables[i].status = TABLE_EMPTY;
            tableManager.tables[i].capacity = (i < 10) ? 4 : 6;
            strcpy(tableManager.tables[i].customerName, "");
            tableManager.tables[i].occupiedTime = 0;
            tableManager.tables[i].reservedTime = 0;
            tableManager.tables[i].currentBill = 0.0;
            tableManager.tables[i].currentOrderId = 0;
        }
        tableManager.tableCount = 20;
        saveTableData();
    }
}

void displayAllTables() {
    clearScreen();
    printf("\n========================================\n");
    printf("           台桌状态总览                \n");
    printf("========================================\n");
    printf("%-6s %-8s %-10s %-15s %-10s %-15s\n", 
           "台号", "容量", "状态", "客户姓名", "消费金额", "开台时间");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < tableManager.tableCount; i++) {
        printf("%-6d %-8d ", 
               tableManager.tables[i].tableNumber, 
               tableManager.tables[i].capacity);
        
        displayTableStatus(tableManager.tables[i].status);
        printf(" %-15s %-10.2f ", 
               tableManager.tables[i].customerName,
               tableManager.tables[i].currentBill);
        
        if (tableManager.tables[i].occupiedTime > 0) {
            struct tm *timeinfo = localtime(&tableManager.tables[i].occupiedTime);
            printf("%02d:%02d", timeinfo->tm_hour, timeinfo->tm_min);
        } else {
            printf("--:--");
        }
        printf("\n");
    }
    
    printf("\n");
    displayTableStatistics();
    pauseScreen();
}

void displayTableStatus(TableStatus status) {
    switch (status) {
        case TABLE_EMPTY:
            printf("空闲    ");
            break;
        case TABLE_OCCUPIED:
            printf("占用    ");
            break;
        case TABLE_RESERVED:
            printf("预订    ");
            break;
        case TABLE_CLEANING:
            printf("清理中  ");
            break;
        default:
            printf("未知    ");
    }
}

void openTable() {
    int tableNumber;
    char customerName[MAX_CUSTOMER_NAME];
    
    printf("\n========================================\n");
    printf("           开台操作                    \n");
    printf("========================================\n");
    
    printf("请输入台桌号: ");
    scanf("%d", &tableNumber);
    getchar();
    
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        pauseScreen();
        return;
    }
    
    int tableIndex = tableNumber - 1;
    
    if (tableManager.tables[tableIndex].status != TABLE_EMPTY) {
        printf("该台桌当前不可用！当前状态: ");
        displayTableStatus(tableManager.tables[tableIndex].status);
        printf("\n");
        pauseScreen();
        return;
    }
    
    printf("请输入客户姓名: ");
    fgets(customerName, sizeof(customerName), stdin);
    customerName[strcspn(customerName, "\n")] = '\0';
    
    tableManager.tables[tableIndex].status = TABLE_OCCUPIED;
    strcpy(tableManager.tables[tableIndex].customerName, customerName);
    time(&tableManager.tables[tableIndex].occupiedTime);
    tableManager.tables[tableIndex].currentBill = 0.0;
    
    saveTableData();
    printf("开台成功！台桌 %d 已分配给客户 %s\n", tableNumber, customerName);
    pauseScreen();
}

void clearTable() {
    int tableNumber;
    
    printf("\n========================================\n");
    printf("           清台操作                    \n");
    printf("========================================\n");
    
    printf("请输入台桌号: ");
    scanf("%d", &tableNumber);
    getchar();
    
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        pauseScreen();
        return;
    }
    
    int tableIndex = tableNumber - 1;
    
    if (tableManager.tables[tableIndex].status != TABLE_OCCUPIED) {
        printf("该台桌当前不是占用状态！\n");
        pauseScreen();
        return;
    }
    
    printf("台桌 %d 当前信息:\n", tableNumber);
    printf("客户姓名: %s\n", tableManager.tables[tableIndex].customerName);
    printf("消费金额: %.2f 元\n", tableManager.tables[tableIndex].currentBill);
    
    time_t now;
    time(&now);
    double duration = difftime(now, tableManager.tables[tableIndex].occupiedTime);
    printf("用餐时长: %.0f 分钟\n", duration / 60);
    
    printf("\n确认清台吗？(y/n): ");
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        tableManager.tables[tableIndex].status = TABLE_EMPTY;
        strcpy(tableManager.tables[tableIndex].customerName, "");
        tableManager.tables[tableIndex].occupiedTime = 0;
        tableManager.tables[tableIndex].currentBill = 0.0;
        tableManager.tables[tableIndex].currentOrderId = 0;
        
        saveTableData();
        printf("清台成功！台桌 %d 已清理完毕\n", tableNumber);
    } else {
        printf("清台操作已取消\n");
    }
    
    pauseScreen();
}

void changeTable() {
    int fromTable, toTable;
    
    printf("\n========================================\n");
    printf("           换台操作                    \n");
    printf("========================================\n");
    
    printf("请输入原台桌号: ");
    scanf("%d", &fromTable);
    getchar();
    
    printf("请输入目标台桌号: ");
    scanf("%d", &toTable);
    getchar();
    
    if (fromTable < 1 || fromTable > tableManager.tableCount ||
        toTable < 1 || toTable > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        pauseScreen();
        return;
    }
    
    int fromIndex = fromTable - 1;
    int toIndex = toTable - 1;
    
    if (tableManager.tables[fromIndex].status != TABLE_OCCUPIED) {
        printf("原台桌 %d 当前不是占用状态！\n", fromTable);
        pauseScreen();
        return;
    }
    
    if (tableManager.tables[toIndex].status != TABLE_EMPTY) {
        printf("目标台桌 %d 当前不可用！\n", toTable);
        pauseScreen();
        return;
    }
    
    printf("从台桌 %d 换到台桌 %d\n", fromTable, toTable);
    printf("客户姓名: %s\n", tableManager.tables[fromIndex].customerName);
    printf("当前消费: %.2f 元\n", tableManager.tables[fromIndex].currentBill);
    
    printf("\n确认换台吗？(y/n): ");
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        tableManager.tables[toIndex] = tableManager.tables[fromIndex];
        tableManager.tables[toIndex].tableNumber = toTable;
        
        tableManager.tables[fromIndex].status = TABLE_EMPTY;
        strcpy(tableManager.tables[fromIndex].customerName, "");
        tableManager.tables[fromIndex].occupiedTime = 0;
        tableManager.tables[fromIndex].currentBill = 0.0;
        tableManager.tables[fromIndex].currentOrderId = 0;
        
        saveTableData();
        printf("换台成功！客户已从台桌 %d 换到台桌 %d\n", fromTable, toTable);
    } else {
        printf("换台操作已取消\n");
    }
    
    pauseScreen();
}

void reserveTable() {
    int tableNumber;
    char customerName[MAX_CUSTOMER_NAME];
    int hour, minute;
    
    printf("\n========================================\n");
    printf("           预订台桌                    \n");
    printf("========================================\n");
    
    printf("请输入要预订的台桌号: ");
    scanf("%d", &tableNumber);
    getchar();
    
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        pauseScreen();
        return;
    }
    
    int tableIndex = tableNumber - 1;
    
    if (tableManager.tables[tableIndex].status != TABLE_EMPTY) {
        printf("该台桌当前不可预订！\n");
        pauseScreen();
        return;
    }
    
    printf("请输入客户姓名: ");
    fgets(customerName, sizeof(customerName), stdin);
    customerName[strcspn(customerName, "\n")] = '\0';
    
    printf("请输入预订时间 (小时 分钟): ");
    scanf("%d %d", &hour, &minute);
    getchar();
    
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        printf("无效的时间格式！\n");
        pauseScreen();
        return;
    }
    
    time_t now;
    time(&now);
    struct tm *timeinfo = localtime(&now);
    timeinfo->tm_hour = hour;
    timeinfo->tm_min = minute;
    timeinfo->tm_sec = 0;
    
    tableManager.tables[tableIndex].status = TABLE_RESERVED;
    strcpy(tableManager.tables[tableIndex].customerName, customerName);
    tableManager.tables[tableIndex].reservedTime = mktime(timeinfo);
    
    saveTableData();
    printf("预订成功！台桌 %d 已为客户 %s 预订，预订时间: %02d:%02d\n", 
           tableNumber, customerName, hour, minute);
    pauseScreen();
}

void displayTableDetails(int tableNumber) {
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        return;
    }
    
    int tableIndex = tableNumber - 1;
    Table *table = &tableManager.tables[tableIndex];
    
    printf("\n========================================\n");
    printf("        台桌 %d 详细信息               \n", tableNumber);
    printf("========================================\n");
    printf("台桌容量: %d 人\n", table->capacity);
    printf("当前状态: ");
    displayTableStatus(table->status);
    printf("\n");
    
    if (table->status == TABLE_OCCUPIED) {
        printf("客户姓名: %s\n", table->customerName);
        printf("当前消费: %.2f 元\n", table->currentBill);
        
        if (table->occupiedTime > 0) {
            struct tm *timeinfo = localtime(&table->occupiedTime);
            printf("开台时间: %02d:%02d\n", timeinfo->tm_hour, timeinfo->tm_min);
            
            time_t now;
            time(&now);
            double duration = difftime(now, table->occupiedTime);
            printf("用餐时长: %.0f 分钟\n", duration / 60);
        }
    } else if (table->status == TABLE_RESERVED) {
        printf("预订客户: %s\n", table->customerName);
        if (table->reservedTime > 0) {
            struct tm *timeinfo = localtime(&table->reservedTime);
            printf("预订时间: %02d:%02d\n", timeinfo->tm_hour, timeinfo->tm_min);
        }
    }
    
    printf("========================================\n");
}

int findAvailableTable(int minCapacity) {
    for (int i = 0; i < tableManager.tableCount; i++) {
        if (tableManager.tables[i].status == TABLE_EMPTY && 
            tableManager.tables[i].capacity >= minCapacity) {
            return tableManager.tables[i].tableNumber;
        }
    }
    return -1;
}

int isTableAvailable(int tableNumber) {
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        return 0;
    }
    
    int tableIndex = tableNumber - 1;
    return tableManager.tables[tableIndex].status == TABLE_EMPTY;
}

void displayTableStatistics() {
    int empty = 0, occupied = 0, reserved = 0, cleaning = 0;
    
    for (int i = 0; i < tableManager.tableCount; i++) {
        switch (tableManager.tables[i].status) {
            case TABLE_EMPTY:
                empty++;
                break;
            case TABLE_OCCUPIED:
                occupied++;
                break;
            case TABLE_RESERVED:
                reserved++;
                break;
            case TABLE_CLEANING:
                cleaning++;
                break;
        }
    }
    
    printf("台桌统计: 总计 %d 张 | 空闲 %d 张 | 占用 %d 张 | 预订 %d 张 | 清理中 %d 张\n",
           tableManager.tableCount, empty, occupied, reserved, cleaning);
    printf("使用率: %.1f%%\n", ((float)occupied / tableManager.tableCount) * 100);
}

void loadTableData() {
    FILE *file = fopen("data/tables.dat", "rb");
    if (file) {
        fread(&tableManager, sizeof(TableManager), 1, file);
        fclose(file);
    }
}

void saveTableData() {
    FILE *file = fopen("data/tables.dat", "wb");
    if (file) {
        fwrite(&tableManager, sizeof(TableManager), 1, file);
        fclose(file);
    }
}

void checkReservations() {
    time_t now;
    time(&now);
    
    for (int i = 0; i < tableManager.tableCount; i++) {
        if (tableManager.tables[i].status == TABLE_RESERVED) {
            double timeDiff = difftime(now, tableManager.tables[i].reservedTime);
            if (timeDiff > 1800) {
                printf("预订超时提醒: 台桌 %d (客户: %s) 预订已超时30分钟\n", 
                       tableManager.tables[i].tableNumber, 
                       tableManager.tables[i].customerName);
            }
        }
    }
}

void autoCleanTables() {
    time_t now;
    time(&now);
    
    for (int i = 0; i < tableManager.tableCount; i++) {
        if (tableManager.tables[i].status == TABLE_CLEANING) {
            double timeDiff = difftime(now, tableManager.tables[i].occupiedTime);
            if (timeDiff > 900) {
                tableManager.tables[i].status = TABLE_EMPTY;
                printf("自动清理完成: 台桌 %d 已清理完毕\n", 
                       tableManager.tables[i].tableNumber);
            }
        }
    }
    
    saveTableData();
}