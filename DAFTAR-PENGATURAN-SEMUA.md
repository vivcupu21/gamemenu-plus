# Daftar Semua Pengaturan GameMenu+ → Dialog Pengaturan
Audit kode src/GameMenuChat.cpp + src/ChatGabung.c, 13 Des 2026. Perintah Ade: semua tanpa terkecuali di dialog, tidak buka file folder.

## Tab Tampilan (sudah ada, dilengkapi)
- zoom= Perbesaran poster % (slider) — sudah ada
- lebar= / tinggi= ukuran poster — sudah ada
- skin.txt Gelap/Terang — sudah ada
- latar= warna background, latar_gambar= gambar, latar_lebar/latar_tinggi/latar_zoom — sudah ada
- judul= judul jendela — BARU masuk dialog
- maksimal= buka maximize — sudah ada (pindah dari Panel Kiri)
- tampil_ticker= teks berjalan — sudah ada (pindah dari Umum)

## Tab Panel Kiri (sudah ada, dilengkapi)
- panel_lebar, panel_qr, panel_qris, panel_harga, panel_pengumuman, panel_buka — sudah ada
- harga.txt isi tabel HARGA — BARU edit teks di dialog
- pengumuman.txt isi PENGUMUMAN — BARU edit teks
- qris.png/qris.jpg gambar QRIS — BARU pilih file

## Tab Umum (sudah ada, dilengkapi)
- tutup= bisa ditutup X, tutup_sesudah_main/closeafter, minimize_sesudah_main — sudah ada
- onegame= cuma 1 game — sudah ada
- daftar-game.txt daftar exe 1-game — BARU edit daftar
- kecuali-1game.txt pengecualian — BARU edit daftar
- drivelock= kunci drive + huruf — sudah ada

## Tab Proteksi (sudah ada)
- proteksi.txt aktif=, kata-blokir.txt daftar kata (v30: utama+tambahan digabung satu), redirect=, kill= tutup tab/matikan browser — dialog proteksi sudah ada, gabung jadi tab
- password.txt password pengaturan — sudah ada

## Tab Database (sudah ada, dilengkapi)
- db_path= folder database — sudah ada
- games.txt/daftar game + Edit Game — BARU ringkasan + tombol kelola
- barang.txt daftar barang utang — v26 kotak tab Database dihapus, cukup daftar lambang tab Tagihan (nama baru digabung ke barang.txt pas Simpan)
- akun.txt akun login — v29 form tab Database dihapus (dobel), cukup dialog Kelola Akun di jendela Tagihan

## Tab Jaringan (BARU)
- mode.txt server/client
- server.txt + tampilan server= IP server
- port= port TCP 18899
- nama-pc.txt nama PC ini
- pc-nama.txt mapping IP=nama PC

## Tab Chat (BARU, saklar pindah dari Umum)
- chat-onoff.txt chat aktif ON/OFF
- telegram.txt token bot (tampil tersamar)
- nama-operator.txt nama operator
- call-interval.txt interval panggilan operator 3-30 dtk

## Tab Tagihan (BARU)
- format daftar Ringkas/Detail
- lambang barang/tanggal kalender/PC komputer on/off
- daftar lambang barang (Billing/Jajanan/Es + tambah)
- utang-path.txt path file utang

## Bukan pengaturan (data, tidak masuk dialog)
utang.txt, antrian.txt, last-*.txt, cache, log, inbox, statistik plays.

## Tambahan audit ulang 13 Des 2026 20:26 WIB (cek kelewat)
- Tab Chat: chat_id Telegram (baris kedua telegram.txt, g_wChatId ChatGabung.c:688) — KELEWAT, masuk dialog tersamar seperti token.
- Tab Jaringan: port inbox chat HTTP 18900 (HTTP_INBOX_PORT ChatGabung.c:526, masih hardcoded) — KELEWAT, jadikan pengaturan.
- Tab Database: akun_pending.txt persetujuan akun baru — v29 dihapus dari Pengaturan, setuju/tolak cukup di dialog Kelola Akun.
- Tab Database: folder covers poster game (ikut db_path) — KELEWAT, tampilkan path + tombol buka.
- Tab Database: kategori game (tambah/ubah nama kategori, GameMenuChat.cpp:9611) — KELEWAT, kelola di dialog.
- Catatan global server: tutup_sesudah_main + minimize_sesudah_main + onegame + daftar/kecuali 1-game adalah pengaturan GLOBAL server yang dikirim ke semua client via HELLO — di dialog server diberi label "berlaku semua client", di client tampil terkunci.
- Bukan pengaturan tambahan (data/cache, terbukti dari kode): games_cache.txt, server-cache.txt, covers_cache, utang_antre.txt, utang_login_cache.txt, last-pc.txt, inbox/SEMUA.txt, ChatClient.log, GameMenu.log.
- Registry hanya NoViewOnDrive untuk drivelock (sudah di tab Umum), tidak ada pengaturan registry lain.
