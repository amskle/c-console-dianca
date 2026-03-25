#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "utils.h"

MenuManager menuManager = {0};

void initializeMenu() {
    loadMenuData();
    if (menuManager.dishCount == 0) {
        strcpy(menuManager.categories[0].name, "热菜");
        menuManager.categories[0].dishCount = 0;
        menuManager.categories[0].isActive = 1;
        
        strcpy(menuManager.categories[1].name, "凉菜");
        menuManager.categories[1].dishCount = 0;
        menuManager.categories[1].isActive = 1;
        
        strcpy(menuManager.categories[2].name, "汤类");
        menuManager.categories[2].dishCount = 0;
        menuManager.categories[2].isActive = 1;
        
        strcpy(menuManager.categories[3].name, "主食");
        menuManager.categories[3].dishCount = 0;
        menuManager.categories[3].isActive = 1;
        
        strcpy(menuManager.categories[4].name, "饮品");
        menuManager.categories[4].dishCount = 0;
        menuManager.categories[4].isActive = 1;
        
        menuManager.categoryCount = 5;
        
        Dish sampleDishes[] = {
            {1, "宫保鸡丁", "经典川菜，口感鲜美", "热菜", 28.0, DISH_AVAILABLE, 15, 0, 50, 0},
            {2, "麻婆豆腐", "四川传统名菜", "热菜", 18.0, DISH_AVAILABLE, 12, 0, 30, 0},
            {3, "糖醋里脊", "酸甜可口", "热菜", 32.0, DISH_AVAILABLE, 20, 0, 25, 0},
            {4, "拍黄瓜", "清爽开胃", "凉菜", 8.0, DISH_AVAILABLE, 5, 0, 100, 0},
            {5, "西红柿鸡蛋汤", "家常汤品", "汤类", 12.0, DISH_AVAILABLE, 8, 0, 40, 0}
        };
        
        for (int i = 0; i < 5; i++) {
            menuManager.dishes[i] = sampleDishes[i];
        }
        menuManager.dishCount = 5;
        
        saveMenuData();
    }
}

void displayAllDishes() {
    clearScreen();
    printf("\n========================================\n");
    printf("           菜单列表                    \n");
    printf("========================================\n");
    printf("%-4s %-20s %-10s %-8s %-10s %-8s %-6s\n", 
           "ID", "菜名", "类别", "价格", "状态", "库存", "销量");
    printf("------------------------------------------------------------------------\n");
    
    for (int i = 0; i < menuManager.dishCount; i++) {
        printf("%-4d %-20s %-10s %-8.2f ", 
               menuManager.dishes[i].dishId,
               menuManager.dishes[i].name,
               menuManager.dishes[i].category,
               menuManager.dishes[i].price);
        
        displayDishStatus(menuManager.dishes[i].status);
        printf(" %-8d %-6d\n", 
               menuManager.dishes[i].stockQuantity,
               menuManager.dishes[i].soldToday);
    }
    
    printf("\n总计菜品: %d 道\n", menuManager.dishCount);
    pauseScreen();
}

void displayDishStatus(DishStatus status) {
    switch (status) {
        case DISH_AVAILABLE:
            printf("可供应");
            break;
        case DISH_UNAVAILABLE:
            printf("缺货  ");
            break;
        case DISH_SEASONAL:
            printf("时令菜");
            break;
        case DISH_SPECIAL:
            printf("特色菜");
            break;
        default:
            printf("未知  ");
    }
}

