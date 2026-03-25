#ifndef LOGIN_H
#define LOGIN_H

#define MAX_USERNAME_LENGTH 20
#define MAX_PASSWORD_LENGTH 20
#define MAX_USERS 10

typedef enum {
    USER_ADMIN,
    USER_MANAGER,
    USER_WAITER,
    USER_CASHIER
} UserRole;

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    UserRole role;
    int isActive;
    char lastLoginTime[20];
} User;

typedef struct {
    User users[MAX_USERS];
    int userCount;
} UserManager;

extern UserManager userManager;

int login(User *currentUser);
void registerUser();
void displayLoginMenu();
int authenticateUser(const char *username, const char *password, User *user);
void loadUserData();
void saveUserData();
int getUserRolePermission(UserRole role, const char *function);
void changePassword();
void userManagement();
void displayUserRole(UserRole role);
void lockUser(const char *username);
void unlockUser(const char *username);
void deleteUser(const char *username);
void displayAllUsers();

#endif