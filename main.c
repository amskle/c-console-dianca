#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "login.h"
#include "table.h"
#include "menu.h"
#include "order.h"
#include "data.h"
#include "utils.h"
#ifdef _WIN32
#include <windows.h>
#endif
void displayMainMenu() {
    clearScreen();
    printf("\n========================================\n");
    printf("        餐馆点菜系统 v1.0              \n");
    printf("========================================\n");
    printf("1. 台桌管理\n");
    printf("2. 菜单管理\n");
    printf("3. 点菜服务\n");
    printf("4. 订单查询\n");
    printf("5. 数据统计\n");
    printf("6. 系统设置\n");
    printf("0. 退出系统\n");
    printf("========================================\n");
    printf("请选择功能: ");
}

void tableManagementMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           台桌管理                    \n");
        printf("========================================\n");
        printf("1. 查看所有台桌状态\n");
        printf("2. 开台\n");
        printf("3. 换台\n");
        printf("4. 清台\n");
        printf("5. 预订台桌\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                displayAllTables();
                break;
            case 2:
                openTable();
                break;
            case 3:
                changeTable();
                break;
            case 4:
                clearTable();
                break;
            case 5:
                reserveTable();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void menuManagementMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           菜单管理                    \n");
        printf("========================================\n");
        printf("1. 查看所有菜品\n");
        printf("2. 添加菜品\n");
        printf("3. 修改菜品\n");
        printf("4. 删除菜品\n");
        printf("5. 按类别查看\n");
        printf("6. 搜索菜品\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                displayAllDishes();
                break;
            case 2:
                addDish();
                break;
            case 3:
                modifyDish();
                break;
            case 4:
                deleteDish();
                break;
            case 5:
                displayDishesByCategory();
                break;
            case 6:
                searchDish();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void orderServiceMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           点菜服务                    \n");
        printf("========================================\n");
        printf("1. 新建订单\n");
        printf("2. 添加菜品到订单\n");
        printf("3. 删除订单菜品\n");
        printf("4. 查看当前订单\n");
        printf("5. 提交订单\n");
        printf("6. 结账\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                createOrder();
                break;
            case 2:
                addDishToOrder();
                break;
            case 3:
                removeDishFromOrder();
                break;
            case 4:
                viewCurrentOrder();
                break;
            case 5:
                submitOrder();
                break;
            case 6:
                checkout();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void orderQueryMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           订单查询                    \n");
        printf("========================================\n");
        printf("1. 查看所有订单\n");
        printf("2. 按台桌查询\n");
        printf("3. 按日期查询\n");
        printf("4. 查看订单详情\n");
        printf("5. 导出订单报表\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                displayAllOrders();
                break;
            case 2:
                queryOrderByTable();
                break;
            case 3:
                queryOrderByDate();
                break;
            case 4:
                viewOrderDetails();
                break;
            case 5:
                exportOrderReport();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void dataStatisticsMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           数据统计                    \n");
        printf("========================================\n");
        printf("1. 日营业额统计\n");
        printf("2. 月营业额统计\n");
        printf("3. 菜品销售排行\n");
        printf("4. 台桌使用率统计\n");
        printf("5. 员工业绩统计\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                dailySalesStatistics();
                break;
            case 2:
                monthlySalesStatistics();
                break;
            case 3:
                dishSalesRanking();
                break;
            case 4:
                tableUsageStatistics();
                break;
            case 5:
                employeePerformance();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void systemSettingsMenu() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           系统设置                    \n");
        printf("========================================\n");
        printf("1. 用户管理\n");
        printf("2. 修改密码\n");
        printf("3. 数据备份\n");
        printf("4. 数据恢复\n");
        printf("5. 系统信息\n");
        printf("0. 返回主菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                userManagement();
                break;
            case 2:
                changePassword();
                break;
            case 3:
                backupData();
                break;
            case 4:
                restoreData();
                break;
            case 5:
                displaySystemInfo();
                break;
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

int main() {
    int choice;
    User currentUser;
    
    initializeSystem();
    
    if (!login(&currentUser)) {
        printf("登录失败次数过多，系统退出！\n");
        return 1;
    }
    
    while (1) {
        #ifdef _WIN32
            SetConsoleOutputCP(65001);
        #endif
        displayMainMenu();
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                tableManagementMenu();
                break;
            case 2:
                menuManagementMenu();
                break;
            case 3:
                orderServiceMenu();
                break;
            case 4:
                orderQueryMenu();
                break;
            case 5:
                dataStatisticsMenu();
                break;
            case 6:
                systemSettingsMenu();
                break;
            case 0:
                printf("\n感谢使用餐馆点菜系统！\n");
                saveAllData();
                return 0;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
    
    return 0;
}