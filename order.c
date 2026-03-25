#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "order.h"
#include "table.h"
#include "menu.h"
#include "utils.h"

OrderManager orderManager = {0};

void initializeOrderSystem() {
    loadOrderData();
    if (orderManager.orderCount == 0) {
        orderManager.currentOrderId = 1;
    }
    orderManager.currentOrder = NULL;
}

void createOrder() {
    int tableNumber;
    printf("\n========================================\n");
    printf("           创建新订单                  \n");
    printf("========================================\n");
    
    printf("请输入台桌号: ");
    scanf("%d", &tableNumber);
    getchar();
    
    if (tableNumber < 1 || tableNumber > tableManager.tableCount) {
        printf("无效的台桌号！\n");
        pauseScreen();
        return;
    }
    
    if (!isTableAvailable(tableNumber) && 
        tableManager.tables[tableNumber - 1].status != TABLE_OCCUPIED) {
        printf("该台桌当前不可用！\n");
        pauseScreen();
        return;
    }
    
    if (orderManager.orderCount >= MAX_ORDERS) {
        printf("订单数量已达上限！\n");
        pauseScreen();
        return;
    }
    
    Order* newOrder = &orderManager.orders[orderManager.orderCount];
    newOrder->orderId = orderManager.currentOrderId++;
    newOrder->tableNumber = tableNumber;
    newOrder->itemCount = 0;
    newOrder->status = ORDER_PENDING;
    time(&newOrder->orderTime);
    newOrder->servedTime = 0;
    newOrder->totalAmount = 0.0;
    newOrder->discountAmount = 0.0;
    newOrder->finalAmount = 0.0;
    
    strcpy(newOrder->customerName, 
           tableManager.tables[tableNumber - 1].customerName);
    
    printf("请输入服务员姓名: ");
    fgets(newOrder->waiterName, sizeof(newOrder->waiterName), stdin);
    newOrder->waiterName[strcspn(newOrder->waiterName, "\n")] = '\0';
    
    printf("请输入备注 (可选): ");
    fgets(newOrder->notes, sizeof(newOrder->notes), stdin);
    newOrder->notes[strcspn(newOrder->notes, "\n")] = '\0';
    
    orderManager.orderCount++;
    orderManager.currentOrder = newOrder;
    
    tableManager.tables[tableNumber - 1].currentOrderId = newOrder->orderId;
    
    printf("订单创建成功！订单号: %d\n", newOrder->orderId);
    pauseScreen();
}

void addDishToOrder() {
    if (!orderManager.currentOrder) {
        printf("请先创建订单！\n");
        pauseScreen();
        return;
    }
    
    if (orderManager.currentOrder->itemCount >= MAX_ORDER_ITEMS) {
        printf("订单菜品数量已达上限！\n");
        pauseScreen();
        return;
    }
    
    int dishId, quantity;
    printf("\n========================================\n");
    printf("           添加菜品到订单              \n");
    printf("========================================\n");
    
    printf("当前订单: %d (台桌 %d)\n", 
           orderManager.currentOrder->orderId,
           orderManager.currentOrder->tableNumber);
    
    printf("请输入菜品ID: ");
    scanf("%d", &dishId);
    getchar();
    
    Dish* dish = findDishById(dishId);
    if (!dish) {
        printf("菜品不存在！\n");
        pauseScreen();
        return;
    }
    
    if (!isDishAvailable(dishId)) {
        printf("该菜品当前不可供应！\n");
        pauseScreen();
        return;
    }
    
    printf("菜品: %s\n", dish->name);
    printf("价格: %.2f 元\n", dish->price);
    printf("库存: %d\n", dish->stockQuantity);
    
    printf("请输入数量: ");
    scanf("%d", &quantity);
    getchar();
    
    if (quantity <= 0) {
        printf("数量必须大于0！\n");
        pauseScreen();
        return;
    }
    
    if (quantity > dish->stockQuantity) {
        printf("库存不足！当前库存: %d\n", dish->stockQuantity);
        pauseScreen();
        return;
    }
    
    OrderItem* item = &orderManager.currentOrder->items[orderManager.currentOrder->itemCount];
    item->dishId = dishId;
    strcpy(item->dishName, dish->name);
    item->quantity = quantity;
    item->unitPrice = dish->price;
    item->totalPrice = dish->price * quantity;
    
    printf("特殊要求 (可选): ");
    fgets(item->specialRequest, sizeof(item->specialRequest), stdin);
    item->specialRequest[strcspn(item->specialRequest, "\n")] = '\0';
    
    orderManager.currentOrder->itemCount++;
    calculateOrderTotal(orderManager.currentOrder);
    
    printf("菜品添加成功！\n");
    printf("当前订单总额: %.2f 元\n", orderManager.currentOrder->totalAmount);
    pauseScreen();
}

