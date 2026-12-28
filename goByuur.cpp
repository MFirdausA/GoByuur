#include "goByuur.h"
#include <iostream>

using namespace std;

//inisialisasi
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

//cek kosong
bool isEmptyCustomers(ListCustomer L){
    return L.first == NULL && L.last == NULL;
};

bool isEmptyOrder(ListOrder L){
    return L.first == NULL && L.last == NULL;
};

bool isEmptyEmployees(ListEmployee L){
    return L.first == NULL && L.last == NULL;
};

//Order
void createOrder( ListOrder &L, adrCustomer C, adrEmployee E){
    adrOrder P;
    P = new elmOrder;
    P->info.ordId = "";
    P->info.status = false;
    P->info.date = "";
    P->info.price = 0;
    P->info.package = "";
    P->info.location = "";
    P->cust = nullptr;
    P->emp = nullptr;
};
void updateOrder( ListOrder &L, string ordId){
    adrOrder p;
    p= L.first;
    while (p != nullptr) {
        if (p->info.ordId == ordId) {
            cout << "Enter new status (0 for pending, 1 for completed): ";
            cin >> p->info.status;
            cout << "Enter new date: ";
            cin >> p->info.date;
            cout << "Enter new price: ";
            cin >> p->info.price;
            cout << "Enter new package: ";
            cin >> p->info.package;
            cout << "Enter new location: ";
            cin >> p->info.location;
            return;
        }
        p = p->next;
    }
}
void deleteOrder( ListOrder &L, string ordId){
    adrOrder p;
    p = L.first;
    while (p != nullptr) {
        if (p->info.ordId == ordId) {
            if (p->prev != nullptr) {
                p->prev->next = p->next;
            } else {
                L.first = p->next;
            }
            if (p->next != nullptr) {
                p->next->prev = p->prev;
            } else {
                L.last = p->prev;
            }
            delete p;
            return;
        }
        p = p->next;
    }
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


//Customer
void createCustomer( ListCustomer &L, adrCustomer &P){
    if (isEmptyCustomers(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
};
void updateCustomer( ListCustomer &L, string custId){
    adrCustomer P;
    P = L.first;
    while (P != nullptr) {
        if (P->info.custId == custId) {
            cout << "Enter new name: ";
            cin >> P->info.name;
            cout << "Enter new vehicle: ";
            cin >> P->info.vehicle;
            cout << "Enter new plate number: ";
            cin >> P->info.noPlate;
            return;
        }
        P = P->next;
    }
};
void deleteCustomer( ListCustomer &L, string custId){
    adrCustomer P;
    P = L.first;
    while (P != nullptr) {
        if (P->info.custId == custId) {
            if (P->prev != nullptr) {
                P->prev->next = P->next;
            } else {
                L.first = P->next;
            }
            if (P->next != nullptr) {
                P->next->prev = P->prev;
            } else {
                L.last = P->prev;
            }
            delete P;
            return;
        }
        P = P->next;
    }
};

//Vehicle
void addVehicle( ListCustomer &L, adrCustomer &P)
/*
    manambahkan kendaraan baru berdasarkan id cusomter ke dalam list , data kendaraanya yaitu nama kendaraan dan nomor plat kendaraan, kapasitas mesin
*/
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
void deleteVehicle( ListCustomer &L, string custId){

};
void editVehicle( ListCustomer &L, string custId){

};

//search dengan bst
void searchHistoryOrderById( ListOrder L, string ordId){
    adrOrder P;
};
void searchPlateNumber( ListCustomer L, string noPlate){

};

// menampilkan / print
void showRecipt( ListOrder L, string ordId){
    adrOrder P;
    adrCustomer C;
    adrEmployee E;

    
};

//print rank top order
adrOrder getTopOrder( ListOrder L){
    adrOrder P;
    
};