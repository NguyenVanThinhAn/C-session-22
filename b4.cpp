#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ORDERS 100
#define MAX_STR 50

typedef struct {
    int day;
    int month;
    int year;
} Date;

typedef struct {
    char orderID[MAX_STR];
    char customerName[MAX_STR];
    Date orderDate;
    double totalAmount;
    char status[MAX_STR];
} Order;

Order orders[MAX_ORDERS];
int orderCount = 0;

Date inputDate() {
    Date d;
    scanf("%d %d %d", &d.day, &d.month, &d.year);
    return d;
}

void addOrder() {
    if (orderCount >= MAX_ORDERS) return;
    Order o;
    scanf("%s", o.orderID);
    getchar();
    fgets(o.customerName, MAX_STR, stdin);
    o.customerName[strcspn(o.customerName, "\n")] = '\0';
    o.orderDate = inputDate();
    scanf("%lf", &o.totalAmount);
    getchar();
    fgets(o.status, MAX_STR, stdin);
    o.status[strcspn(o.status, "\n")] = '\0';
    orders[orderCount++] = o;
}

void displayOrders() {
    for (int i = 0; i < orderCount; i++) {
        Order o = orders[i];
        printf("%s\n%s\n%02d/%02d/%04d\n%.2lf\n%s\n", o.orderID, o.customerName, o.orderDate.day, o.orderDate.month, o.orderDate.year, o.totalAmount, o.status);
    }
}

void updateOrderStatus() {
    char id[MAX_STR];
    scanf("%s", id);
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            getchar();
            fgets(orders[i].status, MAX_STR, stdin);
            orders[i].status[strcspn(orders[i].status, "\n")] = '\0';
            break;
        }
    }
}

void deleteOrder() {
    char id[MAX_STR];
    scanf("%s", id);
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            for (int j = i; j < orderCount - 1; j++) orders[j] = orders[j + 1];
            orderCount--;
            break;
        }
    }
}

void sortOrders() {
    int choice;
    scanf("%d", &choice);
    for (int i = 0; i < orderCount - 1; i++) {
        for (int j = i + 1; j < orderCount; j++) {
            if ((choice == 1 && orders[i].totalAmount > orders[j].totalAmount) ||
                (choice == 2 && orders[i].totalAmount < orders[j].totalAmount)) {
                Order temp = orders[i];
                orders[i] = orders[j];
                orders[j] = temp;
            }
        }
    }
}

void searchOrder() {
    char id[MAX_STR];
    scanf("%s", id);
    for (int i = 0; i < orderCount; i++) {
        if (strcmp(orders[i].orderID, id) == 0) {
            Order o = orders[i];
            printf("%s\n%s\n%02d/%02d/%04d\n%.2lf\n%s\n", o.orderID, o.customerName, o.orderDate.day, o.orderDate.month, o.orderDate.year, o.totalAmount, o.status);
            break;
        }
    }
}

int main() {
    int choice;
    do {
        scanf("%d", &choice);
        switch(choice) {
            case 1: addOrder(); break;
            case 2: displayOrders(); break;
            case 3: updateOrderStatus(); break;
            case 4: deleteOrder(); break;
            case 5: sortOrders(); break;
            case 6: searchOrder(); break;
            case 7: break;
        }
    } while(choice != 7);
    return 0;
}

