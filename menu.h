#ifndef MENU_H
#define MENU_H

#define MAX_DISHES 200
#define MAX_DISH_NAME 50
#define MAX_DESCRIPTION 100
#define MAX_CATEGORY_NAME 20
#define MAX_CATEGORIES 20

typedef enum {
    DISH_AVAILABLE,
    DISH_UNAVAILABLE,
    DISH_SEASONAL,
    DISH_SPECIAL
} DishStatus;

typedef struct {
    int dishId;
    char name[MAX_DISH_NAME];
    char description[MAX_DESCRIPTION];
    char category[MAX_CATEGORY_NAME];
    float price;
    DishStatus status;
    int preparationTime;
    int popularity;
    int stockQuantity;
    int soldToday;
} Dish;

typedef struct {
    char name[MAX_CATEGORY_NAME];
    int dishCount;
    int isActive;
} Category;

typedef struct {
    Dish dishes[MAX_DISHES];
    int dishCount;
    Category categories[MAX_CATEGORIES];
    int categoryCount;
} MenuManager;

extern MenuManager menuManager;

void initializeMenu();
void displayAllDishes();
void displayDishesByCategory();
void addDish();
void modifyDish();
void deleteDish();
void searchDish();
void displayDishDetails(int dishId);
void displayDishStatus(DishStatus status);
void loadMenuData();
void saveMenuData();
void addCategory();
void removeCategory();
void displayAllCategories();
Dish* findDishById(int dishId);
Dish* findDishByName(const char* name);
void updateDishStock(int dishId, int quantity);
void updateDishPopularity(int dishId);
void displayPopularDishes();
void displayDailySpecials();
void generateDailyReport();
void exportMenuToFile();
void importMenuFromFile();
int isDishAvailable(int dishId);
void setDishSpecialPrice(int dishId, float specialPrice);
void resetDishPrices();

#endif