void displayDishesByCategory() {
    printf("\n========================================\n");
    printf("           分类菜单                    \n");
    printf("========================================\n");
    
    for (int i = 0; i < menuManager.categoryCount; i++) {
        if (!menuManager.categories[i].isActive) continue;
        
        printf("\n【%s】\n", menuManager.categories[i].name);
        printf("%-4s %-20s %-8s %-10s %-8s\n", 
               "ID", "菜名", "价格", "状态", "库存");
        printf("------------------------------------------------\n");
        
        int categoryDishCount = 0;
        for (int j = 0; j < menuManager.dishCount; j++) {
            if (strcmp(menuManager.dishes[j].category, menuManager.categories[i].name) == 0) {
                printf("%-4d %-20s %-8.2f ", 
                       menuManager.dishes[j].dishId,
                       menuManager.dishes[j].name,
                       menuManager.dishes[j].price);
                
                displayDishStatus(menuManager.dishes[j].status);
                printf(" %-8d\n", menuManager.dishes[j].stockQuantity);
                categoryDishCount++;
            }
        }
        
        if (categoryDishCount == 0) {
            printf("该分类暂无菜品\n");
        }
    }
    
    pauseScreen();
}

void addDish() {
    if (menuManager.dishCount >= MAX_DISHES) {
        printf("菜品数量已达上限！\n");
        pauseScreen();
        return;
    }
    
    Dish newDish;
    printf("\n========================================\n");
    printf("           添加新菜品                  \n");
    printf("========================================\n");
    
    printf("请输入菜品ID: ");
    scanf("%d", &newDish.dishId);
    getchar();
    
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (menuManager.dishes[i].dishId == newDish.dishId) {
            printf("菜品ID已存在！\n");
            pauseScreen();
            return;
        }
    }
    
    printf("请输入菜品名称: ");
    fgets(newDish.name, sizeof(newDish.name), stdin);
    newDish.name[strcspn(newDish.name, "\n")] = '\0';
    
    printf("请输入菜品描述: ");
    fgets(newDish.description, sizeof(newDish.description), stdin);
    newDish.description[strcspn(newDish.description, "\n")] = '\0';
    
    printf("请选择菜品类别:\n");
    for (int i = 0; i < menuManager.categoryCount; i++) {
        if (menuManager.categories[i].isActive) {
            printf("%d. %s\n", i + 1, menuManager.categories[i].name);
        }
    }
    
    int categoryChoice;
    printf("请选择: ");
    scanf("%d", &categoryChoice);
    getchar();
    
    if (categoryChoice < 1 || categoryChoice > menuManager.categoryCount) {
        printf("无效的分类选择！\n");
        pauseScreen();
        return;
    }
    
    strcpy(newDish.category, menuManager.categories[categoryChoice - 1].name);
    
    printf("请输入菜品价格: ");
    scanf("%f", &newDish.price);
    getchar();
    
    printf("请输入制作时间(分钟): ");
    scanf("%d", &newDish.preparationTime);
    getchar();
    
    printf("请输入库存数量: ");
    scanf("%d", &newDish.stockQuantity);
    getchar();
    
    newDish.status = DISH_AVAILABLE;
    newDish.popularity = 0;
    newDish.soldToday = 0;
    
    menuManager.dishes[menuManager.dishCount] = newDish;
    menuManager.dishCount++;
    
    saveMenuData();
    printf("菜品添加成功！\n");
    pauseScreen();
}

