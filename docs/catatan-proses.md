# Catatan Proses Pengerjaan

Catatan proses ini mendokumentasikan tahapan pengerjaan proyek **Sistem Manajemen Pakaian** mulai dari perumusan masalah hingga penyelesaian dokumentasi dan persiapan presentasi.

---

## Entri 1, tanggal 27 November 2026 | Tahap 1: Persiapan Struktur Repositori dan Identifikasi Masalah

- **Pekerjaan yang dilakukan:** Membuat keseluruhan struktur folder dan berkas repositori sesuai panduan modul (`src/`, `docs/`, `README.md`), mulai mengidentifikasi beberapa permasalahan sehari-hari di lingkungan mahasiswa, menentukan masalah yang ingin dibahas, serta mulai menyusun `docs/usulan-masalah.md` dan `docs/rancangan.md`.
- **Kendala atau keputusan:** Dari beberapa ide masalah yang dikenali, diputuskan untuk memilih masalah pengelolaan pakaian pada mahasiswa karena cakupannya jelas, dekat dengan pengalaman pribadi, dan membutuhkan pengolahan sekumpulan data (pencatatan, status, pencarian, dan pengurutan).
- **Perubahan yang dibuat:** Memfokuskan pengerjaan dari yang sebelumnya mencoba mengembangkan beberapa ide sekaligus menjadi satu topik terarah, yaitu **Sistem Manajemen Pakaian**.

---

## Entri 2, tanggal 1 Desember 2026 | Tahap 2: Penyelesaian Usulan, Rancangan, dan Program Awal

- **Pekerjaan yang dilakukan:** Merampungkan isi `docs/usulan-masalah.md` dan `docs/rancangan.md`, serta mulai menulis kode program awal hingga mampu menerima input data pakaian, memilih hari awal, dan menampilkan dashboard inventaris.
- **Kendala atau keputusan:** Mengalami kesulitan saat membuat dan menyertakan bagan *flowchart* dalam bentuk gambar ke dalam file Markdown (`.md`).
- **Perubahan yang dibuat:** Mengubah format *flowchart* dari gambar statis menjadi diagram berbasis kode langsung di dalam Markdown menggunakan sintaks **Mermaid** (`flowchart TD`).

---

## Entri 3, tanggal 2 Desember 2026 | Tahap 3: Penambahan Fitur Lanjutkan Hari dan Pencatatan Pemakaian

- **Pekerjaan yang dilakukan:** Menambahkan fitur melanjutkan hari (`lanjutkanHari`), pencatatan pemakaian harian (`catatPemakaian`), dan menu keluar program pada kode non-final.
- **Kendala atau keputusan:** Mengalami kesulitan dalam mengubah dan memperbarui string status pakaian (`Bersih`, `Kotor`, dan `Dicuci`), serta belum mengetahui cara menerima input nama pakaian yang terdiri dari lebih dari satu kata (mengandung spasi) agar tersimpan utuh ke dalam variabel.
- **Perubahan yang dibuat:** Memperbarui status pakaian secara langsung menggunakan fungsi `sprintf()` ketika kondisi batas pemakaian terpenuhi, serta mengubah format `scanf` pada input nama pakaian menggunakan `" %19[^\n]"` agar spasi ikut terbaca sampai tombol Enter ditekan.

**Cuplikan kode sesudah perbaikan:**
```c
printf("Tipe Baju        : ");
scanf(" %19[^\n]", pakaian[i].tipe);
...
if(pakaian[i].jumlahPemakaian >= batas){
    sprintf(pakaian[i].status, "Kotor");
}
else{
    sprintf(pakaian[i].status, "Bersih");
}
```

---

## Entri 4, tanggal 3 Desember 2026 | Tahap 4: Implementasi Empat Fitur Utama dan Perbaikan Logika

- **Pekerjaan yang dilakukan:** Menyelesaikan empat fitur lanjutan pada menu utama, yaitu **Detail Pencucian**, **Detail Seluruh Pakaian**, **Tambah/Hapus Pakaian**, serta **Searching dan Sorting**.
- **Kendala atau keputusan:**
  - Kesulitan memodifikasi nilai variabel (seperti `jumlahBaju` dan `jumlahCelana`) di dalam fungsi `void` agar perubahannya terbaca di fungsi lain.
  - Ditemukan beberapa cacat logika pada draf kode sebelumnya: pakaian yang sama masih bisa dipilih dua kali dalam satu hari, pakaian tetap bisa dihapus saat jumlah kategori kosong/tersisa satu, pakaian bersih ikut terdampak alur pencucian yang belum dipisahkan dengan rapi, serta perulangan pengurutan bermasalah saat jumlah data kategori bernilai `0`.
- **Perubahan yang dibuat:**
  - Mempelajari penggunaan *pointer* (`&` dan `*`) untuk parameter fungsi `tambahPakaian()`, `hapusPakaian()`, dan `manajemenLemari()`.
  - Memisahkan logika pemilihan per kategori ke fungsi `catatKategori()` dengan array penanda `sudahDipilih[100]` dan validasi status `'B'` (`Bersih`) agar pakaian kotor atau yang sudah dipilih di hari yang sama tidak dapat dipilih kembali.
  - Menambahkan pengecekan `if(jumlah == 0)` pada `bubbleSort()` dan `linearSearch()`, serta membatasi penghapusan agar tidak menghapus pakaian jika jumlahnya hanya tersisa 1 di lemari.

