#include "goByuur.h"
#include <iostream>

using namespace std;

void createListCustomers(ListCustomer &L){
    L.first = NULL;
    L.last = NULL;
};

void createListOrders(ListOrder &L){
    L.first = NULL;
    L.last = NULL;
};

void createListEmployees(ListEmployee &L){
    L.first = NULL;
    L.last = NULL;
};

bool isEmptyCustomers(ListCustomer L){
    return L.first == NULL && L.last == NULL;
};

bool isEmptyOrder(ListOrder L){
    return L.first == NULL && L.last == NULL;
};

bool isEmptyEmployees(ListEmployee L){
    return L.first == NULL && L.last == NULL;
};

// void addpackage( ListOrder &L, adrOrder P)
// {
//     if (isEmptyOrder(L)) {
//         L.first = P;
//         L.last = P;
//     } else {
//         P->prev = L.last;
//         L.last->next = P;
//         L.last = P;
//     }
// };
void searchHistoryOrderById( ListOrder L, string ordId){

};
void searchPlateNumber( ListCustomer L, string noPlate);
adrOrder getTopOrder( ListOrder L){
    adrOrder P;
    int tOrder, tSpent;
    
};
int countOrder( adrCustomer P){
    adrOrder O;
    int i = 0;
    if (P == nullptr) {
        i = 0;
    }
    while(O != nullptr) {
        i++;
        O = O->next;
    }
    return i;
};
void createOrder( ListOrder &L, adrCustomer C, adrEmployee E){
    adrOrder P;
    P = new elmOrder;
    P->cust = C;
    P->emp = E;
    P->next = nullptr;
    P->prev = nullptr;
    // addpackage(L, P);
};
void addVehicle( ListCustomer &L, adrCustomer &P)
{
    if (isEmptyCustomers(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
};
void deleteOrder(); 
bool statusOrder( ListOrder L, string ordId){
    adrOrder P = L.first;
    while (P != nullptr) {
        if (P->info.ordId == ordId) {
            return P->info.status;
        }
        P = P->next;
    }
    return false;
};
void showRecipt( ListOrder L, string ordId){
    adrOrder P = L.first;
    while (P != nullptr) {
        if (P->info.ordId == ordId) {
            cout << "Order ID: " << P->info.ordId << endl;
            cout << "Status: " << (P->info.status ? "Completed" : "Pending") << endl;
            cout << "Date: " << P->info.date << endl;
            cout << "Price: " << P->info.price << endl;
            cout << "Package: " << P->info.package << endl;
            cout << "Location: " << P->info.location << endl;
            cout << "Customer: " << P->cust->info.name << endl;
            cout << "Employee: " << P->emp->info.name << endl;
        }
        P = P->next;
    }
    cout << "Order ID not found." << endl;
};