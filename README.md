# Cocoa Heaven Management System

Sistem manajemen berbasis teks (*Command Line Interface*) yang ditulis dalam bahasa C++ untuk mengelola data karyawan dan inventaris barang pada toko "Cocoa Heaven". Aplikasi ini memanfaatkan struktur data kustom (`struct`), operasi baca-tulis file teks (*file handling*), serta implementasi algoritma pengurutan (*sorting*) dan pencarian (*searching*).

---

## ✨ Fitur Utama

* **Autentikasi Admin:** Panel login aman dengan kredensial khusus untuk mengakses menu manajemen karyawan.
* **Manajemen Karyawan:** Fitur untuk menambah dan menyimpan data karyawan (`karyawan.txt`), melihat daftar seluruh karyawan, serta mencari data spesifik berdasarkan ID.
* **Manajemen Inventaris Barang:**
* Menambah dan merekam data barang ke dalam file (`barang.txt`).
* Menampilkan daftar barang dengan opsi pengurutan *Ascending* menggunakan *Bubble Sort* atau *Descending* menggunakan *Quick Sort*.
* Mengubah/mengedit informasi barang secara dinamis.
* Pencarian data barang menggunakan metode *Sequential Search* atau *Binary Search*.



---

## 🛠️ Teknologi & Konsep yang Digunakan

* **C++:** Bahasa pemrograman inti yang digunakan.
* **File Handling (`<cstdio>`):** Penyimpanan data persisten menggunakan file teks eksternal.
* **Algoritma & Struktur Data:** *Bubble Sort*, *Quick Sort*, *Sequential Search*, *Binary Search*, dan alokasi memori dinamis (`new`/`delete`).

---

## 📂 Struktur Menu Utama

```text
===== WELCOME TO COCOA HEAVEN ======
1. Login Admin (Tambah, Lihat, Cari Karyawan)
2. Karyawan    (Tambah, Lihat, Edit, Cari Barang)
3. Keluar

```

---

