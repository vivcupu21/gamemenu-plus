GameMenu+ v13 - frame cache benar-benar dipakai (bukti log v12)
==============================================================

BUKTI (log v12 PC-01, 13 Des 2026 19:45 WIB):
PAINT rect=0,0,1087,641 durasi=63-578ms cache=0 berulang tiap
jendela aktif lagi. Frame cache TIDAK PERNAH dipakai.
Sebabnya ketemu di kode: tiap minimize/restore, program menandai
gambarnya "kotor" tanpa syarat (walau ukuran jendela sama persis),
jadi paint berikutnya selalu gambar ulang penuh 100-500ms.
Gerakan mouse lewat tile juga menandai kotor. Log lama yang
menulis frameDirty=0 itu dicetak sesudah tandanya dibersihkan,
jadi kelihatan bersih padahal pas paint mulai tandanya kotor.

YANG DIPERBAIKI DI v13:
- Minimize/restore dengan ukuran jendela SAMA tidak lagi
  menandai gambar kotor. Paint pas dibuka lagi cukup
  menampilkan frame cache (target di bawah 30ms, cache=1).
  Ukuran benar-benar berubah tetap gambar ulang penuh.
- Mouse lewat tile (hover) cuma menggambar ulang tile itu,
  tidak mengotori seluruh frame.
- Log PAINT sekarang jujur: frameDirty dicatat dari awal paint
  dan ada alasan cache tidak dipakai (miss=dirty/buf/ukuran).
- Isi berubah (kategori, cari, skin, daftar game, panel)
  tetap gambar ulang seperti biasa, tidak ada isi basi.
- Manifest DPI v11 tetap, perintah /utang hapus nama v10
  tetap. Tampilan, topologi, perilaku lain sama persis.

GANTI DUA EXE SAJA:
1. Server: matikan server lama, copy GameMenuPlusServer.exe
   ke C:\GameMenuPlus menimpa yang lama, jalanin lagi.
   Data/telegram.txt/config jangan dihapus. Tes /utang.
2. Client: jalanin Matikan-GameMenuPlus.bat, copy
   GameMenuPlusClient.exe menimpa yang lama di folder client,
   jalanin sekali. Folder Data jangan dihapus.

TES KEDIP + CEK LOG:
Klik bolak-balik taskbar GameMenu dan folder lain beberapa
kali, minimize lalu buka lagi beberapa kali. Strip atas dan
bawah harus langsung tampil utuh tanpa kedip. Sesudahnya
buka Data\GameMenu.log, lihat baris PAINT paling bawah:
tidak ada baris PAINT durasi ratusan ms lagi pas aktivasi
(baris PAINT hanya dicatat kalau di atas 50ms; kalau muncul
cache=1 durasi kecil itu bukti cache kepakai). Kalau masih
ada cache=0, kirim baris itu - ada miss= yang menunjukkan
alasannya. Cek juga gambar game tampil, tombol chat ada,
chat + Panggil Operator jalan.

Belum dites live di warnet - tes server + 1 PC client dulu,
folder lama jangan dihapus sebelum v13 terbukti jalan.

--------------------------------------------------------------------
Catatan versi sebelumnya di bawah ini tetap berlaku, kecuali
soal kedip: penyebab terbukti dari log v12 adalah frame cache
tidak pernah dipakai seperti di atas.
--------------------------------------------------------------------
GameMenu+ v12 - perbaikan kedip dari BUKTI LOG (paint 437ms)
==============================================================

BUKTI (log DIAG PC-01, 13 Des 2026 19:31 WIB):
PAINT rect=0,0,1087,641 durasi=437ms frameDirty=0.
Gambar ulang jendela hampir penuh makan 437 milidetik; selama
itu strip atas/bawah kosong berkedip. Paint lain 0ms (cache).
Sebabnya: paint restore tidak menutup 100% client, jadi jalur
frame-cache lama lolos, lalu semua cover game di-scale ulang
dari gambar aslinya tiap jendela dibuka lagi.