void modifyDish() {
    int dishId;
    printf("\n========================================\n");
    printf("           修改菜品                    \n");
    printf("========================================\n");
    
    printf("请输入要修改的菜品ID: ");
    scanf("%d", &dishId);
    getchar();
    
    Dish* dish = findDishById(dishId);
    if (!dish) {
        printf("菜品不存在！\n");
        pauseScreen();
        return;
    }
    
    printf("当前菜品信息:\n");
    printf("ID: %d\n", dish->dishId);
    printf("名称: %s\n", dish->name);
    printf("描述: %s\n", dish->description);
    printf("类别: %s\n", dish->category);
    printf("价格: %.2f\n", dish->price);
    printf("库存: %d\n", dish->stockQuantity);
    
    printf("\n选择要修改的内容:\n");
    printf("1. 名称\n");
    printf("2. 描述\n");
    printf("3. 价格\n");
    printf("4. 状态\n");
    printf("5. 库存\n");
    printf("0. 返回\n");
    
    int choice;
    printf("请选择: ");
    scanf("%d", &choice);
    getchar();
    
    switch (choice) {
        case 1:
            printf("请输入新名称: ");
            fgets(dish->name, sizeof(dish->name), stdin);
            dish->name[strcspn(dish->name, "\n")] = '\0';
            break;
        case 2:
            printf("请输入新描述: ");
            fgets(dish->description, sizeof(dish->description), stdin);
            dish->description[strcspn(dish->description, "\n")] = '\0';
            break;
        case 3:
            printf("请输入新价格: ");
            scanf("%f", &dish->price);
            getchar();
            break;
        case 4:
            printf("请选择新状态:\n");
            printf("1. 可供应\n");
            printf("2. 缺货\n");
            printf("3. 时令菜\n");
            printf("4. 特色菜\n");
            
            int statusChoice;
            scanf("%d", &statusChoice);
            getchar();
            
            switch (statusChoice) {
                case 1:
                    dish->status = DISH_AVAILABLE;
                    break;
                case 2:
                    dish->status = DISH_UNAVAILABLE;
                    break;
                case 3:
                    dish->status = DISH_SEASONAL;
                    break;
                case 4:
                    dish->status = DISH_SPECIAL;
                    break;
                default:
                    printf("无效选择！\n");
                    pauseScreen();
                    return;
            }
            break;
        case 5:
            printf("请输入新库存数量: ");
            scanf("%d", &dish->stockQuantity);
            getchar();
            break;
        case 0:
            return;
        default:
            printf("无效选择！\n");
            pauseScreen();
            return;
    }
    
    saveMenuData();
    printf("菜品修改成功！\n");
    pauseScreen();
}

void deleteDish() {
    int dishId;
    printf("\n========================================\n");
    printf("           删除菜品                    \n");
    printf("========================================\n");
    
    printf("请输入要删除的菜品ID: ");
    scanf("%d", &dishId);
    getchar();
    
    int dishIndex = -1;
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (menuManager.dishes[i].dishId == dishId) {
            dishIndex = i;
            break;
        }
    }
    
    if (dishIndex == -1) {
        printf("菜品不存在！\n");
        pauseScreen();
        return;
    }
    
    printf("确认删除菜品 \"%s\" 吗？(y/n): ", menuManager.dishes[dishIndex].name);
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = dishIndex; i < menuManager.dishCount - 1; i++) {
            menuManager.dishes[i] = menuManager.dishes[i + 1];
        }
        menuManager.dishCount--;
        
        saveMenuData();
        printf("菜品删除成功！\n");
    } else {
        printf("删除操作已取消\n");
    }
    
    pauseScreen();
}

void searchDish() {
    char keyword[MAX_DISH_NAME];
    printf("\n========================================\n");
    printf("           搜索菜品                    \n");
    printf("========================================\n");
    
    printf("请输入搜索关键词: ");
    fgets(keyword, sizeof(keyword), stdin);
    keyword[strcspn(keyword, "\n")] = '\0';
    
    printf("\n搜索结果:\n");
    printf("%-4s %-20s %-10s %-8s %-10s\n", 
           "ID", "菜名", "类别", "价格", "状态");
    printf("-----------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (strstr(menuManager.dishes[i].name, keyword) != NULL ||
            strstr(menuManager.dishes[i].description, keyword) != NULL ||
            strstr(menuManager.dishes[i].category, keyword) != NULL) {
            
            printf("%-4d %-20s %-10s %-8.2f ", 
                   menuManager.dishes[i].dishId,
                   menuManager.dishes[i].name,
                   menuManager.dishes[i].category,
                   menuManager.dishes[i].price);
            
            displayDishStatus(menuManager.dishes[i].status);
            printf("\n");
            found++;
        }
    }
    
    if (found == 0) {
        printf("未找到相关菜品\n");
    } else {
        printf("\n共找到 %d 道菜品\n", found);
    }
    
    pauseScreen();
}