void removeDishFromOrder() {
    if (!orderManager.currentOrder) {
        printf("请先创建订单！\n");
        pauseScreen();
        return;
    }
    
    if (orderManager.currentOrder->itemCount == 0) {
        printf("订单中没有菜品！\n");
        pauseScreen();
        return;
    }
    
    printf("\n========================================\n");
    printf("           删除订单菜品                \n");
    printf("========================================\n");
    
    printf("当前订单菜品:\n");
    printf("%-4s %-20s %-6s %-8s %-10s\n", 
           "序号", "菜名", "数量", "单价", "小计");
    printf("-----------------------------------------------\n");
    
    for (int i = 0; i < orderManager.currentOrder->itemCount; i++) {
        OrderItem* item = &orderManager.currentOrder->items[i];
        printf("%-4d %-20s %-6d %-8.2f %-10.2f\n", 
               i + 1, item->dishName, item->quantity, 
               item->unitPrice, item->totalPrice);
    }
    
    int itemIndex;
    printf("\n请输入要删除的菜品序号: ");
    scanf("%d", &itemIndex);
    getchar();
    
    if (itemIndex < 1 || itemIndex > orderManager.currentOrder->itemCount) {
        printf("无效的序号！\n");
        pauseScreen();
        return;
    }
    
    itemIndex--;
    
    printf("确认删除 \"%s\" 吗？(y/n): ", 
           orderManager.currentOrder->items[itemIndex].dishName);
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        for (int i = itemIndex; i < orderManager.currentOrder->itemCount - 1; i++) {
            orderManager.currentOrder->items[i] = orderManager.currentOrder->items[i + 1];
        }
        orderManager.currentOrder->itemCount--;
        calculateOrderTotal(orderManager.currentOrder);
        
        printf("菜品删除成功！\n");
        printf("当前订单总额: %.2f 元\n", orderManager.currentOrder->totalAmount);
    } else {
        printf("删除操作已取消\n");
    }
    
    pauseScreen();
}

void viewCurrentOrder() {
    if (!orderManager.currentOrder) {
        printf("当前没有活动订单！\n");
        pauseScreen();
        return;
    }
    
    clearScreen();
    printf("\n========================================\n");
    printf("           当前订单详情                \n");
    printf("========================================\n");
    
    Order* order = orderManager.currentOrder;
    
    printf("订单号: %d\n", order->orderId);
    printf("台桌号: %d\n", order->tableNumber);
    printf("客户姓名: %s\n", order->customerName);
    printf("服务员: %s\n", order->waiterName);
    printf("订单状态: ");
    displayOrderStatus(order->status);
    printf("\n");
    
    struct tm *timeinfo = localtime(&order->orderTime);
    printf("下单时间: %04d-%02d-%02d %02d:%02d:%02d\n",
           timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
           timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    
    if (strlen(order->notes) > 0) {
        printf("备注: %s\n", order->notes);
    }
    
    printf("\n菜品清单:\n");
    printf("%-4s %-20s %-6s %-8s %-10s %-15s\n", 
           "序号", "菜名", "数量", "单价", "小计", "特殊要求");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < order->itemCount; i++) {
        OrderItem* item = &order->items[i];
        printf("%-4d %-20s %-6d %-8.2f %-10.2f %-15s\n", 
               i + 1, item->dishName, item->quantity, 
               item->unitPrice, item->totalPrice, item->specialRequest);
    }
    
    printf("--------------------------------------------------------------------\n");
    printf("菜品总额: %.2f 元\n", order->totalAmount);
    if (order->discountAmount > 0) {
        printf("折扣金额: %.2f 元\n", order->discountAmount);
    }
    printf("实付金额: %.2f 元\n", order->finalAmount);
    
    pauseScreen();
}