YANG DIPERBAIKI DI v12:
- Cover tiap game di-cache sebagai gambar hasil scale persis
  ukuran tile (sekali scale, sesudahnya tinggal tempel 1:1).
  QRIS dan gambar background juga di-cache hasil scale-nya.
  Cache dibuat ulang hanya kalau daftar game / zoom / lebar /
  tinggi / gambar sumber berubah.
- Paint besar (restore / klik taskbar) tanpa perubahan isi
  sekarang menampilkan frame cache saja, tidak gambar ulang
  cover dari file. Target di bawah 30ms.
- Penghapusan background jendela utama tetap ditahan, jadi
  tidak ada kedip kosong sebelum gambar tampil.
- Bukti permanen: paint yang lebih dari 50ms dicatat ke
  Data\GameMenu.log (baris PAINT ... durasi=...ms). Sesudah
  v12 jalan, baris PAINT 437ms itu harusnya tidak muncul lagi
  pas klik bolak-balik taskbar / minimize-buka lagi.
- Manifest DPI v11 tetap, perintah /utang hapus nama v10
  tetap. Tampilan, topologi, perilaku lain sama persis.

GANTI DUA EXE SAJA:
1. Server: matikan server lama, copy GameMenuPlusServer.exe
   ke C:\GameMenuPlus menimpa yang lama, jalanin lagi.
   Data/telegram.txt/config jangan dihapus. Tes /utang.
2. Client: jalanin Matikan-GameMenuPlus.bat, copy
   GameMenuPlusClient.exe menimpa yang lama di folder client,
   jalanin sekali. Folder Data jangan dihapus.

TES KEDIP + CEK LOG:
Klik bolak-balik taskbar GameMenu dan folder lain beberapa
kali, minimize lalu buka lagi beberapa kali. Strip atas dan
bawah harus langsung tampil utuh tanpa kedip. Sesudahnya
buka Data\GameMenu.log, lihat baris PAINT paling bawah:
kalau tidak ada baris PAINT baru (atau durasinya kecil),
berarti gambar ulangnya sudah cepat. Cek juga gambar game
tampil, tombol chat ada, chat + Panggil Operator jalan.

Belum dites live di warnet - tes server + 1 PC client dulu,
folder lama jangan dihapus sebelum v12 terbukti jalan.

--------------------------------------------------------------------
Catatan versi sebelumnya di bawah ini tetap berlaku, kecuali
soal kedip: penyebab terbukti dari log adalah paint 437ms
seperti di atas.
--------------------------------------------------------------------
GameMenu+ v11 - perbaikan kedip strip atas/bawah (scaling 125%)
==============================================================

PENYEBAB KETEMU DENGAN BUKTI (13 Des 2026 19:22 WIB):
PC client scaling Windows-nya 125% (custom), resolusi 1366x768.
Program lama dan gabungan sama-sama tidak punya keterangan DPI,
jadi Windows men-scale gambar jendelanya seperti memperbesar foto,
dan strip atas/bawah berkedip tiap jendela aktif lagi / dibuka
lagi. Itu sebabnya program lama ikut kedip, chat dimatikan tetap
kedip, dan pengaturan tampilan bersih semua.

YANG DIPERBAIKI DI v11:
- Kedua exe sekarang membawa manifest DPI awareness
  (PerMonitorV2, cadangan System buat Windows lama). Windows
  tidak lagi men-scale gambar jendela; program menggambar
  langsung 1:1 piksel layar, jadi kedip strip harus hilang.
- Kode program TIDAK berubah sama sekali dari v10 (perintah
  /utang hapus nama tetap ada). Tampilan, topologi, perilaku
  sama persis.
- Catatan jujur: karena tidak di-scale lagi, jendela tampil
  sedikit lebih kecil dari sebelumnya di layar 125% (ukuran
  aslinya 1120x680, tetap muat di 1366x768) dan teks tombol
  bisa terlihat sedikit lebih besar relatif jendelanya. Kalau
  ada teks yang kepotong, foto dan kabari.