void displayDishDetails(int dishId) {
    Dish* dish = findDishById(dishId);
    if (!dish) {
        printf("菜品不存在！\n");
        return;
    }
    
    printf("\n========================================\n");
    printf("        菜品详细信息                   \n");
    printf("========================================\n");
    printf("菜品ID: %d\n", dish->dishId);
    printf("菜品名称: %s\n", dish->name);
    printf("菜品描述: %s\n", dish->description);
    printf("菜品类别: %s\n", dish->category);
    printf("菜品价格: %.2f 元\n", dish->price);
    printf("制作时间: %d 分钟\n", dish->preparationTime);
    printf("库存数量: %d\n", dish->stockQuantity);
    printf("今日销量: %d\n", dish->soldToday);
    printf("人气指数: %d\n", dish->popularity);
    printf("菜品状态: ");
    displayDishStatus(dish->status);
    printf("\n");
    printf("========================================\n");
}

Dish* findDishById(int dishId) {
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (menuManager.dishes[i].dishId == dishId) {
            return &menuManager.dishes[i];
        }
    }
    return NULL;
}

Dish* findDishByName(const char* name) {
    for (int i = 0; i < menuManager.dishCount; i++) {
        if (strcmp(menuManager.dishes[i].name, name) == 0) {
            return &menuManager.dishes[i];
        }
    }
    return NULL;
}

void updateDishStock(int dishId, int quantity) {
    Dish* dish = findDishById(dishId);
    if (dish) {
        dish->stockQuantity -= quantity;
        if (dish->stockQuantity < 0) {
            dish->stockQuantity = 0;
            dish->status = DISH_UNAVAILABLE;
        }
        dish->soldToday += quantity;
        saveMenuData();
    }
}

void updateDishPopularity(int dishId) {
    Dish* dish = findDishById(dishId);
    if (dish) {
        dish->popularity++;
        saveMenuData();
    }
}

void displayPopularDishes() {
    clearScreen();
    printf("\n========================================\n");
    printf("           热门菜品排行                \n");
    printf("========================================\n");
    
    Dish tempDishes[MAX_DISHES];
    for (int i = 0; i < menuManager.dishCount; i++) {
        tempDishes[i] = menuManager.dishes[i];
    }
    
    for (int i = 0; i < menuManager.dishCount - 1; i++) {
        for (int j = i + 1; j < menuManager.dishCount; j++) {
            if (tempDishes[i].soldToday < tempDishes[j].soldToday) {
                Dish temp = tempDishes[i];
                tempDishes[i] = tempDishes[j];
                tempDishes[j] = temp;
            }
        }
    }
    
    printf("%-4s %-20s %-8s %-8s %-8s\n", 
           "排名", "菜名", "价格", "今日销量", "人气");
    printf("-----------------------------------------------\n");
    
    int displayCount = menuManager.dishCount > 10 ? 10 : menuManager.dishCount;
    for (int i = 0; i < displayCount; i++) {
        printf("%-4d %-20s %-8.2f %-8d %-8d\n", 
               i + 1,
               tempDishes[i].name,
               tempDishes[i].price,
               tempDishes[i].soldToday,
               tempDishes[i].popularity);
    }
    
    pauseScreen();
}

int isDishAvailable(int dishId) {
    Dish* dish = findDishById(dishId);
    if (!dish) return 0;
    
    return (dish->status == DISH_AVAILABLE || dish->status == DISH_SPECIAL) && 
           dish->stockQuantity > 0;
}

void loadMenuData() {
    FILE *file = fopen("data/menu.dat", "rb");
    if (file) {
        fread(&menuManager, sizeof(MenuManager), 1, file);
        fclose(file);
    }
}

void saveMenuData() {
    FILE *file = fopen("data/menu.dat", "wb");
    if (file) {
        fwrite(&menuManager, sizeof(MenuManager), 1, file);
        fclose(file);
    }
}