#ifndef GOBYUUR_H_INCLUDED
#define GOBYUUR_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

typedef struct elmEmployee *adrEmployee;
typedef struct elmCustomer *adrCustomer;
typedef struct elmVehicle *adrVehicle;
typedef struct elmOrder *adrOrder;

struct employee {
    string name;
    string email;
    bool isAvailable;
};

struct vehicle {
    string type;      
    string model;    
    string noPlate;
};

struct customer {
    string name;
};

struct order {
    bool status;
    string date;
    float price;
    string location;
};

struct elmEmployee {
    employee info;
    adrEmployee next;
    adrEmployee prev;
};

struct elmVehicle {
    vehicle info;
    adrVehicle next;
};

struct ListVehicle {
    adrVehicle first;
};

struct elmCustomer {
    customer info;
    ListVehicle vehicles;
    adrCustomer next;
    adrCustomer prev;
};

struct elmOrder {
    order info;
    adrOrder next;
    adrOrder prev;
    adrCustomer cust;
    adrEmployee emp;
    adrVehicle veh;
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

// prosedur primitif untuk inialisasi dan cek kosong 
void createListEmployee(ListEmployee &LE);
/* I.S. terdefinisi sebuah ListEmployee LE
   F.S. Terbentuk ListEmployee kosong untuk first dan last */

void createListCustomers(ListCustomer &LC);
/* I.S. terdefinisi sebuah ListCustomer LC
   F.S. Terbentuk ListCustomer kosong untuk first dan last */

void createListVehicle(ListVehicle &LV);
/* I.S. terdefinisi sebuah ListVehicle LV
   F.S. Terbentuk ListVehicle kosong untuk first */

void createListOrder(ListOrder &LO);
/* I.S. terdefinisi sebuah ListOrder LO
   F.S. Terbentuk ListOrder kosong untuk first dan last */

bool isEmptyEmployee(ListEmployee LE);
/* I.S. Terdefinisi sebuah ListEmployee LE
   F.S. Mengembalikan nilai true jika ListEmployee kosong, false jika tidak
*/

bool isEmptyCustomers(ListCustomer LC);
/* I.S. Terdefinisi sebuah ListCustomer LC
   F.S. Mengembalikan nilai true jika ListCustomer kosong, false jika tidak */

bool isEmptyVehicle(ListVehicle LV);
/* I.S. Terdefinisi sebuah ListVehicle LV
   F.S. Mengembalikan nilai true jika ListVehicle kosong, false jika tidak */

bool isEmptyOrder(ListOrder LO);
/* I.S. Terdefinisi sebuah ListOrder LO
   F.S. Mengembalikan nilai true jika ListOrder kosong, false jika tidak */

// untuk alokasi dan menambahkan data ke dalam list
adrEmployee alokasiEmployee(employee x);
/* I.S. Terdefinisi nilai employee x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL */

adrVehicle alokasiVehicle(vehicle x);
/* I.S. Terdefinisi nilai vehicle x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL */

adrCustomer alokasiCustomer(customer x);
/* I.S. Terdefinisi nilai customer x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL */

adrOrder alokasiOrder(order x, adrEmployee E, adrCustomer C, adrVehicle V);
/* I.S. Terdefinisi nilai order x, adrEmployee E, adrCustomer C, dan adrVehicle V
   F.S. Mengembalikan elemen baru p yang sudah terisi dari nilai input , next dan prev sama dengan NULL */

void addEmployee(ListEmployee &LE, employee x);
/* I.S. Terdefinisi ListEmployee yang mungkin kosong dan nilai employee x 
   F.S. nilai x ditambahkan ke ListEmployee  dengan insertFirst dan mengembalikan alamat  */

adrCustomer addCustomer(ListCustomer &LC, customer x);
/* I.S. Terdefinisi ListCustomer yang mungkin kosong dan nilai customer x
   F.S. nilai x ditambahkan ke ListCustomer  dengan insertFirst dan mengembalikan alamat */

void addVehicle(adrCustomer C, vehicle x);
/* I.S. Terdefinisi pointer customer dan nilai vehicle x
   F.S. nilai x ditambahkan ke ListVehicle dengan insertLast*/

void insertLastOrder(ListOrder &LO, adrOrder O);
/*  I.S. Terdefinisi ListOrder LO dan alamat O 
    F.S. O menjadi elemen terakhir di listOrder LO */

// fitur pencarian dan validasi
adrCustomer findCustomerByName(ListCustomer LC, string name);
/* I.S. Terdefinisi LC dan nama customer
   F.S. Mengembalikan nilai customer jika ditemukan True, atau NULL jika tidak */

bool isPlateExistGlobal(ListCustomer LC, string noPlate);
/* I.S. Terdefinisi ListCustomer LC dan noPlate yang akan dicek
   F.S. Mengembalikan true jika noPlate sudah dipakai oleh kendaraan mana pun di LC */

adrEmployee findAvailableEmployee(ListEmployee LE);
/* I.S. Terdefinisi ListEmployee LE
   F.S. Mengembalikan alamat employee pertama yang isAvailable == true, atau NULL jika semua sibuk */

adrVehicle getVehicleByNumber(adrCustomer C, int nomor);
/* I.S. Terdefinisi alamat customer C dan nomor sebagai urutan yang dimulai dari 1
   F.S. Mengembalikan alamat kendaraan pada urutan tersebut, atau NULL jika tidak valid */

adrOrder getMyOrderByNumber(ListOrder LO, adrCustomer currentUser, int nomor);
/* I.S. Terdefinisi LO, currentUser, dan nomor urut pilihan order milik currentUser
   F.S. Mengembalikan alamat order milik currentUser pada urutan tersebut, atau NULL */

bool hasActiveOrderForVehicle(ListOrder LO, adrVehicle V);
/* I.S. Terdefinisi ListOrder LO dan pointer kendaraan V
   F.S. Mengembalikan true jika kendaraan V masih memiliki order yang belum selesai */

// untuk update, delete dan print
bool editVehiclePlate(ListCustomer LC, adrVehicle V, string newPlate);
/* I.S. Terdefinisi LC, pointer kendaraan V, dan newPlate
   F.S. Jika newPlate unik belum dipakai kendaraan lain, plat nomor V diubah dan mengembalikan true */

void deleteVehicleFromCustomer(adrCustomer C, adrVehicle target, ListOrder &LO);
/* I.S. Terdefinisi customer C, kendaraan target, dan ListOrder LO
   F.S. Jika tidak ada order aktif untuk target, node kendaraan dihapus dari C dan pointer veh di riwayat di-set NULL */

void deleteOrderPtr(ListOrder &LO, adrOrder target);
/* I.S. Terdefinisi LO dan pointer order target yang valid
   F.S. Jika belum selesai, order dihapus dan employee kembali tersedia */

void showAllEmployee(ListEmployee LE);
/* I.S. Terdefinisi ListEmployee LE
   F.S. Menampilkan seluruh daftar mitra employee dengan nomor urut */

void showMyVehicles(adrCustomer currentUser);
/* I.S. Terdefinisi pointer currentUser
   F.S. Menampilkan seluruh kendaraan milik currentUser dengan nomor urut */

int showMyOrders(ListOrder LO, adrCustomer currentUser);
/* I.S. Terdefinisi LO dan pointer currentUser
   F.S. Menampilkan riwayat order milik currentUser bernomor urut dan mengembalikan jumlahnya */

void showReceiptPtr(adrOrder O);
/* I.S. Terdefinisi pointer order O
   F.S. Menampilkan struk lengkap transaksi order O */

int inputAngka(string teks);
/* I.S. Terdefinisi teks
   F.S. Mengembalikan bilangan bulat valid dari input user aman dari input huruf/karakter */

#endif