GANTI DUA EXE SAJA:
1. Server: matikan server lama, copy GameMenuPlusServer.exe
   ke C:\GameMenuPlus menimpa yang lama, jalanin lagi.
   Data/telegram.txt/config jangan dihapus. Tes /utang.
2. Client: jalanin Matikan-GameMenuPlus.bat, copy
   GameMenuPlusClient.exe menimpa yang lama di folder client,
   jalanin sekali. Folder Data jangan dihapus.

TES KEDIP (scaling biarkan 125%, jangan diubah):
Klik bolak-balik taskbar GameMenu dan folder lain beberapa
kali, minimize lalu buka lagi beberapa kali. Strip atas
(Kategori/Cari Game/Skin/Lock Screen/Muat Ulang) dan strip
bawah (Buku Utang/Antrean PC/Statistik/Pengaturan) harus
langsung tampil utuh, tidak kedip putih/gelap. Cek juga
gambar game tampil, tombol chat ada, chat kirim-balas dan
Panggil Operator jalan, teks tidak ada yang kepotong.

Belum dites live di warnet - tes server + 1 PC client dulu,
folder lama jangan dihapus sebelum v11 terbukti jalan.

--------------------------------------------------------------------
Catatan versi sebelumnya (v10 dan di bawahnya) di bawah ini tetap
berlaku, kecuali soal kedip: penyebabnya scaling 125% seperti di
atas, bukan gabungan/chat/pengaturan.
--------------------------------------------------------------------
GameMenu+ v10 - hapus semua utang satu nama dari Telegram
==============================================================

PERINTAH BARU (di bot Telegram):
  /utang hapus nama <nama>
  contoh: /utang hapus nama Budi Santoso

- Menghapus SEMUA entri utang nama itu sekaligus (termasuk yang
  sudah lunas). Nama cocok persis, huruf besar/kecil tidak masalah,
  nama pakai spasi boleh.
- Bot membalas nama, berapa entri terhapus, dan total rupiahnya
  (kalau sisa belum lunasnya beda dari total, sisa itu disebut juga).
- Kalau nama tidak ketemu, bot membalas tidak ada utang atas nama
  itu dan TIDAK menghapus apa pun.
- Sebelum menghapus, file utang dibackup dulu jadi
  utang.txt.bak-hapus-nama (di folder yang sama dengan utang.txt,
  biasanya Data\utang.txt.bak-hapus-nama). Kalau backup gagal,
  penghapusan dibatalkan. Backup ini backup hapus-nama TERAKHIR,
  tertimpa tiap kali perintah ini berhasil menghapus.
  Buat membalikkan: matikan server, copy utang.txt.bak-hapus-nama
  menimpa utang.txt, jalanin server lagi.
- Perintah lama tetap jalan persis, termasuk /utang hapus <id>
  buat hapus satu entri. Daftar lengkap: /utang bantuan.

Zip ini berisi server + client TERBARU dua-duanya. Client-nya
sudah termasuk perbaikan terakhir (v9: kedip strip atas/bawah,
jendela tidak hang Not Responding). GANTI DUA-DUANYA SEKALIAN:

CARA GANTI SERVER (di C:\GameMenuPlus):
1. Matikan server lama (jalanin Matikan-GameMenuPlus.bat di folder
   server, atau tutup programnya).
2. Copy GameMenuPlusServer.exe dari zip ini ke C:\GameMenuPlus
   menimpa yang lama. File lain jangan dihapus: Data, telegram.txt,
   nama-pc.txt, nama-operator.txt, server.txt, utang-path.txt
   tetap seperti sekarang.
3. Jalanin GameMenuPlusServer.exe lagi.
4. Tes dari Telegram: /utang bantuan (harus ada baris
   /utang hapus nama), lalu /utang buat lihat daftar.

CARA GANTI CLIENT (di folder client):
1. Di PC client: jalanin Matikan-GameMenuPlus.bat. Kalau program
   lama lagi Not Responding, tutup paksa dari dialog Windows-nya.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama di
   folder client. Folder Data dan file pengaturan jangan dihapus.
