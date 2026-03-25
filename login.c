#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "login.h"
#include "utils.h"

UserManager userManager = {0};

void displayLoginMenu() {
    clearScreen();
    printf("\n========================================\n");
    printf("        餐馆点菜系统 - 登录            \n");
    printf("========================================\n");
    printf("1. 用户登录\n");
    printf("2. 退出系统\n");
    printf("========================================\n");
    printf("请选择: ");
}

int login(User *currentUser) {
    int choice;
    int attempts = 0;
    const int maxAttempts = 3;
    
    loadUserData();
    
    while (attempts < maxAttempts) {
        displayLoginMenu();
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1: {
                char username[MAX_USERNAME_LENGTH];
                char password[MAX_PASSWORD_LENGTH];
                
                printf("\n请输入用户名: ");
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';
                
                printf("请输入密码: ");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = '\0';
                
                if (authenticateUser(username, password, currentUser)) {
                    printf("\n登录成功！欢迎, %s\n", currentUser->username);
                    
                    time_t now;
                    time(&now);
                    strftime(currentUser->lastLoginTime, sizeof(currentUser->lastLoginTime), 
                            "%Y-%m-%d %H:%M:%S", localtime(&now));
                    
                    saveUserData();
                    pauseScreen();
                    return 1;
                } else {
                    attempts++;
                    printf("\n用户名或密码错误！剩余尝试次数: %d\n", maxAttempts - attempts);
                    pauseScreen();
                }
                break;
            }
            case 2:
                printf("\n感谢使用餐馆点菜系统！\n");
                return 0;
            default:
                printf("\n无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
    
    return 0;
}

int authenticateUser(const char *username, const char *password, User *user) {
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, username) == 0 &&
            strcmp(userManager.users[i].password, password) == 0 &&
            userManager.users[i].isActive) {
            *user = userManager.users[i];
            return 1;
        }
    }
    return 0;
}

void loadUserData() {
    FILE *file = fopen("data/users.dat", "rb");
    if (file) {
        fread(&userManager, sizeof(UserManager), 1, file);
        fclose(file);
    } else {
        userManager.userCount = 1;
        strcpy(userManager.users[0].username, "admin");
        strcpy(userManager.users[0].password, "admin123");
        userManager.users[0].role = USER_ADMIN;
        userManager.users[0].isActive = 1;
        strcpy(userManager.users[0].lastLoginTime, "从未登录");
    }
}

void saveUserData() {
    FILE *file = fopen("data/users.dat", "wb");
    if (file) {
        fwrite(&userManager, sizeof(UserManager), 1, file);
        fclose(file);
    }
}

int getUserRolePermission(UserRole role, const char *function) {
    switch (role) {
        case USER_ADMIN:
            return 1;
        case USER_MANAGER:
            if (strcmp(function, "user_management") == 0) return 0;
            return 1;
        case USER_WAITER:
            if (strcmp(function, "table_management") == 0 ||
                strcmp(function, "order_service") == 0 ||
                strcmp(function, "order_query") == 0) return 1;
            return 0;
        case USER_CASHIER:
            if (strcmp(function, "order_service") == 0 ||
                strcmp(function, "order_query") == 0 ||
                strcmp(function, "data_statistics") == 0) return 1;
            return 0;
        default:
            return 0;
    }
}

void displayUserRole(UserRole role) {
    switch (role) {
        case USER_ADMIN:
            printf("系统管理员");
            break;
        case USER_MANAGER:
            printf("经理");
            break;
        case USER_WAITER:
            printf("服务员");
            break;
        case USER_CASHIER:
            printf("收银员");
            break;
        default:
            printf("未知角色");
    }
}

void changePassword() {
    char username[MAX_USERNAME_LENGTH];
    char oldPassword[MAX_PASSWORD_LENGTH];
    char newPassword[MAX_PASSWORD_LENGTH];
    char confirmPassword[MAX_PASSWORD_LENGTH];
    
    printf("\n========================================\n");
    printf("           修改密码                    \n");
    printf("========================================\n");
    
    printf("请输入用户名: ");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';
    
    printf("请输入旧密码: ");
    fgets(oldPassword, sizeof(oldPassword), stdin);
    oldPassword[strcspn(oldPassword, "\n")] = '\0';
    
    int userIndex = -1;
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, username) == 0 &&
            strcmp(userManager.users[i].password, oldPassword) == 0) {
            userIndex = i;
            break;
        }
    }
    
    if (userIndex == -1) {
        printf("用户名或密码错误！\n");
        pauseScreen();
        return;
    }
    
    printf("请输入新密码: ");
    fgets(newPassword, sizeof(newPassword), stdin);
    newPassword[strcspn(newPassword, "\n")] = '\0';
    
    printf("请确认新密码: ");
    fgets(confirmPassword, sizeof(confirmPassword), stdin);
    confirmPassword[strcspn(confirmPassword, "\n")] = '\0';
    
    if (strcmp(newPassword, confirmPassword) != 0) {
        printf("两次输入的密码不一致！\n");
        pauseScreen();
        return;
    }
    
    strcpy(userManager.users[userIndex].password, newPassword);
    saveUserData();
    printf("密码修改成功！\n");
    pauseScreen();
}

