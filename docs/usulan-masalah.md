# Usulan Masalah: Sistem Manajemen Pakaian

## 1. Konteks Masalah dan Pengguna
  Masalah ini umumnya dirasakan di kehidupan sehari-hari khususnya di lingkungan mahasiswa yang ketersediaan pakaian untuk kuliahnya minim, sehingga untuk bisa kuliah dengan pakaian yang tepat dan layak diperlukan pengelolaan pakaian yang baik. 

## 2. Permasalahan dan Penanganan Saat Ini
  Mengelola pakaian bisa menjadi masalah ketika memiliki terlalu banyak kesibukan, akibatnya pakaian tidak dikelola dengan baik. Sehingga terkadang sulit menemukan pakaian yang bersih, atau pakaian yang ingin atau harus digunakan ternyata kotor atau sedang dicuci.

  Karena tidak ada pencatatan, biasanya pengelolaan pakaian dilakukan secara manual menggunakan penglihatan dan penciuman untuk mengkategorikan sebuah pakaian sebagai pakaian yang sudah kotor. Namun cara tersebut kurang efektif, karena harus dilakukan satu persatu sehingga lebih memakan waktu.

## 3. Bukti Tahap Empathize
  Masalah ini dirasakan oleh saya sendiri, dan pengamatan terhadap rekan-rekan di sekitar saya. Menghasilkan beberapa ringkasan permasalahan sebagai barikut:
  - Ketika kegiatan terlalu padat, pakaian seringkali diletakkan secara sembarang, baik pakaian bersih maupun kotor. Karena pakaian tercampur, mencari dan memilih baju yang masih bersih terkadang memakan waktu lebih lama serta jadi tidak mengetahui persediaan pakaian bersih.
  - Ketika pencatatan pakaian tidak dilakukan dengan baik, pakaian yang seharusnya digunakan untuk acara atau hari tertentu seringkali dalam kondisi tidak siap ketika sudah diharuskan dipakai. Misalnya pakaian sudah kotor, sedang dicuci, atau masih di laundry.
  - Ketika waktu pencucian pakaian tidak dikelola dengan baik, seringkali pakaian yang sudah diharuskan untuk dicuci jadi menumpuk. Sehingga ketika pakaian kotor dicuci secara sekaligus, ketersediaan pakaian yang siap digunakan menjadi sebuah masalah.

## 4. Solusi dan Manfaat
  Program ini membantu pengguna untuk dapat mencatat pakaian yang digunakan setiap harinya dan memberi informasi mengenai daftar status pakaian yang dimiliki, serta mengkategorikan pakaian menjadi kotor ketika pemakaiannya sudah melewati batas yang telah ditentukan pada program. Sehingga pengguna dapat mengetahui pakaian yang tersedia, dan pakaian yang sudah harus dicuci.

## 5. Batasan
  Program ini menentukan kebersihan suatu pakaian hanya dari jumlah pemakaiannya yang telah ditentukan dalam program, bukan dari kondisi sebenarnya dari pakaian tersebut. Dan sistem menggunakan siklus mingguan, tidak dengan tanggal yang sesuai kalender. Penyimpanan data juga bersifat sementara, yang akan hilang ketika keluar dari program.

## 6. Rencana Data
  Input data awal yang diperlukan untuk program supaya dapat berfungsi adalah sebagai berikut:
  - Jumlah baju yang dimiliki
  - Jumlah celana yang dimiliki
  - Nama/Tipe untuk tiap baju dan celana
  - Jumlah pemakaian tiap baju dan celana sejak terakhir dicuci
  - Hari awal program dijalankan
  
  dari input tersebut, data yang diperoleh diolah untuk menentukan status pakaian berdasarkan jumlah pemakaian. Dan terdapat opsi mencuci pakaian kotor setiap melanjutkan hari, yang dapat mengubah status pakaian menjadi dicuci dan menjadi bersih ketika ketika pencucian selesai.

## 7. Sorting dan Searching
  A. Linear Search
  Algoritma ini digunakan untuk mencari pakaian berdasarkan tipe pakaian, program mencocokkan satu persatu tipe pakaian yang ingin dicari dengan data yang telah tersimpan. Selain mudah diimplementasikan ke dalam program, algoritma ini bisa mencari suatu data tanpa harus mengurutkan data terlebih dahulu.

  B. Bubble Sort
  Algoritma ini digunakan untuk mengurutkan jumlah pemakaian pakaian dari yang terbesar atau terkecil, sehingga pengguna dapat mengetahui pakaian dengan jumlah pemakaian terbesar atau terkecil. Karena data yang dikelola maksimal hanya 100. Bubble sort masih sepadan untuk digunakan karena kemudahan implementasinya.