3. Jalanin sekali. Cek gambar game tampil, tombol chat ada, chat
   kirim-balas jalan, Panggil Operator jalan, klik bolak-balik
   taskbar + minimize/buka lagi tidak hang.

TES PERINTAH BARU DENGAN AMAN:
1. /utang hapus nama NamaNgawur123
   Harus dibalas tidak ada utang atas nama itu, tidak ada yang
   terhapus.
2. Cek /utang dulu, catat nama persisnya, baru
   /utang hapus nama <nama itu>
   Bot membalas berapa entri + totalnya. Cek /utang lagi, nama
   itu harus sudah hilang semua. Nomor id sesudahnya bergeser.

Perilaku, tampilan, topologi lain sama persis. Belum dites live
di warnet - tes server + 1 PC client dulu, folder lama jangan
dihapus sebelum v10 terbukti jalan.

--------------------------------------------------------------------
Catatan versi sebelumnya (v9 dan di bawahnya) di bawah ini tetap
berlaku, kecuali bagian "server tidak perlu diganti / ganti client
saja" - di v10 ganti server + client dua-duanya seperti di atas.
--------------------------------------------------------------------
GameMenu+ v9 - v7 JANGAN DIPAKAI, ganti v9 ini
==============================================================

v7 bikin jendela Not Responding di PC client (terkonfirmasi
13 Des 2026 18:32 WIB, pas buka PrimeVideo). Penyebabnya
WS_EX_COMPOSITED di v7. Di v9 itu DICABUT, balik ke basis v6.

Sekalian akar jendela lambat/Not Responding diperbaiki:
- Refresh berkala ke server (antrean, pengumuman, panel QRIS)
  dulu jalan di jalur tampilan: server lambat = jendela beku
  belasan detik. Sekarang jalan di belakang layar, tampilan
  tetap responsif, hasil masuk begitu selesai.
- Laporan statistik pas buka game (termasuk PrimeVideo) juga
  pindah ke belakang layar, klik game langsung jalan.
- Penjaga 1-game dan proteksi browser diringankan.

Perilaku, tampilan, topologi sama persis. Perbaikan v3-v6 +
frame cache tetap. v9: kedip strip atas/bawah diperbaiki - tombol strip sekarang
digambar sinkron bareng jendela utama pas dibuka lagi, tidak
antre belakangan. Jendela tidak hang.

CARA GANTI CLIENT SAJA (server TIDAK perlu diganti):
1. Di PC client: jalanin Matikan-GameMenuPlus.bat. Kalau v7
   lagi Not Responding, tutup paksa dari dialog Windows-nya.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama.
3. Jalanin sekali. Tes: buka PrimeVideo dan game lain, klik
   bolak-balik taskbar, minimize lalu buka lagi. Jendela harus
   tetap responsif, tidak Not Responding. Cek gambar tampil,
   tombol chat ada, chat + Panggil Operator jalan.
4. Kalau masih hang: kabari pas lagi ngapain persisnya.

--------------------------------------------------------------------
Catatan versi sebelumnya di bawah ini tetap berlaku, KECUALI
catatan v7 di paling bawah (WS_EX_COMPOSITED) sudah dicabut di v9.
--------------------------------------------------------------------
GameMenu+ v7 - perbaikan kedip putih strip atas + bawah
==============================================================

Terkonfirmasi Ade 13 Des 2026 18:23 WIB langsung di monitor:
tiap jendela GameMenu aktif lagi/restore, strip ATAS (Kategori,
Cari Game, Skin, Lock Screen, Muat Ulang) dan strip BAWAH
(tombol Buku Utang, Antrean PC, Statistik, Pengaturan + slider)
tampil PUTIH kosong dulu baru teksnya keluar.

Penyebabnya: kontrol anak itu tetap menghapus latarnya jadi
putih sebelum menggambar ulang gelap, dan gambar ulang jendela
utama antre duluan, jadi putihnya sempat kelihatan.