void submitOrder() {
    if (!orderManager.currentOrder) {
        printf("请先创建订单！\n");
        pauseScreen();
        return;
    }
    
    if (orderManager.currentOrder->itemCount == 0) {
        printf("订单中没有菜品，无法提交！\n");
        pauseScreen();
        return;
    }
    
    printf("\n========================================\n");
    printf("           提交订单                    \n");
    printf("========================================\n");
    
    printf("订单号: %d\n", orderManager.currentOrder->orderId);
    printf("台桌号: %d\n", orderManager.currentOrder->tableNumber);
    printf("菜品数量: %d\n", orderManager.currentOrder->itemCount);
    printf("订单总额: %.2f 元\n", orderManager.currentOrder->totalAmount);
    
    printf("\n确认提交订单吗？(y/n): ");
    char confirm;
    scanf("%c", &confirm);
    getchar();
    
    if (confirm == 'y' || confirm == 'Y') {
        orderManager.currentOrder->status = ORDER_CONFIRMED;
        
        for (int i = 0; i < orderManager.currentOrder->itemCount; i++) {
            OrderItem* item = &orderManager.currentOrder->items[i];
            updateDishStock(item->dishId, item->quantity);
            updateDishPopularity(item->dishId);
        }
        
        int tableIndex = orderManager.currentOrder->tableNumber - 1;
        tableManager.tables[tableIndex].currentBill += orderManager.currentOrder->finalAmount;
        
        saveOrderData();
        saveTableData();
        
        printf("订单提交成功！订单已发送到厨房\n");
        printOrderReceipt(orderManager.currentOrder);
        
        orderManager.currentOrder = NULL;
    } else {
        printf("订单提交已取消\n");
    }
    
    pauseScreen();
}

void calculateOrderTotal(Order* order) {
    order->totalAmount = 0.0;
    for (int i = 0; i < order->itemCount; i++) {
        order->totalAmount += order->items[i].totalPrice;
    }
    order->finalAmount = order->totalAmount - order->discountAmount;
}

void displayOrderStatus(OrderStatus status) {
    switch (status) {
        case ORDER_PENDING:
            printf("待确认");
            break;
        case ORDER_CONFIRMED:
            printf("已确认");
            break;
        case ORDER_PREPARING:
            printf("制作中");
            break;
        case ORDER_READY:
            printf("待取餐");
            break;
        case ORDER_SERVED:
            printf("已上菜");
            break;
        case ORDER_CANCELLED:
            printf("已取消");
            break;
        case ORDER_COMPLETED:
            printf("已完成");
            break;
        default:
            printf("未知状态");
    }
}

