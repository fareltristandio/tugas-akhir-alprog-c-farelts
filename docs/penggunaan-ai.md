# Pernyataan Penggunaan AI dan Sumber Lain

## Pernyataan

Saya menggunakan AI dalam tugas ini. Bantuan yang saya peroleh adalah bantuan belajar dan pemahaman konsep (meliputi penggunaan `sprintf`, `struct`, format specifier untuk input beberapa kata dengan spasi, serta *pointer*), masukan mengenai kesalahan validasi atau celah input, mencari celah input atau cacat algoritma, dan bantuan dalam mengatur alur pengerjaan program berdasarkan rancangan awal; bagian yang terpengaruh adalah penerapan fungsi, format specifier, validasi input, penanganan beberapa celah input, dan struktur data yang penggunaannya dipelajari dengan bantuan AI; kontribusi saya adalah menyusun usulan masalah, membuat rancangan, menulis serta menguji program dari awal hingga selesai, menyusun seluruh berkas dokumentasi lainnya pada folder `docs/` dan `README.md`, serta membuat video presentasi; dan cara saya memeriksa hasilnya adalah dengan mencoba menerapkannya langsung ke dalam kode, lalu mengompilasi dan menjalankan program C menggunakan compiler GCC untuk menguji berbagai kasus yang penyelesaiannya dibantu saran AI, seperti input berspasi dan validasi input.

---

## Interaksi AI Paling Berpengaruh

### Interaksi 1 — Cara Menerima dan Menyimpan Input Karakter dengan Spasi
- **Pertanyaan / Perintah (*Prompt*):** Bagaimana cara membuat input agar bisa menyimpan seluruh karakter yang dimasukkan hingga menekan tombol Enter dan menyimpannya ke dalam suatu variabel?
- **Ringkasan Keluaran:** AI menyarankan dua cara, yaitu menggunakan fungsi `fgets()` dengan menambahkan pustaka `<string.h>`, atau mengubah format specifier pada `scanf()` agar dapat membaca karakter selain baris baru (`\n`).
- **Bagian yang Diterima / Diubah / Ditolak:** Saran penggunaan `fgets()` dengan penambahan pustaka `<string.h>` **ditolak** karena saya belum mendalami dan belum menguasai fungsi-fungsi pada pustaka tersebut. Saya **menerima** dan memilih menggunakan `scanf()` dengan penyesuaian format specifier (`" %19[^\n]"` yang kemudian ditingkatkan menjadi `" %49[^\n]"`).
- **Cara Memeriksa Hasilnya:** Mengujinya secara manual setelah dikompilasi dengan GCC dengan cara memasukkan nama pakaian yang terdiri dari huruf, angka, dan spasi (misalnya `Kemeja Putih`), lalu memastikan seluruh kata tersimpan dan tampil utuh.

### Interaksi 2 — Penggunaan Fungsi `sprintf()` untuk Mengubah Status Pakaian
- **Pertanyaan / Perintah (*Prompt*):** Bagaimana cara mengubah status pakaian berupa string (`"Bersih"`, `"Kotor"`, `"Dicuci"`) ketika suatu kondisi terpenuhi, misalnya ketika jumlah pemakaian sudah mencapai atau melebihi batas sehingga status pakaian berubah menjadi `"Kotor"`?
- **Ringkasan Keluaran:** AI menjelaskan bahwa hal tersebut dapat dilakukan dengan menambahkan pustaka `<string.h>` dan memakai fungsi `strcpy()`, atau tetap menggunakan fungsi `sprintf()` yang sudah tersedia di pustaka `<stdio.h>`.
- **Bagian yang Diterima / Diubah / Ditolak:** Saran penggunaan `strcpy()` **ditolak** meskipun performanya lebih cepat, karena saya belum menguasai pustaka `<string.h>` dan khawatir penggunaan fungsi dari pustaka lain yang belum dikuasai justru memicu kesalahan pada pengembangan berikutnya. Saya **menerima** penggunaan `sprintf()` dari `<stdio.h>`.
- **Cara Memeriksa Hasilnya:** Menguji langsung pada program dengan memasukkan atau menambah jumlah pemakaian pakaian hingga melewati batas kategori (baju ≥ 2, celana ≥ 3), lalu memeriksa di dashboard dan daftar pakaian bahwa statusnya telah berubah menjadi `Kotor`.

### Interaksi 3 — Mengatasi Celah Input untuk Mencegah *Infinite Loop*
- **Pertanyaan / Perintah (*Prompt*):** Bagaimana cara mengatasi *looping forever* ketika pengguna memasukkan input yang tipe datanya berbeda dengan yang seharusnya diinput, misalnya memasukkan huruf atau karakter lain pada bagian yang seharusnya menerima angka?
- **Ringkasan Keluaran:** AI menyarankan penambahan validasi pada setiap input angka untuk memeriksa nilai balik pembacaan tipe data (`scanf`), sehingga ketika input bukan angka, buffer dibersihkan dan pengguna diminta memasukkan ulang.
- **Bagian yang Diterima / Diubah / Ditolak:** Saran penambahan validasi pada setiap input angka **diterima**, namun penerapannya **diubah/disesuaikan** kembali agar tetap ringkas tanpa membuat fungsi baru maupun menggunakan `getchar()`, yakni memakai `if(scanf("%9d", ...) != 1){ ... }` yang diikuti `scanf("%*[^\n]");` di luar blok if sesuai kebutuhan masing-masing bagian input.
- **Cara Memeriksa Hasilnya:** Menguji secara langsung pada bagian input yang telah diperbaiki, misalnya memasukkan huruf pada input jumlah baju, pilihan hari, dan pilihan menu, lalu memastikan program tidak mengalami *infinite loop* dan kembali meminta input angka yang valid.

---

## Sumber Kode, Pustaka, dan Referensi Belajar Lain

- **Sumber Kode / Pustaka:** Pustaka standar bahasa C `<stdio.h>` (digunakan untuk operasi input-output terminal dan `sprintf`). Tidak ada kode siap pakai atau pustaka eksternal lain yang disalin ke dalam program.
- **Referensi Belajar:**
  - Materi perkuliahan Algoritma dan Pemrograman C.
  - Bantuan pembelajaran konsep melalui AI.
  - Video tutorial YouTube:
    - https://youtube.com/shorts/WoWf1pdnWfk?si=acrohdu9J1mXH9bP
    - https://youtu.be/nY0QK3CTRzI?si=rurBFDG8vj7aJdPV
    - https://youtu.be/uJBeoznqvzY?si=Rohy0VF6AHyowDVZ
    - https://youtu.be/qLVrwCvVPGo?si=FSeVfZRub7oVHOos
    - https://youtu.be/aWbTu_liS5A?si=EbgdJlqFVZMTp0Fr