Yang diperbaiki di v7 (perilaku, tampilan, topologi sama persis
v5, perbaikan v3/v4/v5 tetap):
- Semua kontrol strip atas + bawah tidak lagi menghapus latar
  jadi putih. Gambar lama kontrol tetap tampil sampai gambar
  barunya selesai, tanpa kedip putih di antaranya.

CARA GANTI CLIENT SAJA (server TIDAK perlu diganti):
1. Di PC client: jalanin Matikan-GameMenuPlus.bat.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama.
3. Jalanin sekali. Tes: klik bolak-balik taskbar GameMenu dan
   folder lain, minimize lalu buka lagi beberapa kali - strip
   atas dan bawah harus langsung tampil utuh, tidak putih dulu.
   Cek juga gambar tampil, tombol chat ada, chat + Panggil
   Operator jalan.
4. Kalau masih putih: kabari di bagian mana persisnya.

--------------------------------------------------------------------
Catatan versi sebelumnya (v5) di bawah ini tetap berlaku.
--------------------------------------------------------------------
GameMenu+ v5 - perbaikan layar putih pas jendela dibuka lagi
==============================================================

Terkonfirmasi Ade 13 Des 2026: pas jendela di-minimize lalu dibuka
lagi, tidak langsung keluar - layar PUTIH dulu baru gambar tampil.
Log membuktikan minimize/restore dari klik sendiri, jadi masalahnya
gambar ulang saat restore yang lambat, bukan program lain.

Yang diperbaiki di v5 (perilaku, tampilan, topologi sama persis v4,
anti-kedip + log pemicu v4 tetap):
- Frame lengkap terakhir disimpan. Pas restore, frame itu langsung
  ditampilkan seketika, baru detail digambar ulang di belakangnya.
  Jendela langsung utuh, tidak ada putih di antaranya.
- Warna dasar jendela digelapkan sama latar menu (dulu terang,
  itu yang kelihatan putih sebelum gambar keluar).
- Penyalinan gambar ke layar dipercepat (salin mentah 1:1).

CARA GANTI CLIENT SAJA (server TIDAK perlu diganti):
1. Di PC client: jalanin Matikan-GameMenuPlus.bat.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama.
3. Jalanin sekali. Tes: minimize jendelanya, buka lagi dari
   taskbar - harus LANGSUNG tampil utuh tanpa layar putih dulu.
   Ulangi beberapa kali. Cek juga gambar tampil, tombol chat ada,
   chat + Panggil Operator jalan.
4. Kalau masih putih: kabari berapa lama putihnya + kirim baris
   JENDELA terakhir dari Data\GameMenu.log.

--------------------------------------------------------------------
Catatan versi sebelumnya (v4) di bawah ini tetap berlaku.
--------------------------------------------------------------------
GameMenu+ v4 - perbaikan jendela minimize/restore berulang (kedip)
====================================================================

Bukti log v3 di PC-01: jendela benar-benar minimize lalu restore
bergantian tiap 1-3 detik. Di seluruh program hanya ada SATU perintah
minimize: sesudah game berhasil dibuka. Tidak ada timer yang
minimize. Jadi minimize berulang itu datang dari luar program ini
(billing CyberIndo / program lain) atau klik berulang.

Yang diperbaiki di v4 (perilaku, tampilan, topologi sama persis v3):
- Minimize dari luar yang berulang (2x atau lebih dalam 10 detik,
  bukan klik tombol minimize, bukan sesudah buka game) langsung
  ditampilkan lagi sendiri, jadi menu tidak kedip hilang-muncul.
  Minimize yang disengaja (tombol minimize / sesudah buka game)
  tetap bekerja seperti biasa.
- Tombol chat bulat dan pop-up pemberitahuan tidak lagi merebut
  fokus dari GameMenu.
- Tiap minimize/restore dicatat pemicunya di Data\GameMenu.log
  (baris JENDELA, ada pemicu=... dan jendela yang sedang aktif),
  jadi kalau masih kejadian ketahuan siapa pelakunya.