void printOrderReceipt(Order* order) {
    printf("\n========================================\n");
    printf("           订单小票                    \n");
    printf("========================================\n");
    printf("订单号: %d                台桌: %d\n", order->orderId, order->tableNumber);
    printf("客户: %s\n", order->customerName);
    printf("服务员: %s\n", order->waiterName);
    
    struct tm *timeinfo = localtime(&order->orderTime);
    printf("时间: %04d-%02d-%02d %02d:%02d\n",
           timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
           timeinfo->tm_hour, timeinfo->tm_min);
    
    printf("----------------------------------------\n");
    for (int i = 0; i < order->itemCount; i++) {
        OrderItem* item = &order->items[i];
        printf("%-20s %2d x %6.2f = %8.2f\n", 
               item->dishName, item->quantity, 
               item->unitPrice, item->totalPrice);
        if (strlen(item->specialRequest) > 0) {
            printf("  备注: %s\n", item->specialRequest);
        }
    }
    printf("----------------------------------------\n");
    printf("合计: %.2f 元\n", order->finalAmount);
    printf("========================================\n");
}

void displayAllOrders() {
    clearScreen();
    printf("\n========================================\n");
    printf("           所有订单                    \n");
    printf("========================================\n");
    
    if (orderManager.orderCount == 0) {
        printf("暂无订单记录\n");
        pauseScreen();
        return;
    }
    
    printf("%-8s %-8s %-15s %-10s %-10s %-15s\n", 
           "订单号", "台桌", "客户", "状态", "金额", "下单时间");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        struct tm *timeinfo = localtime(&order->orderTime);
        
        printf("%-8d %-8d %-15s ", 
               order->orderId, order->tableNumber, order->customerName);
        
        displayOrderStatus(order->status);
        printf(" %-10.2f %02d:%02d\n", 
               order->finalAmount, timeinfo->tm_hour, timeinfo->tm_min);
    }
    
    printf("\n总订单数: %d\n", orderManager.orderCount);
    pauseScreen();
}

void checkout() {
    int tableNumber;
    printf("\n========================================\n");
    printf("           结账                        \n");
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
    Table* table = &tableManager.tables[tableIndex];
    
    if (table->status != TABLE_OCCUPIED) {
        printf("该台桌当前没有客户！\n");
        pauseScreen();
        return;
    }
    
    printf("台桌 %d 结账信息:\n", tableNumber);
    printf("客户姓名: %s\n", table->customerName);
    printf("消费金额: %.2f 元\n", table->currentBill);
    
    time_t now;
    time(&now);
    double duration = difftime(now, table->occupiedTime);
    printf("用餐时长: %.0f 分钟\n", duration / 60);
    
    printf("\n支付方式:\n");
    printf("1. 现金\n");
    printf("2. 银行卡\n");
    printf("3. 微信支付\n");
    printf("4. 支付宝\n");
    printf("请选择: ");
    
    int paymentMethod;
    scanf("%d", &paymentMethod);
    getchar();
    
    char paymentMethodStr[20];
    switch (paymentMethod) {
        case 1:
            strcpy(paymentMethodStr, "现金");
            break;
        case 2:
            strcpy(paymentMethodStr, "银行卡");
            break;
        case 3:
            strcpy(paymentMethodStr, "微信支付");
            break;
        case 4:
            strcpy(paymentMethodStr, "支付宝");
            break;
        default:
            strcpy(paymentMethodStr, "现金");
    }
    
    printf("\n========================================\n");
    printf("           结账小票                    \n");
    printf("========================================\n");
    printf("台桌: %d\n", tableNumber);
    printf("客户: %s\n", table->customerName);
    printf("消费金额: %.2f 元\n", table->currentBill);
    printf("支付方式: %s\n", paymentMethodStr);
    
    struct tm *timeinfo = localtime(&now);
    printf("结账时间: %04d-%02d-%02d %02d:%02d:%02d\n",
           timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
           timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    
    printf("用餐时长: %.0f 分钟\n", duration / 60);
    printf("========================================\n");
    printf("感谢您的光临！\n");
    
    if (table->currentOrderId > 0) {
        Order* order = findOrderById(table->currentOrderId);
        if (order) {
            order->status = ORDER_COMPLETED;
            time(&order->servedTime);
        }
    }
    
    table->status = TABLE_CLEANING;
    time(&table->occupiedTime);
    
    saveOrderData();
    saveTableData();
    
    printf("\n结账完成！台桌进入清理状态\n");
    pauseScreen();
}

Order* findOrderById(int orderId) {
    for (int i = 0; i < orderManager.orderCount; i++) {
        if (orderManager.orders[i].orderId == orderId) {
            return &orderManager.orders[i];
        }
    }
    return NULL;
}

void queryOrderByTable() {
    int tableNumber;
    printf("\n========================================\n");
    printf("           按台桌查询订单              \n");
    printf("========================================\n");
    
    printf("请输入台桌号: ");
    scanf("%d", &tableNumber);
    getchar();
    
    printf("\n台桌 %d 的订单记录:\n", tableNumber);
    printf("%-8s %-15s %-10s %-10s %-15s\n", 
           "订单号", "客户", "状态", "金额", "下单时间");
    printf("--------------------------------------------------------------------\n");
    
    int found = 0;
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        if (order->tableNumber == tableNumber) {
            struct tm *timeinfo = localtime(&order->orderTime);
            
            printf("%-8d %-15s ", order->orderId, order->customerName);
            displayOrderStatus(order->status);
            printf(" %-10.2f %02d-%02d %02d:%02d\n", 
                   order->finalAmount, 
                   timeinfo->tm_mon + 1, timeinfo->tm_mday,
                   timeinfo->tm_hour, timeinfo->tm_min);
            found++;
        }
    }
    
    if (found == 0) {
        printf("该台桌暂无订单记录\n");
    } else {
        printf("\n共找到 %d 个订单\n", found);
    }
    
    pauseScreen();
}

