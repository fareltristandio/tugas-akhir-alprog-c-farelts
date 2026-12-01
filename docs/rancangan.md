# Rancangan Program: Sistem Manajemen Pakaian Kuliah Anak Kost

## 1. Pseudocode Alur Utama Program

```
ALGORITMA manajemenPakaian
DEKLARASI
    CONST MAX_DATA = 25
    TYPE Pakaian = RECORD
        kodePakaian      : STRING
        nama             : STRING
        kategori         : STRING
        batas_pakai      : INTEGER
        sudah_dipakai    : INTEGER
        status           : STRING   // "Bersih", "Kotor", "Cuci Sendiri", "Laundry"
        sisa_hari_kering : INTEGER
    END RECORD

    daftarPakaian : ARRAY[0..MAX_DATA-1] OF Pakaian
    jumlahData    : INTEGER
    pilihan       : INTEGER

ALGORITMA UTAMA
    jumlahData <- 0
    PANGGIL inisialisasiDataContoh(daftarPakaian, jumlahData)

    REPEAT
        PANGGIL tampilkanRingkasanDanPeringatan(daftarPakaian, jumlahData)
        TAMPILKAN Menu Utama (1..7, 0 untuk Keluar)
        BACA pilihan

        CASE pilihan OF
            1 : PANGGIL tampilkanSemuaPakaian(daftarPakaian, jumlahData)
            2 : PANGGIL tambahPakaian(daftarPakaian, jumlahData)
            3 : PANGGIL pakaiPakaianKuliah(daftarPakaian, jumlahData)
            4 : PANGGIL kelolaCucianDanHari(daftarPakaian, jumlahData)
            5 : PANGGIL urutkanPakaian(daftarPakaian, jumlahData)
            6 : PANGGIL cariPakaian(daftarPakaian, jumlahData)
            0 : TAMPILKAN "Program selesai. Terima kasih!"
            DEFAULT : TAMPILKAN "Pilihan tidak valid!"
        END CASE
    UNTIL pilihan = 0
END ALGORITMA
```

Nama Atribut,Tipe Data,Ukuran,Keterangan
kodePakaian, char[10]. Kode unik pakaian (contoh: BJ01, BJ02)"
nama,char[],50,Nama atau deskripsi singkat pakaian (contoh: Kemeja Putih Polos)
kategori,char[],20,"Jenis pakaian (Kemeja, Kaos, Celana, Luaran)"
batas_pakai,int,-,Maksimal pemakaian sebelum wajib dicuci (1–5 kali)
sudah_dipakai,int,-,Jumlah pemakaian berjalan sejak terakhir kali bersih
status,char[],20,"Status saat ini (Bersih, Kotor, Cuci Sendiri, Laundry)"
sisa_hari_kering,int,-,"Estimasi hari selesai (0 jika bersih/kotor, 1 cuci sendiri, 2–3 laundry)"
