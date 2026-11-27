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
    customers info;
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

void createListCustomers();
bool isEmptyCustomers();
bool isEmptyOrder();
void addpackage();
adrOrder getTopOrder();
int countOrder();
void createOrder();
void createVehicle();
void createOrder();
void deleteOrder(); 
bool statusOrder();
void showRecipt();


#endif