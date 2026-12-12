#ifndef GOBYUUR_H_INCLUDED
#define GOBYUUR_H_INCLUDED

#include <iostream>
using namespace std;

typedef struct elmEmployee *adrEmployee;
typedef struct elmCustomer *adrCustomer;
typedef struct elmOrder *adrOrder;
typedef struct node *bst;

struct node {
    string ordId;
    adrCustomer info;
    bst left;
    bst right;
};

struct employee
{
    string name;
    string empId;
    string email;
    bool isAvalable;
};

struct customer
{
    string name;
    string custId;
    string vehicle;
    string noPlate;
};

struct order
{
    string ordId;
    bool status;
    string date;
    float price;
    string package;
    string location;
};

struct elmEmployee
{
    employee info;
    adrEmployee next;
    adrEmployee prev;
    adrOrder firstOrder;
};

struct elmCustomer
{
    customer info;
    adrCustomer next;
    adrCustomer prev;
    adrEmployee ordered;
};

struct elmOrder
{

    order info;
    adrOrder next;
    adrOrder prev;
    adrCustomer cust;
    adrEmployee emp;
};


struct ListOrder {
    adrOrder first;
    adrOrder last;
};

struct ListCustomer {
    adrCustomer first;
    adrCustomer last;
};

struct ListEmployee {
    adrEmployee first;
    adrEmployee last;
};

//inisialisasi
void createListCustomers(ListCustomer &L);
void createListOrders(ListOrder &L); //
void createListEmployees(ListEmployee &L);
 
//cek kosong
bool isEmptyCustomers(ListCustomer L);
bool isEmptyOrder(ListOrder L);
bool isEmptyEmployees(ListEmployee L);

//Order
void updateOrder( ListOrder &L, string ordId);
void deleteOrder();
int countOrder( ListOrder L);
void createOrder( ListOrder &L, adrOrder &P, adrCustomer C, adrEmployee E);
bool statusOrder( ListOrder L, string ordId);

//Customer
void createCustomer( ListCustomer &L, adrCustomer &P);
void updateCustomer( ListCustomer &L, string custId);
void deleteCustomer( ListCustomer &L, string custId);

//fitur untuk customer
void showRecipt( ListOrder L, string ordId);

//Vehicle
void addVehicle( ListCustomer &L, adrCustomer &P);
void deleteVehicle( ListCustomer &L, string custId);
void editVehicle( ListCustomer &L, string custId);

//search atau find
void searchHistoryOrderById( ListOrder L, string ordId);
void searchPlateNumber( ListCustomer L, string noPlate);

//fitur
adrOrder getTopOrder( ListOrder L);
#endif