void queryOrderByDate() {
    int year, month, day;
    printf("\n========================================\n");
    printf("           按日期查询订单              \n");
    printf("========================================\n");
    
    printf("请输入日期 (年 月 日): ");
    scanf("%d %d %d", &year, &month, &day);
    getchar();
    
    printf("\n%04d-%02d-%02d 的订单记录:\n", year, month, day);
    printf("%-8s %-8s %-15s %-10s %-10s %-8s\n", 
           "订单号", "台桌", "客户", "状态", "金额", "时间");
    printf("--------------------------------------------------------------------\n");
    
    int found = 0;
    float totalAmount = 0.0;
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        struct tm *timeinfo = localtime(&order->orderTime);
        
        if (timeinfo->tm_year + 1900 == year && 
            timeinfo->tm_mon + 1 == month && 
            timeinfo->tm_mday == day) {
            
            printf("%-8d %-8d %-15s ", 
                   order->orderId, order->tableNumber, order->customerName);
            displayOrderStatus(order->status);
            printf(" %-10.2f %02d:%02d\n", 
                   order->finalAmount, timeinfo->tm_hour, timeinfo->tm_min);
            
            if (order->status == ORDER_COMPLETED) {
                totalAmount += order->finalAmount;
            }
            found++;
        }
    }
    
    if (found == 0) {
        printf("该日期暂无订单记录\n");
    } else {
        printf("\n共找到 %d 个订单\n", found);
        printf("当日营业额: %.2f 元\n", totalAmount);
    }
    
    pauseScreen();
}

