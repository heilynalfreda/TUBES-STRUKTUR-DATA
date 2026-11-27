# Sistem Data Berobat (Multi Linked-List)

Aplikasi konsol berbasis **C++** dengan implementasi **Abstract Data Type (ADT)** menggunakan **Multi Linked-List** untuk memodelkan data dokter, data pasien, serta relasi many-to-many di antara keduanya.

## Deskripsi & Aturan Relasi
Sistem mengelola relasi pengobatan antara dokter dan pasien dengan aturan:
- **Satu dokter** dapat menangani **banyak pasien**.
- **Satu pasien** dapat meminta penanganan dari **banyak dokter**, dengan batas **maksimal 5 dokter**.

## Fungsionalitas
1. **Penambahan dokter** — menambahkan data dokter baru ke dalam sistem.
2. **Penambahan pasien** — menambahkan data pasien baru ke dalam sistem.
3. **Penentuan relasi dokter dan pasien (dan sebaliknya)** — menghubungkan dokter dengan pasien atau pasien dengan dokter (dengan validasi batas maksimal 5 dokter per pasien).
4. **Menghapus data dokter tertentu** — menghapus data dokter beserta relasi terkait.
5. **Menghapus data pasien tertentu** — menghapus data pasien beserta relasi terkait.
6. **Menampilkan data keseluruhan pasien beserta data dokternya** — menampilkan daftar seluruh pasien dan dokter yang menangani masing-masing pasien.
7. **Menampilkan data pasien yang ditangani dokter tertentu** — mencari dokter tertentu dan menampilkan daftar pasien yang ditanganinya.
8. **Menampilkan data dokter yang menangani seorang pasien tertentu** — mencari pasien tertentu dan menampilkan daftar dokter yang menanganinya.