CARA GANTI CLIENT SAJA (server TIDAK perlu diganti):
1. Di PC client yang kedip: jalanin Matikan-GameMenuPlus.bat.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama.
3. Jalanin sekali. Cek jendela diam tidak kedip 1 menit, gambar
   tampil, tombol chat ada, chat + Panggil Operator jalan.
4. Kalau masih kedip: kirim baris JENDELA terakhir dari
   Data\GameMenu.log (sekarang ada pemicu= dan fg=...).

--------------------------------------------------------------------
Catatan versi sebelumnya (v3) di bawah ini tetap berlaku.
--------------------------------------------------------------------

GameMenu+ v3 - perbaikan layar kedip putih / jendela hilang-muncul
====================================================================

Yang diperbaiki di v3 (perilaku, tampilan, topologi sama persis v2):
- Gambar ulang jendela jauh lebih ringan. Dulu tiap kedip teks berjalan
  (10x per detik) program mengalokasi gambar sebesar seluruh jendela
  dan mengisi ulang semuanya, PC client lemah tidak mengejar dan
  jendela kelihatan putih / berbayang / hilang-muncul. Sekarang gambar
  penyangga dipakai ulang dan yang digambar hanya bagian yang berubah.
- Refresh panel kiri tiap 30 detik tidak lagi menggambar ulang seluruh
  jendela kalau gambar QRIS-nya sama.
- Teks berjalan kosong tidak lagi memicu gambar ulang terus-menerus.
- Penjaga 1-game tidak boleh mematikan program GameMenu+ / chat
  sendiri (dulu bisa kalau ada tile yang targetnya nama program ini).
- Klik program dua kali tidak membuka jendela kedua, termasuk dari
  sesi Windows lain. Klik kedua cuma membawa jendela yang sudah jalan
  ke depan.
- Kejadian minimize / restore / maximize dicatat di Data\GameMenu.log
  (baris JENDELA) buat diagnosis kalau kedipnya masih ada.

CARA GANTI CLIENT SAJA (server TIDAK perlu diganti):
1. Di PC client yang kedip: jalanin Matikan-GameMenuPlus.bat.
2. Copy GameMenuPlusClient.exe dari zip ini menimpa yang lama di
   folder GameMenu+ client. File lain tidak perlu diganti.
   (PasangDanBuka-Client.exe di zip ini logonya sama GameMenu+,
   jalanin bat pasang tersembunyi tanpa CMD nongol lalu buka client.)
3. Jalanin GameMenuPlusClient.exe sekali saja. Cek: jendela diam
   tidak kedip, gambar game tampil, tombol chat bulat ada, chat
   kirim-balas jalan, Panggil Operator bunyi.
4. Kalau masih kedip: kirim isi Data\GameMenu.log baris JENDELA
   terakhir + foto Task Manager daftar program yang jalan.

Server: exe server di zip ini isinya perbaikan yang sama, tapi server
yang sekarang sudah jalan normal TIDAK wajib diganti. Ganti hanya
kalau mau sekalian: matikan server lama, copy GameMenuPlusServer.exe
ke C:\GameMenuPlus menimpa yang lama, jalanin lagi, tes /utang.

Pengaturan, data, token, nama PC: tidak berubah, tidak perlu setting
ulang. Folder lama jangan dihapus sebelum v3 terbukti jalan.
Belum dites live di warnet - tes di 1 PC client dulu.

Catatan v7 (anti-kedip aktivasi/restore):
- Jendela utama WS_EX_COMPOSITED: seluruh jendela + tombol strip
  atas/bawah digambar ke buffer dulu, ditampilkan utuh sekali.
- Paint penuh saat restore/klik taskbar tanpa perubahan isi cukup
  menampilkan frame cache, tanpa redraw ulang. Kedip putih/gelap
  strip atas+bawah harus hilang sama sekali.
- Tes client saja: copy GameMenuPlusClient.exe v7 menimpa lama,
  klik bolak-balik taskbar + minimize/restore beberapa kali.