void userManagement() {
    int choice;
    while (1) {
        clearScreen();
        printf("\n========================================\n");
        printf("           用户管理                    \n");
        printf("========================================\n");
        printf("1. 查看所有用户\n");
        printf("2. 添加用户\n");
        printf("3. 删除用户\n");
        printf("4. 锁定用户\n");
        printf("5. 解锁用户\n");
        printf("0. 返回上级菜单\n");
        printf("========================================\n");
        printf("请选择功能: ");
        
        scanf("%d", &choice);
        getchar();
        
        switch (choice) {
            case 1:
                displayAllUsers();
                break;
            case 2:
                registerUser();
                break;
            case 3: {
                char username[MAX_USERNAME_LENGTH];
                printf("请输入要删除的用户名: ");
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';
                deleteUser(username);
                break;
            }
            case 4: {
                char username[MAX_USERNAME_LENGTH];
                printf("请输入要锁定的用户名: ");
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';
                lockUser(username);
                break;
            }
            case 5: {
                char username[MAX_USERNAME_LENGTH];
                printf("请输入要解锁的用户名: ");
                fgets(username, sizeof(username), stdin);
                username[strcspn(username, "\n")] = '\0';
                unlockUser(username);
                break;
            }
            case 0:
                return;
            default:
                printf("无效选择，请重新输入！\n");
                pauseScreen();
        }
    }
}

void registerUser() {
    if (userManager.userCount >= MAX_USERS) {
        printf("用户数量已达上限！\n");
        pauseScreen();
        return;
    }
    
    User newUser;
    printf("\n========================================\n");
    printf("           添加新用户                  \n");
    printf("========================================\n");
    
    printf("请输入用户名: ");
    fgets(newUser.username, sizeof(newUser.username), stdin);
    newUser.username[strcspn(newUser.username, "\n")] = '\0';
    
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, newUser.username) == 0) {
            printf("用户名已存在！\n");
            pauseScreen();
            return;
        }
    }
    
    printf("请输入密码: ");
    fgets(newUser.password, sizeof(newUser.password), stdin);
    newUser.password[strcspn(newUser.password, "\n")] = '\0';
    
    printf("请选择用户角色:\n");
    printf("1. 系统管理员\n");
    printf("2. 经理\n");
    printf("3. 服务员\n");
    printf("4. 收银员\n");
    printf("请选择: ");
    
    int roleChoice;
    scanf("%d", &roleChoice);
    getchar();
    
    switch (roleChoice) {
        case 1:
            newUser.role = USER_ADMIN;
            break;
        case 2:
            newUser.role = USER_MANAGER;
            break;
        case 3:
            newUser.role = USER_WAITER;
            break;
        case 4:
            newUser.role = USER_CASHIER;
            break;
        default:
            printf("无效选择，默认设置为服务员\n");
            newUser.role = USER_WAITER;
    }
    
    newUser.isActive = 1;
    strcpy(newUser.lastLoginTime, "从未登录");
    
    userManager.users[userManager.userCount] = newUser;
    userManager.userCount++;
    
    saveUserData();
    printf("用户添加成功！\n");
    pauseScreen();
}

void displayAllUsers() {
    clearScreen();
    printf("\n========================================\n");
    printf("           用户列表                    \n");
    printf("========================================\n");
    printf("%-15s %-10s %-10s %-20s\n", "用户名", "角色", "状态", "最后登录时间");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < userManager.userCount; i++) {
        printf("%-15s ", userManager.users[i].username);
        displayUserRole(userManager.users[i].role);
        printf(" %-10s %-20s\n", 
               userManager.users[i].isActive ? "活跃" : "锁定",
               userManager.users[i].lastLoginTime);
    }
    
    pauseScreen();
}

void lockUser(const char *username) {
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, username) == 0) {
            userManager.users[i].isActive = 0;
            saveUserData();
            printf("用户 %s 已被锁定！\n", username);
            pauseScreen();
            return;
        }
    }
    printf("用户 %s 不存在！\n", username);
    pauseScreen();
}

void unlockUser(const char *username) {
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, username) == 0) {
            userManager.users[i].isActive = 1;
            saveUserData();
            printf("用户 %s 已被解锁！\n", username);
            pauseScreen();
            return;
        }
    }
    printf("用户 %s 不存在！\n", username);
    pauseScreen();
}

void deleteUser(const char *username) {
    for (int i = 0; i < userManager.userCount; i++) {
        if (strcmp(userManager.users[i].username, username) == 0) {
            for (int j = i; j < userManager.userCount - 1; j++) {
                userManager.users[j] = userManager.users[j + 1];
            }
            userManager.userCount--;
            saveUserData();
            printf("用户 %s 已被删除！\n", username);
            pauseScreen();
            return;
        }
    }
    printf("用户 %s 不存在！\n", username);
    pauseScreen();
}