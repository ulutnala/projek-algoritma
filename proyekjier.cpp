#include <iostream>
#include <string>
using namespace std;

struct Menu {
    string nama;
    int harga;
};

class CoffeeShop {
private:
    Menu menu[2][20]; 
    string kategori[2];
    int jumlahMenu[2];
    string adminPassword;

public:
    CoffeeShop() {
        kategori[0] = "Minuman";
        kategori[1] = "Makanan";
        jumlahMenu[0] = 5;
        jumlahMenu[1] = 5;
        adminPassword = "aldokjomblok";

        string awalMinuman[] = {"Espresso", "Americano", "Cappuccino", "Coffee Latte", "Matcha Latte"};
        int hargaMinuman[] = {18000, 20000, 25000, 25000, 27000};
        for (int j = 0; j < 5; j++) {
            menu[0][j].nama = awalMinuman[j];
            menu[0][j].harga = hargaMinuman[j];
        }

        string awalMakanan[] = {"Roti Bakar", "French Fries", "Burger", "Sandwich", "Brownies"};
        int hargaMakanan[] = {15000, 18000, 30000, 28000, 20000};
        for (int j = 0; j < 5; j++) {
            menu[1][j].nama = awalMakanan[j];
            menu[1][j].harga = hargaMakanan[j];
        }
    }

    void tampilMenu() {
        cout << "\n===== DAFTAR MENU =====\n";
        for (int i = 0; i < 2; i++) {
            cout << "\nKategori : " << kategori[i] << endl;

            for (int j = 0; j < jumlahMenu[i]; j++) {
                
                cout << j + 1 << ". " << menu[i][j].nama << " Rp " << menu[i][j].harga << endl;
            }
        }
    }

    void sorting() {
        int n = jumlahMenu[0];
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (menu[0][j].harga > menu[0][j + 1].harga) {
                    
                    Menu temp = menu[0][j];
                    menu[0][j] = menu[0][j + 1];
                    menu[0][j + 1] = temp;
                }
            }
        }

        cout << "\n=== MINUMAN TERMURAH ===\n";
        for (int i = 0; i < jumlahMenu[0]; i++) {
            cout << menu[0][i].nama << " Rp " << menu[0][i].harga << endl;
        }
    }

    void searching() {
        string cari;
        cout << "\nCari menu : ";
        cin.ignore();
        getline(cin, cari);

        bool ketemu = false;
        for (int i = 0; i < 2; i++) {
            for (int j = 0; j < jumlahMenu[i]; j++) {
                if (menu[i][j].nama == cari) {
                    cout << "\nMenu ditemukan\n";
                    cout << menu[i][j].nama << " Rp " << menu[i][j].harga << endl;
                    ketemu = true;
                }
            }
        }

        if (!ketemu) {
            cout << "Menu tidak ditemukan\n";
        }
    }

    void pesan() {
        int pilihMenu, pilihKategori, jumlah;
        tampilMenu();

        cout << "\nPilih kategori (1-2) : ";
        cin >> pilihKategori;
        int idx = pilihKategori - 1;

        if (idx < 0 || idx > 1) {
            cout << "Kategori tidak valid!\n";
            return;
        }

        cout << "Pilih nomor menu : ";
        cin >> pilihMenu;
        if (pilihMenu < 1 || pilihMenu > jumlahMenu[idx]) {
            cout << "Nomor menu tidak valid!\n";
            return;
        }

        cout << "Jumlah beli : ";
        cin >> jumlah;
        
        int total = menu[idx][pilihMenu - 1].harga * jumlah;
        cout << "\nTotal Bayar : Rp " << total << endl;
    }

    void tambahMenu() {
        int kat;
        cout << "\nPilih Kategori untuk ditambah (1. Minuman, 2. Makanan): ";
        cin >> kat;
        int idx = kat - 1;

        if (idx < 0 || idx > 1) {
            cout << "Kategori tidak valid!\n";
            return;
        }
        if (jumlahMenu[idx] >= 20) {
            cout << "Gagal! Slot menu penuh (Maksimal 20).\n";
            return;
        }
        string namaBaru;
        int hargaBaru;

        cin.ignore();
        cout << "Masukkan nama menu baru: ";
        getline(cin, namaBaru);

        cout << "Masukkan harga menu baru: ";
        cin >> hargaBaru;

        menu[idx][jumlahMenu[idx]].nama = namaBaru;
        menu[idx][jumlahMenu[idx]].harga = hargaBaru;

        jumlahMenu[idx]++;
        cout << "Menu berhasil ditambahkan!\n";
    }

    void hapusMenu() {
        int kat, nomor;
        tampilMenu();

        cout << "\nPilih Kategori menu yang ingin dihapus (1. Minuman, 2. Makanan): ";
        cin >> kat;
        int idx = kat - 1;

        cout << "Masukkan nomor menu yang ingin dihapus: ";
        cin >> nomor;
        int targetIdx = nomor - 1;

        if (targetIdx < 0 || targetIdx >= jumlahMenu[idx]) {
            cout << "Nomor menu tidak ada jier!" << endl;
            return;
        }
        for (int i = targetIdx; i < jumlahMenu[idx] - 1; i++) {
            menu[idx][i] = menu[idx][i + 1];
        }

        jumlahMenu[idx]--;
        cout << "Menu berhasil dihapus!\n";
    }

    void menuAdmin() {
        string password;
        cout << "\nMasukkan Password Admin: ";
        cin >> password;

        if (password != adminPassword) {
            cout << "Password salah! Akses ditolak awiakwoakoakwoka.\n";
            return;
        }

        int pilihanAdmin;
        do {
            cout << "\n====================";
            cout << "\n    HALAMAN ADMIN";
            cout << "\n====================";
            cout << "\n1. Tambah Menu";
            cout << "\n2. Hapus Menu";
            cout << "\n3. Lihat Menu";
            cout << "\n4. Kembali ke Menu Utama";
            cout << "\nPilih : ";
            cin >> pilihanAdmin;

            switch (pilihanAdmin) {
                case 1: tambahMenu(); 
				break;
                case 2: hapusMenu(); 
				break;
                case 3: tampilMenu(); 
				break;
                case 4: cout << "Keluar dari menu admin...\n"; 
				break;
                default: cout << "Pilihan salah\n";
            }
        } while (pilihanAdmin != 4);
    }
};

int main() {
    CoffeeShop *shop = new CoffeeShop();
    int pilihan;

    do {
        cout << "\n====================";
        cout << "\n     COFFEE SHOP";
        cout << "\n====================";
        cout << "\n1. Lihat Menu";
        cout << "\n2. Pembelian";
        cout << "\n3. Sorting";
        cout << "\n4. Searching";
        cout << "\n5. Admin";
        cout << "\n6. Keluar";
        cout << "\nPilih : ";
        cin >> pilihan;

        switch (pilihan) {
            case 1: shop->tampilMenu(); 
			break;
            case 2: shop->pesan(); 
			break;
            case 3: shop->sorting(); 
			break;
            case 4: shop->searching(); 
			break;
            case 5: shop->menuAdmin(); 
			break;
            case 6: cout << "Terima kasih\n"; 
			break;
            default: cout << "Pilihan salah\n";
        }
    } while (pilihan != 6);

    delete shop; 
    return 0;
}
