#include <iostream>
#include <cstdio>

using namespace std;

struct Karyawan {
    int id;
    char nama[50];
};

struct Barang {
    char nama[50];
    int harga;
    int stok;
};

bool sama(const char a[], const char b[]) {
    int i = 0;
    while(a[i] != '\0' && b[i] != '\0') {
        if(a[i] != b[i]) {
            return false;
        }
        i++;
    }
    return a[i] == b[i];
}

int bandingkanString(const char a[], const char b[]) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        i++;
    }
    return a[i] - b[i];
}

void sortNamaBarang(Barang b[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (bandingkanString(b[j].nama, b[j+1].nama) > 0) {
                Barang temp = b[j];
                b[j] = b[j+1];
                b[j+1] = temp;
            }
        }
    }
}

void garis() {
    cout << "\n====================================\n";
}

void tambahKaryawan() {
    FILE *file = fopen("karyawan.txt", "a");
    if(file == NULL) {
        cout << "File tidak dapat dibuka\n";
        return;
    }

    int n;
    cout << "Jumlah karyawan : ";
    cin >> n;

    Karyawan *k = new Karyawan[n];

    for(int i = 0; i < n; i++) {
        cout << "\nData ke " << i + 1 << endl;
        cout << "ID   : ";
        cin >> k[i].id;
        cout << "Nama : ";
        cin >> ws;
        cin.getline(k[i].nama, 50);

        fprintf(file, "%d %s\n", k[i].id, k[i].nama);
    }

    fclose(file);
    cout << "\nData berhasil disimpan\n";
    delete[] k;
}

void lihatKaryawan() {
    FILE *file = fopen("karyawan.txt", "r");
    if(file == NULL) {
        cout << "Data karyawan belum ada\n";
        return;
    }

    Karyawan k;
    garis();
    cout << "        DATA KARYAWAN\n";
    garis();

    while(fscanf(file, "%d %s", &k.id, k.nama) != EOF) {
        cout << "ID   : " << k.id << endl;
        cout << "Nama : " << k.nama << endl;
        cout << "----------------------\n";
    }
    fclose(file);
}

void cariKaryawan() {
    FILE *file = fopen("karyawan.txt", "r");
    if(file == NULL) {
        cout << "Data karyawan belum ada\n";
        return;
    }

    int cari;
    cout << "Masukkan ID Karyawan : ";
    cin >> cari;

    Karyawan k;
    bool ditemukan = false;

    while(fscanf(file, "%d %s", &k.id, k.nama) != EOF) {
        if(k.id == cari) {
            cout << "\nData ditemukan\n";
            cout << "Nama : " << k.nama << endl;
            ditemukan = true;
            break;
        }
    }

    if(!ditemukan) {
        cout << "Data tidak ditemukan\n";
    }
    fclose(file);
}

void tambahBarang() {
    FILE *file = fopen("barang.txt", "a");
    if(file == NULL) {
        cout << "File tidak dapat dibuka\n";
        return;
    }

    int n;
    cout << "Jumlah barang : ";
    cin >> n;

    Barang *b = new Barang[n];

    for(int i = 0; i < n; i++) {
        cout << "\nBarang ke " << i + 1 << endl;
        cout << "Nama  : ";
        cin >> b[i].nama;
        cout << "Harga : ";
        cin >> b[i].harga;
        cout << "Stok  : ";
        cin >> b[i].stok;

        fprintf(file, "%s %d %d\n", b[i].nama, b[i].harga, b[i].stok);
    }

    fclose(file);
    cout << "\nData barang berhasil disimpan\n";
    delete[] b;
}

void bubbleSort(Barang b[], int n) {
    for(int i = 0; i < n - 1; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(b[j].harga > b[j+1].harga) {
                Barang temp = b[j];
                b[j] = b[j+1];
                b[j+1] = temp;
            }
        }
    }
}

int partition(Barang b[], int low, int high) {
    int pivot = b[high].harga;
    int i = low - 1;

    for(int j = low; j < high; j++) {
        if(b[j].harga > pivot) {
            i++;
            Barang temp = b[i];
            b[i] = b[j];
            b[j] = temp;
        }
    }
    Barang temp = b[i+1];
    b[i+1] = b[high];
    b[high] = temp;

    return i + 1;
}

void quickSort(Barang b[], int low, int high) {
    if(low < high) {
        int pi = partition(b, low, high);
        quickSort(b, low, pi - 1);
        quickSort(b, pi + 1, high);
    }
}

void lihatBarang() {
    FILE *file = fopen("barang.txt", "r");
    if(file == NULL) {
        cout << "Data barang belum ada\n";
        return;
    }

    Barang b[100];
    int n = 0;

    while(n < 100 && fscanf(file, "%s %d %d", b[n].nama, &b[n].harga, &b[n].stok) != EOF) {
        n++;
    }
    fclose(file);

    if(n == 0) {
        cout << "Data barang kosong\n";
        return;
    }

    int pilih;
    cout << "\n1. Ascending (Bubble Sort)\n";
    cout << "2. Descending (Quick Sort)\n";
    cout << "Pilih sorting : ";
    cin >> pilih;

    if(pilih == 1) {
        bubbleSort(b, n);
    } else {
        quickSort(b, 0, n - 1);
    }

    garis();
    cout << "           DATA BARANG\n";
    garis();

    for(int i = 0; i < n; i++) {
        cout << "Data barang ke- " << i + 1 << endl;
        cout << b[i].nama << endl;
        cout << b[i].harga << endl;
        cout << b[i].stok << endl;
        garis();
    }
}

