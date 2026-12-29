#include "goByuur.h"
#include <iostream>
using namespace std;

void createListEmployee(ListEmployee &LE) {
/* I.S. terdefinisi sebuah ListEmployee LE
   F.S. Terbentuk ListEmployee kosong untuk first dan last    
*/
    LE.first = NULL;
    LE.last = NULL;
}

void createListCustomers(ListCustomer &LC) {
/* I.S. terdefinisi sebuah ListCustomer LC
   F.S. Terbentuk ListCustomer kosong untuk first dan last 
*/
    LC.first = NULL;
    LC.last = NULL;
}

void createListVehicle(ListVehicle &LV) {
/* I.S. terdefinisi sebuah ListVehicle LV
   F.S. Terbentuk ListVehicle kosong untuk first 
*/
    LV.first = NULL;
}

void createListOrder(ListOrder &LO) {
/* I.S. terdefinisi sebuah ListOrder LO
   F.S. Terbentuk ListOrder kosong untuk first dan last 
*/

    LO.first = NULL;
    LO.last = NULL;
}

bool isEmptyEmployee(ListEmployee LE) {
/* I.S. Terdefinisi sebuah ListEmployee LE
   F.S. Mengembalikan nilai true jika ListEmployee kosong, false jika tidak 
*/
    return (LE.first == NULL && LE.last == NULL);
}

bool isEmptyCustomers(ListCustomer LC) {
/* I.S. Terdefinisi sebuah ListCustomer LC
   F.S. Mengembalikan nilai true jika ListCustomer kosong, false jika tidak 
*/
    return (LC.first == NULL && LC.last == NULL);
}

bool isEmptyVehicle(ListVehicle LV) {
/* I.S. Terdefinisi sebuah ListVehicle LV
   F.S. Mengembalikan nilai true jika ListVehicle kosong, false jika tidak 
*/

    return (LV.first == NULL);
}

bool isEmptyOrder(ListOrder LO) {
/* I.S. Terdefinisi sebuah ListOrder LO
   F.S. Mengembalikan nilai true jika ListOrder kosong, false jika tidak 
*/
    return (LO.first == NULL && LO.last == NULL);
}