**Cuplikan kode sebelum dan sesudah (validasi status bersih dan pencegahan pilihan ganda):**
```c
// Sebelum (pada kode non-final): belum ada pengecekan status bersih/kotor
for(int j = 0; j < i; j++){
    if(pilihanBaju[i] == pilihanBaju[j]){
        printf("Baju sudah dipilih sebelumnya!\n");
        valid = 0;
        break;
    }
}
```

```c
// Sesudah (pada kode final): menggunakan penanda sudahDipilih[] & cek status 'B'
if(pilihan < 1 || pilihan > jumlah){
    printf("Nomor tidak valid!\n");
    valid = 0;
}
else if(pakaian[pilihan - 1].status[0] != 'B'){
    printf("Pakaian tidak bersih!\n");
    valid = 0;
}
else if(sudahDipilih[pilihan - 1] == 1){
    printf("Pakaian sudah dipilih!\n");
    valid = 0;
}
```

---

## Entri 5, tanggal 5 Desember 2026 | Tahap 5: Perbaikan Celah Input dan Penyempurnaan Tampilan

- **Pekerjaan yang dilakukan:** Menguji program dengan berbagai skenario input ekstrem untuk mencari celah, memperbaiki penanganan buffer input, serta merapikan tampilan dashboard dan daftar pakaian di terminal.
- **Kendala atau keputusan:** Ditemukan celah saat pengguna memasukkan huruf atau simbol pada `scanf("%d", ...)` yang menyebabkan program mengalami *infinite loop*, nama pakaian yang lebih dari 19 karakter merusak input berikutnya, dan pencarian berhenti pada kecocokan pertama.
- **Perubahan yang dibuat:**
  - Meningkatkan kapasitas nama pakaian pada `struct data` dari `char tipe[20]` (`" %19[^\n]"`) menjadi `char tipe[50]` (`" %49[^\n]"`).
  - Menambahkan pengecekan `if(scanf("%9d", ...) != 1)` diikuti `scanf("%*[^\n]");` di luar blok `if` pada seluruh input angka untuk membuang sisa karakter dan huruf dari buffer tanpa `getchar()` serta mencegah *overflow* angka.
  - Menghapus `break;` pada `linearSearch()` agar seluruh pakaian dengan nama yang sama tetap ditampilkan.

**Cuplikan kode sebelum dan sesudah:**
```c
// Sebelum
char tipe[20];
scanf(" %19[^\n]", pakaian[i].tipe);
scanf("%d", &pilihan);
```

```c
// Sesudah
char tipe[50];
if(scanf(" %49[^\n]", pakaian[i].tipe) != 1) pakaian[i].tipe[0] = '\0';
scanf("%*[^\n]");

if(scanf("%9d", &pilihan) != 1){
    pilihan = 0;
}
scanf("%*[^\n]");
```

---

## Entri 6, tanggal 6 Desember 2026 | Tahap 6: Penyusunan README, Laporan, dan Pengujian

- **Pekerjaan yang dilakukan:** Menyusun `README.md`, `docs/laporan.md`, serta `docs/pengujian.md` berdasarkan kode program final dan hasil uji coba skenario di terminal.
- **Kendala atau keputusan:** Terkadang mengalami kesulitan dalam memilih diksi yang tepat untuk menuangkan alur pemikiran dan cara kerja kode ke dalam bentuk teks dokumentasi yang terstruktur dan mudah dipahami pembaca.
- **Perubahan yang dibuat:** Menyusun kerangka poin-poin inti untuk setiap file terlebih dahulu agar cakupan pembahasannya terpetakan jelas, kemudian mengisi setiap bagian secara bertahap dengan mengacu langsung pada kode final di `src/main.c`.

---

## Entri 7, tanggal 7 Desember 2026 | Tahap 7: Penyusunan Catatan Proses dan Pernyataan Penggunaan AI

- **Pekerjaan yang dilakukan:** Menyusun file `docs/catatan-proses.md` dan mempersiapkan `docs/penggunaan-ai.md`.
- **Kendala atau keputusan:** Kurangnya pencatatan rutin pada setiap kendala dan perubahan saat proses *coding* berlangsung membuat penyusunan catatan proses memakan waktu lebih lama karena harus menelusuri kembali riwayat pengerjaan dan kode non-final.
- **Perubahan yang dibuat:** Mendata ulang urutan tahapan beserta tanggal pengerjaan, lalu menyusun entri catatan berdasarkan kendala nyata dan perbaikan yang benar-benar dilakukan pada masing-masing tahap.

---

## Entri 8, tanggal 8 Desember 2026 | Tahap 8: Pembuatan Video Presentasi dan Finalisasi Repositori

- **Pekerjaan yang dilakukan:** Merekam video presentasi demo program maksimal 3 menit, mengunggahnya agar dapat diakses tanpa permintaan izin, serta memasukkan tautan video ke dalam `README.md`.
- **Kendala atau keputusan:** Masih kurang terbiasa berbicara di depan kamera sehingga proses pengambilan video berpotensi diulang beberapa kali akibat kesalahan penyampaian.
- **Perubahan yang dibuat:** Menuliskan teks gambaran atau poin-poin inti mengenai hal yang akan disampaikan (masalah, demo fitur, potongan kode inti, dan kendala pengembangan) terlebih dahulu agar penyampaian saat perekaman lebih terarah dan tidak melewati batas waktu 3 menit.
