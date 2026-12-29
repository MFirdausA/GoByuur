#include <iostream>
#include "goByuur.h"

using namespace std;

void seedDataAwal(ListEmployee &LE, ListCustomer &LC, ListOrder &LO) {
    /* I.S. List masih kosong
       F.S. Terisi data mitra dan 1 akun pelanggan dummy tanpa ID */
    addEmployee(LE, {"Raka Pratama", "raka@gobyuur.id", true});
    addEmployee(LE, {"Dimas Saputra", "dimas@gobyuur.id", true});
    addEmployee(LE, {"Fajar Nugraha", "fajar@gobyuur.id", true});

    adrCustomer c1 = addCustomer(LC, {"Alka"});
    addVehicle(c1, {"Motor", "Honda Vario 160", "D 1234 ABC"});
    addVehicle(c1, {"Mobil", "Toyota Avanza", "D 9876 XYZ"});

    adrEmployee e1 = findAvailableEmployee(LE);
    adrVehicle v1 = getVehicleByNumber(c1, 1);
    if (e1 != NULL && c1 != NULL && v1 != NULL) {
        e1->info.isAvailable = false;
        adrOrder o1 = alokasiOrder({false, "28-12-2026", 30000, "Bojongsoang"}, e1, c1, v1);
        insertLastOrder(LO, o1);
    }
}

void inputKendaraanBaru(ListCustomer LC, adrCustomer C) {
    /* I.S. Terdefinisi ListCustomer LC dan pointer customer C
       F.S. Menambahkan satu kendaraan baru (Motor/Mobil) dengan plat nomor unik global */
    vehicle v;
    int pilihanJenis = 0;

    while (pilihanJenis != 1 && pilihanJenis != 2) {
        pilihanJenis = inputAngka("Jenis Kendaraan (1. Motor / 2. Mobil ): ");
        if (pilihanJenis != 1 && pilihanJenis != 2) {
            cout << "Pilihan tidak tersedia! Masukkan angka 1 atau 2." << endl;
        }
    }
    v.type = (pilihanJenis == 1) ? "Motor" : "Mobil";
    cout << "Nama/Model Kendaraan : "; getline(cin, v.model);
    cout << "Plat Nomor           : "; getline(cin, v.noPlate);

    if (isPlateExistGlobal(LC, v.noPlate)) {
        cout << "Gagal! Plat nomor " << v.noPlate << " sudah terdaftar di sistem." << endl;
    } else {
        addVehicle(C, v);
        cout << v.type << " " << v.model << " berhasil ditambahkan!" << endl;
    }
}