void editBarang() {
    FILE *file = fopen("barang.txt", "r");
    if (file == NULL) {
        cout << "Data barang belum ada\n";
        return;
    }

    Barang b[100];
    int n = 0;
    while (n < 100 && fscanf(file, "%s %d %d", b[n].nama, &b[n].harga, &b[n].stok) != EOF) {
        n++;
    }
    fclose(file);

    char cari[50];
    cout << "Masukkan nama barang yang ingin diedit: ";
    cin >> cari;

    bool ditemukan = false;
    for (int i = 0; i < n; i++) {
        if (sama(b[i].nama, cari)) {
            cout << "\nData ditemukan\n";
            cout << "Nama  : " << b[i].nama << endl;
            cout << "Harga : " << b[i].harga << endl;
            cout << "Stok  : " << b[i].stok << endl;

            cout << "\nMasukkan data baru\n";
            cout << "Nama Barang: ";
            cin >> b[i].nama;
            cout << "Harga Barang: ";
            cin >> b[i].harga;
            cout << "Stok Barang: ";
            cin >> b[i].stok;

            ditemukan = true;
            break;
        }
    }

    if (ditemukan) {
        file = fopen("barang.txt", "w");
        for (int i = 0; i < n; i++) {
            fprintf(file, "%s %d %d\n", b[i].nama, b[i].harga, b[i].stok);
        }
        fclose(file);
        cout << "\nData berhasil diupdate\n";
    } else {
        cout << "Barang tidak ditemukan\n";
    }
}

void cariBarang() {
    FILE *file = fopen("barang.txt", "r");
    if (file == NULL) {
        cout << "Data barang belum ada\n";
        return;
    }

    Barang b[100];
    int n = 0;
    while (n < 100 && fscanf(file, "%s %d %d", b[n].nama, &b[n].harga, &b[n].stok) != EOF) {
        n++;
    }
    fclose(file);

    int metode;
    cout << "\n1. Sequential Search\n";
    cout << "2. Binary Search\n";
    cout << "Pilih metode: ";
    cin >> metode;

    char cari[50];
    cout << "Masukkan nama barang: ";
    cin >> cari;

    bool ditemukan = false;
    int indeksDitemukan = -1;

    if (metode == 1) {
        for (int i = 0; i < n; i++) {
            if (sama(b[i].nama, cari)) {
                indeksDitemukan = i;
                ditemukan = true;
                break;
            }
        }
    } else if (metode == 2) {
        sortNamaBarang(b, n); 
        
        int low = 0, high = n - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            int hasilBanding = bandingkanString(b[mid].nama, cari);

            if (hasilBanding == 0) {
                indeksDitemukan = mid;
                ditemukan = true;
                break;
            }
            if (hasilBanding < 0) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }

    if (ditemukan) {
        cout << "\nBarang ditemukan\n";
        cout << "Nama  : " << b[indeksDitemukan].nama << endl;
        cout << "Harga : " << b[indeksDitemukan].harga << endl;
        cout << "Stok  : " << b[indeksDitemukan].stok << endl;
    } else {
        cout << "\nBarang tidak ditemukan\n";
    }
}

void menuAdmin() {
    int pilih;
    do {
        garis();
        cout << "            MENU ADMIN\n";
        garis();
        cout << "1. Tambah data karyawan\n";
        cout << "2. Lihat data karyawan\n";
        cout << "3. Cari data karyawan\n";
        cout << "4. Logout\n";
        cout << "Pilih menu : ";
        cin >> pilih;

        if(pilih == 1) tambahKaryawan();
        else if(pilih == 2) lihatKaryawan();
        else if(pilih == 3) cariKaryawan();

    } while(pilih != 4);
}

void menuKaryawan() {
    int pilih;
    do {
        garis();
        cout << "         MENU KARYAWAN\n";
        garis();
        cout << "1. Tambah data barang\n";
        cout << "2. Lihat data barang\n";
        cout << "3. edit data barang\n";
        cout << "4. cari data barang\n";
        cout << "5. Logout\n";
        cout << "Pilih menu : ";
        cin >> pilih;

        if(pilih == 1) tambahBarang();
        else if(pilih == 2) lihatBarang();
        else if(pilih == 3) editBarang();
        else if(pilih == 4) cariBarang();

    } while(pilih != 5);
}

int main() {
    int menu;
    do {
        garis();
        cout << "===== WELCOME TO COCOA HEAVEN ======\n";
        garis();
        cout << "1. Login Admin\n";
        cout << "2. Karyawan\n";
        cout << "3. keluar\n";
        garis();
        cout << "Masukkan pilihan menu: ";
        cin >> menu;

       if(menu == 1) {
    char user[20];
    char pass[20];

    while(true) {
        cout << "Username: ";
        cin >> user;
        cout << "Password: ";
        cin >> pass;

        if(sama(user, "admin") && sama(pass, "123")) {
            cout << "\nSelamat Datang\n";
            menuAdmin();
            break;
        } else {
            cout << "\nUsername atau Password salah, coba lagi\n";
        }
    }
}

        else if(menu == 2) {
            cout << "\nSelamat Datang\n";
            menuKaryawan();
        }

    } while(menu != 3);

    cout << "\nBerhaisl keluar\n";
    return 0;
}