void viewOrderDetails() {
    int orderId;
    printf("\n========================================\n");
    printf("           查看订单详情                \n");
    printf("========================================\n");
    
    printf("请输入订单号: ");
    scanf("%d", &orderId);
    getchar();
    
    Order* order = findOrderById(orderId);
    if (!order) {
        printf("订单不存在！\n");
        pauseScreen();
        return;
    }
    
    clearScreen();
    printf("\n========================================\n");
    printf("           订单详情                    \n");
    printf("========================================\n");
    
    printf("订单号: %d\n", order->orderId);
    printf("台桌号: %d\n", order->tableNumber);
    printf("客户姓名: %s\n", order->customerName);
    printf("服务员: %s\n", order->waiterName);
    printf("订单状态: ");
    displayOrderStatus(order->status);
    printf("\n");
    
    struct tm *timeinfo = localtime(&order->orderTime);
    printf("下单时间: %04d-%02d-%02d %02d:%02d:%02d\n",
           timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
           timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    
    if (order->servedTime > 0) {
        timeinfo = localtime(&order->servedTime);
        printf("完成时间: %04d-%02d-%02d %02d:%02d:%02d\n",
               timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
               timeinfo->tm_hour, timeinfo->tm_min, timeinfo->tm_sec);
    }
    
    if (strlen(order->notes) > 0) {
        printf("备注: %s\n", order->notes);
    }
    
    printf("\n菜品明细:\n");
    printf("%-20s %-6s %-8s %-10s %-15s\n", 
           "菜名", "数量", "单价", "小计", "特殊要求");
    printf("--------------------------------------------------------------------\n");
    
    for (int i = 0; i < order->itemCount; i++) {
        OrderItem* item = &order->items[i];
        printf("%-20s %-6d %-8.2f %-10.2f %-15s\n", 
               item->dishName, item->quantity, 
               item->unitPrice, item->totalPrice, item->specialRequest);
    }
    
    printf("--------------------------------------------------------------------\n");
    printf("菜品总额: %.2f 元\n", order->totalAmount);
    if (order->discountAmount > 0) {
        printf("折扣金额: %.2f 元\n", order->discountAmount);
    }
    printf("实付金额: %.2f 元\n", order->finalAmount);
    
    pauseScreen();
}

void loadOrderData() {
    FILE *file = fopen("data/orders.dat", "rb");
    if (file) {
        fread(&orderManager, sizeof(OrderManager), 1, file);
        fclose(file);
    }
}

void saveOrderData() {
    FILE *file = fopen("data/orders.dat", "wb");
    if (file) {
        fwrite(&orderManager, sizeof(OrderManager), 1, file);
        fclose(file);
    }
}

void exportOrderReport() {
    printf("\n========================================\n");
    printf("           导出订单报表                \n");
    printf("========================================\n");
    
    FILE *file = fopen("order_report.txt", "w");
    if (!file) {
        printf("无法创建报表文件！\n");
        pauseScreen();
        return;
    }
    
    fprintf(file, "订单报表\n");
    fprintf(file, "========================================\n");
    fprintf(file, "生成时间: ");
    
    time_t now;
    time(&now);
    fprintf(file, "%s", ctime(&now));
    
    fprintf(file, "订单号\t台桌\t客户\t状态\t金额\t下单时间\n");
    
    for (int i = 0; i < orderManager.orderCount; i++) {
        Order* order = &orderManager.orders[i];
        struct tm *timeinfo = localtime(&order->orderTime);
        
        fprintf(file, "%d\t%d\t%s\t", 
                order->orderId, order->tableNumber, order->customerName);
        
        switch (order->status) {
            case ORDER_PENDING:
                fprintf(file, "待确认\t");
                break;
            case ORDER_CONFIRMED:
                fprintf(file, "已确认\t");
                break;
            case ORDER_PREPARING:
                fprintf(file, "制作中\t");
                break;
            case ORDER_READY:
                fprintf(file, "待取餐\t");
                break;
            case ORDER_SERVED:
                fprintf(file, "已上菜\t");
                break;
            case ORDER_CANCELLED:
                fprintf(file, "已取消\t");
                break;
            case ORDER_COMPLETED:
                fprintf(file, "已完成\t");
                break;
        }
        
        fprintf(file, "%.2f\t%04d-%02d-%02d %02d:%02d\n", 
                order->finalAmount,
                timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
                timeinfo->tm_hour, timeinfo->tm_min);
    }
    
    fclose(file);
    printf("订单报表已导出到 order_report.txt\n");
    pauseScreen();
}