int main() {
    ListEmployee LE;
    ListCustomer LC;
    ListOrder LO;

    createListEmployee(LE);
    createListCustomers(LC);
    createListOrder(LO);

    seedDataAwal(LE, LC, LO);

    adrCustomer currentUser = NULL;
    int menuAwal = -1;

    while (menuAwal != 0) {
        cout << "\n GOBYUUR CUSTOMER " << endl;
        cout << "1. Registrasi Akun Baru" << endl;
        cout << "2. Login" << endl;
        cout << "0. Keluar" << endl;
        menuAwal = inputAngka("Pilih menu: ");

        if (menuAwal == 1) {
            customer c;
            cout << "\nREGISTRASI AKUN" << endl;
            cout << "Nama Lengkap : "; getline(cin, c.name);
            if (findCustomerByName(LC, c.name) != NULL) {
                cout << "Nama tersebut sudah terdaftar, silakan langsung login." << endl;
            } else {
                adrCustomer baru = addCustomer(LC, c);
                cout << "\nSilakan daftarkan kendaraan pertama Anda:" << endl;
                inputKendaraanBaru(LC, baru);
                cout << "Registrasi berhasil! Silakan login dengan nama " << c.name << "." << endl;
            }

        } else if (menuAwal == 2) {
            string namaLogin;
            cout << "Masukkan Nama Lengkap: "; getline(cin, namaLogin);
            currentUser = findCustomerByName(LC, namaLogin);

            if (currentUser == NULL) {
                cout << "Akun dengan nama tersebut tidak ditemukan!" << endl;
            } else {
                int menuUser = -1;
                while (menuUser != 0) {
                    cout << "\n HALO, " << currentUser->info.name << endl;
                    cout << "1. Order" << endl;
                    cout << "2. Lihat Riwayat Order Saya" << endl;
                    cout << "3. Cetak Struk Order Saya" << endl;
                    cout << "4. Konfirmasi Order Selesai" << endl;
                    cout << "5. Batalkan Order Saya" << endl;
                    cout << "6. Lihat Profil & Kendaraan Saya" << endl;
                    cout << "7. Tambah Kendaraan Baru (Motor / Mobil)" << endl;
                    cout << "8. Edit Plat Nomor Kendaraan" << endl;
                    cout << "9. Hapus Kendaraan" << endl;
                    cout << "0. Logout" << endl;
                    menuUser = inputAngka("Pilih menu: ");

                    if (menuUser == 1) {
                        if (isEmptyVehicle(currentUser->vehicles)) {
                            cout << "Anda belum memiliki kendaraan. Tambahkan dulu di menu 7!" << endl;
                        } else {
                            showMyVehicles(currentUser);
                            int noVeh = inputAngka("Pilih nomor kendaraan: ");
                            adrVehicle V = getVehicleByNumber(currentUser, noVeh);

                            if (V == NULL) {
                                cout << "Pilihan kendaraan tidak valid!" << endl;
                            } else {
                                adrEmployee E = findAvailableEmployee(LE);
                                if (E == NULL) {
                                    cout << "Maaf, semua mitra sedang bertugas. Silakan coba lagi nanti!" << endl;
                                } else {
                                    order ord;
                                    cout << "Tanggal (DD-MM-YYYY) : "; getline(cin, ord.date);
                                    cout << "Lokasi Pencucian     : "; getline(cin, ord.location);

                                    ord.price = (V->info.type == "Motor") ? 30000 : 100000;
                                    ord.status = false;

                                    E->info.isAvailable = false;
                                    adrOrder O = alokasiOrder(ord, E, currentUser, V);
                                    insertLastOrder(LO, O);
                                    cout << "Order untuk " << V->info.type << " berhasil dibuat!" << endl;
                                    cout << "Mitra yang ditugaskan otomatis: " << E->info.name << endl;
                                    cout << "Total biaya: Rp" << ord.price << endl;
                                }
                            }
                        }

                    } else if (menuUser == 2) {
                        showMyOrders(LO, currentUser);

                    } else if (menuUser == 3) {
                        int jml = showMyOrders(LO, currentUser);
                        if (jml > 0) {
                            int noOrd = inputAngka("Pilih nomor order untuk cetak struk: ");
                            showReceiptPtr(getMyOrderByNumber(LO, currentUser, noOrd));
                        }

                    } else if (menuUser == 4) {
                        int jml = showMyOrders(LO, currentUser);
                        if (jml > 0) {
                            int noOrd = inputAngka("Pilih nomor order yang sudah selesai: ");
                            adrOrder target = getMyOrderByNumber(LO, currentUser, noOrd);
                            if (target == NULL) {
                                cout << "Pilihan order tidak valid." << endl;
                            } else {
                                target->info.status = true;
                                if (target->emp != NULL) {
                                    target->emp->info.isAvailable = true;
                                }
                                cout << "Terima kasih! Order selesai & mitra kembali tersedia." << endl;
                            }
                        }

                    } else if (menuUser == 5) {
                        int jml = showMyOrders(LO, currentUser);
                        if (jml > 0) {
                            int noOrd = inputAngka("Pilih nomor order yang ingin dibatalkan: ");
                            deleteOrderPtr(LO, getMyOrderByNumber(LO, currentUser, noOrd));
                        }

                    } else if (menuUser == 6) {
                        cout << "\n PROFIL ANDA " << endl;
                        cout << "Nama : " << currentUser->info.name << endl;
                        showMyVehicles(currentUser);

                    } else if (menuUser == 7) {
                        cout << "\n TAMBAH KENDARAAN BARU" << endl;
                        inputKendaraanBaru(LC, currentUser);

                    } else if (menuUser == 8) {
                        if (isEmptyVehicle(currentUser->vehicles)) {
                            cout << "Anda belum memiliki kendaraan." << endl;
                        } else {
                            showMyVehicles(currentUser);
                            int noVeh = inputAngka("Pilih nomor kendaraan yang ingin diubah plat nomornya: ");
                            adrVehicle V = getVehicleByNumber(currentUser, noVeh);
                            if (V == NULL) {
                                cout << "Pilihan kendaraan tidak valid!" << endl;
                            } else {
                                string newPlate;
                                cout << "Plat nomor lama : " << V->info.noPlate << endl;
                                cout << "Plat nomor baru : "; getline(cin, newPlate);
                                if (editVehiclePlate(LC, V, newPlate)) {
                                    cout << "Plat nomor berhasil diperbarui menjadi " << V->info.noPlate << "!" << endl;
                                } else {
                                    cout << "Gagal! Plat nomor " << newPlate << " sudah dipakai kendaraan lain." << endl;
                                }
                            }
                        }

                    } else if (menuUser == 9) {
                        if (isEmptyVehicle(currentUser->vehicles)) {
                            cout << "Anda belum memiliki kendaraan." << endl;
                        } else {
                            showMyVehicles(currentUser);
                            int noVeh = inputAngka("Pilih nomor kendaraan yang ingin dihapus: ");
                            adrVehicle V = getVehicleByNumber(currentUser, noVeh);
                            deleteVehicleFromCustomer(currentUser, V, LO);
                        }

                    } else if (menuUser != 0) {
                        cout << "Menu tidak tersedia! Pilih angka 0 sampai 9." << endl;
                    }
                }
                currentUser = NULL;
            }
        } else if (menuAwal != 0) {
            cout << "Menu tidak tersedia! Pilih angka 0, 1, atau 2." << endl;
        }
    }

    return 0;
}