adrEmployee alokasiEmployee(employee x) {
/* I.S. Terdefinisi nilai employee x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL 
*/
    adrEmployee P = new elmEmployee;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

adrVehicle alokasiVehicle(vehicle x) {
/* I.S. Terdefinisi nilai vehicle x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL 
*/
    adrVehicle P = new elmVehicle;
    P->info = x;
    P->next = NULL;
    return P;
}

adrCustomer alokasiCustomer(customer x) {
/* I.S. Terdefinisi nilai customer x
   F.S. Mengembalikan elemen baru p dengan info yang terisi dari nilai input , next dan prev sama dengan NULL 
*/
    adrCustomer P = new elmCustomer;
    P->info = x;
    createListVehicle(P->vehicles);
    P->next = NULL;
    P->prev = NULL;
    return P;
}

adrOrder alokasiOrder(order x, adrEmployee E, adrCustomer C, adrVehicle V) {
/* I.S. Terdefinisi nilai order x, adrEmployee E, adrCustomer C, dan adrVehicle V
   F.S. Mengembalikan elemen baru p yang sudah terisi dari nilai input , next dan prev sama dengan NULL 
*/
    adrOrder P = new elmOrder;
    P->info = x;
    P->emp = E;
    P->cust = C;
    P->veh = V;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void addEmployee(ListEmployee &LE, employee x) {
/* I.S. Terdefinisi ListEmployee yang mungkin kosong dan nilai employee x 
   F.S. nilai x ditambahkan ke ListEmployee  dengan insertFirst dan mengembalikan alamat  
*/
    adrEmployee P = alokasiEmployee(x);
    if (isEmptyEmployee(LE)) {
        LE.first = P;
        LE.last = P;
    } else {
        P->next = LE.first;
        LE.first->prev = P;
        LE.first = P;
    }
}

adrCustomer addCustomer(ListCustomer &LC, customer x) {
/* I.S. Terdefinisi ListCustomer yang mungkin kosong dan nilai customer x
   F.S. nilai x ditambahkan ke ListCustomer  dengan insertFirst dan mengembalikan alamat 
*/
    adrCustomer P = alokasiCustomer(x);
    if (isEmptyCustomers(LC)) {
        LC.first = P;
        LC.last = P;
    } else {
        P->next = LC.first;
        LC.first->prev = P;
        LC.first = P;
    }
    return P;
}

void addVehicle(adrCustomer C, vehicle x) {
/* I.S. Terdefinisi pointer customer dan nilai vehicle x
   F.S. nilai x ditambahkan ke ListVehicle dengan insertLast
*/
    if (C != NULL) {
        adrVehicle V = alokasiVehicle(x);
        if (isEmptyVehicle(C->vehicles)) {
            C->vehicles.first = V;
        } else {
            adrVehicle Q = C->vehicles.first;
            while (Q->next != NULL) {
                Q = Q->next;
            }
            Q->next = V;
        }
    }
}

void insertLastOrder(ListOrder &LO, adrOrder O) {
/*  I.S. Terdefinisi ListOrder LO dan alamat O 
    F.S. O menjadi elemen terakhir di listOrder LO 
*/
    if (isEmptyOrder(LO)) {
        LO.first = O;
        LO.last = O;
    } else {
        O->prev = LO.last;
        LO.last->next = O;
        LO.last = O;
    }
}

adrCustomer findCustomerByName(ListCustomer LC, string name) {
/* I.S. Terdefinisi LC dan nama customer
   F.S. Mengembalikan nilai customer jika ditemukan True, atau NULL jika tidak 
*/
    adrCustomer P = LC.first;
    adrCustomer found = NULL;
    while (P != NULL && found == NULL) {
        if (P->info.name == name) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

bool isPlateExistGlobal(ListCustomer LC, string noPlate) {
 /* I.S. Terdefinisi ListCustomer LC dan noPlate yang akan dicek
   F.S. Mengembalikan true jika noPlate sudah dipakai oleh kendaraan mana pun di LC 
*/
    adrCustomer C = LC.first;
    bool exist = false;
    while (C != NULL && !exist) {
        adrVehicle V = C->vehicles.first;
        while (V != NULL && !exist) {
            if (V->info.noPlate == noPlate) {
                exist = true;
            } else {
                V = V->next;
            }
        }
        C = C->next;
    }
    return exist;
}

adrEmployee findAvailableEmployee(ListEmployee LE) {
/* I.S. Terdefinisi ListEmployee LE
   F.S. Mengembalikan alamat employee pertama yang isAvailable == true, atau NULL jika semua sibuk 
*/
    adrEmployee P = LE.first;
    adrEmployee found = NULL;
    while (P != NULL && found == NULL) {
        if (P->info.isAvailable) {
            found = P;
        } else {
            P = P->next;
        }
    }
    return found;
}

adrVehicle getVehicleByNumber(adrCustomer C, int nomor) {
/* I.S. Terdefinisi alamat customer C dan nomor sebagai urutan yang dimulai dari 1
   F.S. Mengembalikan alamat kendaraan pada urutan tersebut, atau NULL jika tidak valid 
*/
    adrVehicle found = NULL;
    if (C != NULL && nomor >= 1) {
        adrVehicle P = C->vehicles.first;
        int idx = 1;
        while (P != NULL && found == NULL) {
            if (idx == nomor) {
                found = P;
            } else {
                P = P->next;
                idx++;
            }
        }
    }
    return found;
}

adrOrder getMyOrderByNumber(ListOrder LO, adrCustomer currentUser, int nomor) {
/* I.S. Terdefinisi LO, currentUser, dan nomor urut pilihan order milik currentUser
   F.S. Mengembalikan alamat order milik currentUser pada urutan tersebut, atau NULL 
*/
    adrOrder found = NULL;
    if (nomor >= 1) {
        adrOrder P = LO.first;
        int idx = 1;
        while (P != NULL && found == NULL) {
            if (P->cust == currentUser) {
                if (idx == nomor) {
                    found = P;
                } else {
                    idx++;
                }
            }
            if (found == NULL) {
                P = P->next;
            }
        }
    }
    return found;
}

bool hasActiveOrderForVehicle(ListOrder LO, adrVehicle V) {
/* I.S. Terdefinisi ListOrder LO dan pointer kendaraan V
   F.S. Mengembalikan true jika kendaraan V masih memiliki order yang belum selesai 
*/
    adrOrder P = LO.first;
    bool active = false;
    while (P != NULL && !active) {
        if (P->veh == V && !P->info.status) {
            active = true;
        } else {
            P = P->next;
        }
    }
    return active;
}

bool editVehiclePlate(ListCustomer LC, adrVehicle V, string newPlate) {
    /* I.S. Terdefinisi LC, pointer kendaraan V, dan newPlate
       F.S. Jika newPlate unik (belum dipakai kendaraan lain), plat nomor V diubah dan mengembalikan true
 */
    bool updated = false;
    if (V != NULL) {
        if (V->info.noPlate == newPlate) {
            updated = true; // Tidak berubah, tetap dianggap valid
        } else if (!isPlateExistGlobal(LC, newPlate)) {
            V->info.noPlate = newPlate;
            updated = true;
        }
    }
    return updated;
}

void deleteVehicleFromCustomer(adrCustomer C, adrVehicle target, ListOrder &LO) {
/* I.S. Terdefinisi customer C, kendaraan target, dan ListOrder LO
   F.S. Jika tidak ada order aktif untuk target, node kendaraan dihapus dari C dan pointer veh di riwayat di-set NULL 
*/
    if (C == NULL || target == NULL) {
        cout << "Pilihan kendaraan tidak valid." << endl;
    } else if (hasActiveOrderForVehicle(LO, target)) {
        cout << "Gagal menghapus! Kendaraan ini masih memiliki order yang sedang diproses." << endl;
    } else {
        
        adrOrder O = LO.first;
        while (O != NULL) {
            if (O->veh == target) {
                O->veh = NULL;
            }
            O = O->next;
        }

        if (C->vehicles.first == target) {
            C->vehicles.first = target->next;
        } else {
            adrVehicle prev = C->vehicles.first;
            while (prev != NULL && prev->next != target) {
                prev = prev->next;
            }
            if (prev != NULL) {
                prev->next = target->next;
            }
        }
        delete target;
        cout << "Kendaraan berhasil dihapus dari akun Anda." << endl;
    }
}

void deleteOrderPtr(ListOrder &LO, adrOrder target) {
/* I.S. Terdefinisi LO dan pointer order target yang valid
   F.S. Jika belum selesai, order dihapus dan employee kembali tersedia 
   */
    if (target == NULL) {
        cout << "Pilihan order tidak valid." << endl;
    } else if (target->info.status) {
        cout << "Order yang sudah selesai tidak dapat dibatalkan." << endl;
    } else {
        if (target->emp != NULL) {
            target->emp->info.isAvailable = true;
        }

        if (target == LO.first && target == LO.last) {
            LO.first = NULL;
            LO.last = NULL;
        } else if (target == LO.first) {
            LO.first = target->next;
            LO.first->prev = NULL;
        } else if (target == LO.last) {
            LO.last = target->prev;
            LO.last->next = NULL;
        } else {
            target->prev->next = target->next;
            target->next->prev = target->prev;
        }
        delete target;
        cout << "Order berhasil dibatalkan." << endl;
    }
}

void showAllEmployee(ListEmployee LE) {
    /* I.S. Terdefinisi ListEmployee LE
       F.S. Menampilkan seluruh daftar mitra employee dengan nomor urut */
    if (isEmptyEmployee(LE)) {
        cout << "Belum ada mitra yang tersedia." << endl;
    } else {
        adrEmployee P = LE.first;
        int no = 1;
        cout << "\nDAFTAR MITRA CUCI GOBYUUR" << endl;
        while (P != NULL) {
            cout << no << ". " << P->info.name
                 << " | Status: " << (P->info.isAvailable ? "Tersedia" : "Sedang Bertugas") << endl;
            P = P->next;
            no++;
        }
    }
}

void showMyVehicles(adrCustomer currentUser) {
    /* I.S. Terdefinisi pointer currentUser
       F.S. Menampilkan seluruh kendaraan milik currentUser dengan nomor urut */
    cout << "\n DAFTAR KENDARAAN ANDA " << endl;
    if (currentUser == NULL || isEmptyVehicle(currentUser->vehicles)) {
        cout << "Belum ada kendaraan terdaftar." << endl;
    } else {
        adrVehicle P = currentUser->vehicles.first;
        int no = 1;
        while (P != NULL) {
            cout << no << ". " << P->info.type
                 << " - " << P->info.model
                 << " (" << P->info.noPlate << ")" << endl;
            P = P->next;
            no++;
        }
    }
}

int showMyOrders(ListOrder LO, adrCustomer currentUser) {
    /* I.S. Terdefinisi LO dan pointer currentUser
       F.S. Menampilkan riwayat order milik currentUser bernomor urut dan mengembalikan jumlahnya */
    adrOrder P = LO.first;
    int no = 0;
    cout << "\n RIWAYAT ORDER ANDA " << endl;
    while (P != NULL) {
        if (P->cust == currentUser) {
            no++;
            string infoVeh = (P->veh != NULL)
                             ? (P->veh->info.type + " (" + P->veh->info.model + ")")
                             : "Kendaraan telah dihapus";
            cout << no << ". " << P->info.date
                 << " | Mitra: " << P->emp->info.name
                 << " | " << infoVeh
                 << " | Rp" << P->info.price
                 << " | Status: " << (P->info.status ? "Selesai" : "Dalam Proses") << endl;
        }
        P = P->next;
    }
    if (no == 0) {
        cout << "Anda belum memiliki riwayat order." << endl;
    }
    return no;
}

void showReceiptPtr(adrOrder O) {
    /* I.S. Terdefinisi pointer order O
       F.S. Menampilkan struk lengkap transaksi order O */
    if (O == NULL) {
        cout << "Order tidak ditemukan." << endl;
    } else {
        string infoVeh = (O->veh != NULL)
                         ? (O->veh->info.type + " - " + O->veh->info.model + " (" + O->veh->info.noPlate + ")")
                         : "Kendaraan telah dihapus";
        cout << "****************************************" << endl;
        cout << "           STRUK LAYANAN GOBYUUR        " << endl;
        cout << "****************************************" << endl;
        cout << "Tanggal    : " << O->info.date << endl;
        cout << "Pelanggan  : " << O->cust->info.name << endl;
        cout << "Kendaraan  : " << infoVeh << endl;
        cout << "Mitra Cuci : " << O->emp->info.name << endl;
        cout << "Lokasi     : " << O->info.location << endl;
        cout << "Total Harga: Rp " << O->info.price << endl;
        cout << "Status     : " << (O->info.status ? "Selesai" : "Dalam Proses") << endl;
        cout << "****************************************" << endl;
    }
}

int inputAngka(string teks) {
    /* I.S. Terdefinisi teks
       F.S. Mengembalikan bilangan bulat valid dari input user (aman dari input huruf/karakter) */
    int nilai = 0;
    bool valid = false;

    while (!valid) {
        cout << teks;
        cin >> nilai;
        if (cin.fail()) {
            cin.clear();                
            cin.ignore(1000, '\n');     
            cout << "Input tidak valid! Harap masukkan angka." << endl;
        } else {
            cin.ignore(1000, '\n');
            valid = true;
        }
    }
    return nilai;
}
