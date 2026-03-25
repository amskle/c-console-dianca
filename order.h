#ifndef ORDER_H
#define ORDER_H

#include <time.h>
#include "menu.h"

#define MAX_ORDERS 1000
#define MAX_ORDER_ITEMS 20
#define MAX_CUSTOMER_NAME 30
#define MAX_USERNAME_LENGTH 20

typedef enum {
    ORDER_PENDING,
    ORDER_CONFIRMED,
    ORDER_PREPARING,
    ORDER_READY,
    ORDER_SERVED,
    ORDER_CANCELLED,
    ORDER_COMPLETED
} OrderStatus;

typedef struct {
    int dishId;
    char dishName[MAX_DISH_NAME];
    int quantity;
    float unitPrice;
    float totalPrice;
    char specialRequest[100];
} OrderItem;

typedef struct {
    int orderId;
    int tableNumber;
    OrderItem items[MAX_ORDER_ITEMS];
    int itemCount;
    OrderStatus status;
    time_t orderTime;
    time_t servedTime;
    float totalAmount;
    float discountAmount;
    float finalAmount;
    char customerName[MAX_CUSTOMER_NAME];
    char waiterName[MAX_USERNAME_LENGTH];
    char notes[200];
} Order;

typedef struct {
    Order orders[MAX_ORDERS];
    int orderCount;
    int currentOrderId;
    Order* currentOrder;
} OrderManager;

extern OrderManager orderManager;

void initializeOrderSystem();
void createOrder();
void addDishToOrder();
void removeDishFromOrder();
void viewCurrentOrder();
void submitOrder();
void cancelOrder();
void checkout();
void displayAllOrders();
void queryOrderByTable();
void queryOrderByDate();
void viewOrderDetails();
void exportOrderReport();
void updateOrderStatus(int orderId, OrderStatus newStatus);
void displayOrderStatus(OrderStatus status);
void calculateOrderTotal(Order* order);
void printOrderReceipt(Order* order);
void loadOrderData();
void saveOrderData();
Order* findOrderById(int orderId);
void displayOrdersByStatus(OrderStatus status);
void processKitchenOrders();
void displayKitchenQueue();
void markOrderReady(int orderId);
void markOrderServed(int orderId);
void applyDiscount(int orderId, float discountPercent);
void splitOrder(int orderId, int tableNumber1, int tableNumber2);
void mergeOrders(int orderId1, int orderId2);
void generateDailySalesReport();
void generateWeeklySalesReport();
void generateMonthlySalesReport();

#endif