#ifndef TABLE_H
#define TABLE_H

#include <time.h>

#define MAX_TABLES 50
#define MAX_CUSTOMER_NAME 30

typedef enum {
    TABLE_EMPTY,
    TABLE_OCCUPIED,
    TABLE_RESERVED,
    TABLE_CLEANING
} TableStatus;

typedef struct {
    int tableNumber;
    TableStatus status;
    int capacity;
    char customerName[MAX_CUSTOMER_NAME];
    time_t occupiedTime;
    time_t reservedTime;
    float currentBill;
    int currentOrderId;
} Table;

typedef struct {
    Table tables[MAX_TABLES];
    int tableCount;
} TableManager;

extern TableManager tableManager;

void initializeTables();
void displayAllTables();
void openTable();
void clearTable();
void changeTable();
void reserveTable();
void cancelReservation();
void displayTableStatus(TableStatus status);
void displayTableDetails(int tableNumber);
int findAvailableTable(int minCapacity);
int isTableAvailable(int tableNumber);
void loadTableData();
void saveTableData();
void addTable();
void removeTable();
void modifyTableCapacity();
void displayTableStatistics();
void checkReservations();
void autoCleanTables();

#endif