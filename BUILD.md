# GameMenu + Chat Gabungan v1 — cara build ulang

Basis (salinan, original tidak diubah):
- src/GameMenuChat.cpp = salinan GameMenu-v33.57.cpp, edit 10 baris:
  deklarasi ChatGabungStart + panggilan di WinMain sesudah jendela tampil.
- src/ChatGabung.c = salinan ChatClient-v14.13.c, edit 60 baris:
  wWinMain -> ChatGabungMain(hInst, forceServer) di thread sendiri,
  peran dipaksa exe, folder config fallback C:\Chat-JinkNet,
  pintu masuk ChatGabungStart di akhir file.
- src/sqlite/sqlite3.h, build/sqlite3.o, build/gamemenu.res: salinan aset build GameMenu.

Build (MinGW di ~/workspace/mingw/usr/bin):
  x86_64-w64-mingw32-gcc -O2 -DUNICODE -D_UNICODE -Wall -c src/ChatGabung.c -o build/ChatGabung.o
  x86_64-w64-mingw32-g++ -O2 -mwindows -DGAMEMENU_SERVER -static-libgcc -static-libstdc++ -o build/GameMenuChatServer.exe src/GameMenuChat.cpp build/ChatGabung.o build/sqlite3.o build/gamemenu.res -lgdiplus -lshell32 -lversion -lcomctl32 -lole32 -lws2_32 -ldwmapi -luxtheme -lwinhttp -lgdi32
  (client sama, -DGAMEMENU_CLIENT, output GameMenuChatClient.exe)
  strip kedua exe.

Catatan: flag README GameMenu lama kurang -ldwmapi -luxtheme (link gagal
tanpa itu di v33.57). Chat butuh -lwinhttp -lgdi32 tambahan.

v2 MANDIRI + saklar ON/OFF chat (13 Des 2026):
- ChatGabung.c: fallback runtime C:\Chat-JinkNet dihapus, g_exeDir
  selalu folder exe gabungan; utang default Data\utang.txt sebelah exe,
  utang-path.txt relatif = relatif folder exe; saklar g_chatOn dari
  chat-onoff.txt (default ON), gate di PollThread/HttpInboxThread/UI,
  API ChatGabungGetOn/ChatGabungSetOn (tulis file + terapkan langsung).
- GameMenuChat.cpp: checkbox "Chat aktif (ON/OFF chat)" tab Umum
  Pengaturan (server+client), Terapkan/Simpan menerapkan langsung,
  Batal mengembalikan.
- Paket: paket-v2/ -> GameMenu-Chat-Gabung-v2.zip (bat pasang migrasi
  config lama sekali, hanya kalau tujuan belum ada).

GameMenu+ v1 (rename 13 Des 2026 05:21 WIB, pilihan Ade):
- Hanya nama: judul jendela utama default "GameMenu+ [v33.57]"
  (judul= di tampilan.txt tetap menang), log START v14.13 GameMenu+,
  exe GameMenuPlusServer.exe / GameMenuPlusClient.exe.
- Mutex Global\JinkNetChatClientMutex + lock/log ChatClient TIDAK
  diganti (tidak mengandung nama program; mutex lama mencegah poll
  Telegram dobel dengan chat lama).
- Source v2 sebelum rename tersimpan di src-v2/. Paket paket-plus/
  -> GameMenuPlus-v1.zip. Build sama, output nama exe baru.

GameMenu+ v2 lokasi F: (13 Des 2026 16:53 WIB, perintah Ade "gw maunya di F"):
- Pasang server target C:\GameMenuPlus (mkdir kalau belum ada), copy exe +
  Matikan bat, migrasi config chat dari C:\Chat-JinkNet dan folder Data
  dari D:\Game Menu Server\Data (robocopy /E /XC /XN /XO, hanya file yang
  belum ada di tujuan; D: tidak dihapus/dipindah). utang-path.txt salinan
  yang masih menunjuk D: ditulis ulang jadi Data\utang.txt.
- Exe: kandidat hardcoded D:\Game Menu Server\Data\utang.txt +
  D:\Game Menu Server\utang.txt di UtangResolvePath DIHAPUS (default sudah
  Data\utang.txt relatif folder exe), build ulang server+client bersih.
  Source sebelum edit: src-plus-v1/. Paket paket-plus-v2/
  -> GameMenuPlus-v2.zip.

GameMenu+ v3 anti-kedip (13 Des 2026 17:56 WIB, bug live PC-09):
- on_paint: buffer Bitmap dipakai ulang (recreate hanya saat ukuran
  berubah) + Graphics di-clip ke ps.rcPaint + fill bg hanya rect
  update. Dulu alokasi Bitmap sebesar jendela + fill penuh tiap
  WM_PAINT (ticker 100 ms).
- client_refresh_queue: QRIS hash (FNV) — panelChanged hanya kalau
  gambar berubah, bukan repaint penuh tiap 30 dtk.
- Ticker timer: teks kosong tidak invalidate strip.
- guard_one_game: skip PID sendiri + nama exe menu/chat
  (guard_is_self_exe) — tidak TerminateProcess program sendiri.
- Single-instance: mutex lokal lama + Global\ lintas sesi.
- WM_SIZE minimize/restore/maximize dicatat ke GameMenu.log (JENDELA).
- Source sebelum edit: src-plus-v2/. Paket paket-plus-v3/ (7 file,
  termasuk PasangDanBuka-Client.exe berlogo jn-logo.ico) ->
  GameMenuPlus-v3.zip. Server tidak wajib diganti.

GameMenu+ v4 minimize/restore berulang (13 Des 2026 18:06 WIB, bukti log PC-09):
- Log v3 membuktikan minimize/restore tiap 1-3 dtk. Audit source: satu-satunya
  SW_MINIMIZE = launch_game sesudah buka game (GameMenuChat.cpp); tidak ada
  timer/SC_MINIMIZE internal. Restore internal hanya instance kedua.
- v4: log JENDELA sertakan pemicu (buka-game/user-minimize/user-restore/
  instance-kedua/anti-kedip/eksternal) + foreground class:title saat kejadian.
- Anti-kedip: minimize eksternal >=2x/10dtk di-restore sendiri (timer 300ms);
  minimize sengaja (syscommand/buka-game) tidak diganggu.
- Chat FAB + pop-up WS_EX_NOACTIVATE + SW_SHOWNOACTIVATE, pop-up tanpa
  SetForegroundWindow: tidak merebut fokus GameMenu.
- Source sebelum edit: src-plus-v3/. Paket paket-plus-v4/ -> GameMenuPlus-v4.zip.
  Server tidak wajib diganti (exe ikut build ulang dari source sama).

GameMenu+ v5 anti-putih restore (13 Des 2026 18:15 WIB, konfirmasi Ade):
- Log v4: minimize/restore dari klik Ade sendiri; masalah = paint pertama
  sesudah restore menggambar ulang semua tile+cover GDI+ dari nol, blit
  hanya di akhir, brush class COLOR_BTNFACE terang -> layar putih dulu.
- on_paint: s_bufValid menandai frame lengkap terakhir; paint besar
  (>50% client, mis. restore) pre-blit frame cache seketika
  (SourceCopy+NearestNeighbor+PixelOffsetHalf, Flush sync) sebelum
  redraw detail; blit akhir juga mode cepat yang sama.
- Brush class jendela utama: CreateSolidBrush RGB(26,30,38) ganti
  COLOR_BTNFACE+1. WM_ERASEBKGND tetap return 1. WS_CLIPSIBLINGS
  ditambah di jendela utama (WS_CLIPCHILDREN sudah ada).
- Source sebelum edit: src-plus-v4/. Paket paket-plus-v5/ ->
  GameMenuPlus-v5.zip. Server tidak wajib diganti.

GameMenu+ v6 kedip putih strip atas+bawah (13 Des 2026 18:23 WIB):
- Bukti video monitor langsung Ade: tiap GameMenu aktif lagi/restore,
  tombol bawah (Buku Utang/Antrean/Statistik/Pengaturan) + strip atas
  (Kategori/Cari Game/Skin/Lock Screen/Muat Ulang) putih kosong dulu
  baru teks keluar. Tombol sudah BS_OWNERDRAW gelap (draw_dark_button),
  tapi class BUTTON/COMBOBOX/RichEdit/STATIC/trackbar tetap kena
  WM_ERASEBKGND brush terang sebelum WM_DRAWITEM/paint gelap, dan
  parent paint GDI+ antre duluan di UI thread -> putih kelihatan.
- Perbaikan: noerase_subclass (GameMenuChat.cpp ~697) menahan
  WM_ERASEBKGND (return 1) di semua child strip atas (label Kategori/
  Cari Game/Skin, hCat, hSearch, hSkin, hLock, hReload) + strip
  bawah (hZoom slider, hSet, hStat, hQueue, hUtang). Gambar lama
  kontrol tetap tampil sampai paint gelap selesai.
- Source sebelum edit: src-plus-v5/. Paket paket-plus-v6/ ->
  GameMenuPlus-v6.zip. Server tidak wajib diganti.

GameMenu+ v7 kedip aktivasi tersisa (13 Des 2026 18:28 WIB):
- Ade: v6 kedip tetap ada, cuma putih jadi gelap. Audit: tidak ada
  handler WM_ACTIVATE; Windows menginvalidate seluruh jendela+child
  saat restore/aktivasi, parent on_paint redraw semua tile+cover
  GDI+ antre di UI thread, child strip redraw sesudahnya terlihat.
- Perbaikan: jendela utama WS_EX_COMPOSITED (descendant double-buffer
  bottom-to-top, tampil utuh sekali) + g_frameDirty/invalidate_full:
  paint penuh tanpa perubahan isi = blit frame cache saja, tanpa
  redraw tile/child. Semua InvalidateRect penuh jendela utama
  diganti invalidate_full (termasuk apply_skin_to_window).
- Source sebelum edit: src-plus-v6/. Paket paket-plus-v7/ ->
  GameMenuPlus-v7.zip. Server tidak wajib diganti.

GameMenu+ v8 v7 hang Not Responding (13 Des 2026 18:32 WIB):
- Screenshot Ade: jendela Not Responding pas "Menjalankan PrimeVideo".
  WS_EX_COMPOSITED v7 DICABUT, balik basis v6 jalur itu. Frame cache
  v5 + g_frameDirty v7 dipertahankan (paint penuh tanpa perubahan =
  blit cache).
- Blocking UI thread terbukti dari kode: client_refresh_queue sinkron
  dari WM_TIMER (connect 3dtk + belasan getline 3-5dtk berurutan +
  utang_outbox_flush), net_report_played sinkron di launch_game
  (2+2dtk), prot_scan_once Sleep 400-500ms, apply_drive_lock
  SendMessageTimeout broadcast 2dtk, guard_one_game parse path
  per proses x per game tiap 3dtk.
- Perbaikan: refresh fetch di thread latar -> WM_APP+42 apply di UI
  (QRIS decode tetap UI dari byte mentah; outbox flush ikut thread
  latar), PLAYED thread latar -> WM_APP+43 (close-after tetap
  sinkron biar statistik tidak hilang), redirect proteksi thread
  latar, broadcast drive-lock thread latar, guard precompute daftar
  exe tile sekali per scan.
- Source sebelum edit: src-plus-v7/. Paket paket-plus-v8/ ->
  GameMenuPlus-v8.zip. Server tidak wajib diganti.

GameMenu+ v9 kedip strip gabungan (13 Des 2026 18:51 WIB):
- Ade konfirmasi GameMenu lama tidak kedip; kedip bawaan gabungan.
- Diff v33.57 vs gabungan: timer/paint dasar sama; yang baru thread
  chat+FAB, noerase v6, frame cache v5, g_frameDirty v7, refresh
  latar v8 (apply hanya invalidate ticker/panel berubah).
- Perbaikan: paint_strip_children_now - child strip atas/bawah
  RedrawWindow UPDATENOW sinkron di akhir paint parent penuh
  (jalur cache + jalur normal), celah antre child ditutup.
  WS_EX_COMPOSITED tetap dilarang/dicabut.
- Source sebelum edit: src-plus-v8/. Paket paket-plus-v9/
  -> GameMenuPlus-v9.zip. Server tidak wajib diganti.

GameMenu+ v10 hapus semua utang satu nama (13 Des 2026 19:02 WIB):
- Perintah Ade: hapus semua utang user tertentu lewat bot Telegram.
- ChatGabung.c saja (GameMenuChat.cpp TIDAK berubah, jalur
  paint/kedip tidak disentuh): perintah baru
  /utang hapus nama <nama> di HandleUtangCommand, sebelum cabang
  lunas/belum/hapus-id. Nama dinormalisasi (trim, spasi/tab
  beruntun jadi satu, huruf besar; UtangNormalizeName) dan cocok
  persis dengan nama baris valid (spasi boleh). Semua entri nama
  itu dihapus (termasuk LUNAS). Balasan: nama + jumlah entri +
  total nilai Rp (sisa belum lunas disebut kalau beda). Nama
  tidak ketemu: balas tidak ada utang atas nama itu, tidak
  menghapus apa pun. Format kosong: balas contoh format.
- Backup dulu: CopyFileW utang.txt -> utang.txt.bak-hapus-nama
  (folder sama, tertimpa tiap hapus-nama berhasil); backup gagal
  = penghapusan dibatalkan. Sesudah hapus: UtangSaveAndReload
  (UTANG_LIST ke 127.0.0.1:18899) seperti perintah utang lain.
- /utang hapus <id> tetap persis (UtangHapusNamaArg menolak
  "hapus 3"/"hapus namaku"). Teks /utang bantuan ditambah baris
  hapus nama + contoh. Uji logika normalisasi/argumen lokal OK.
- Ade belum pakai client terakhir, jadi zip v10 berisi server +
  client TERBARU dua-duanya dan README menyuruh ganti dua-duanya:
  server di C:\GameMenuPlus, client di folder client.
- Source sebelum edit: src-plus-v9/. Paket paket-plus-v10/
  -> GameMenuPlus-v10.zip.

GameMenu+ v11 manifest DPI (13 Des 2026 19:22 WIB, bukti scaling):
- Bukti: PC-09 scaling Windows 125% custom 1366x768 (screenshot Ade);
  exe lama ikut kedip, chat OFF tetap kedip, tampilan.txt bersih
  (zoom50 lebar198 tinggi250, latar_gambar kosong, ticker0,
  maksimal0). Penyebab: tanpa manifest DPI, DWM bitmap-scaling
  jendela, strip atas/bawah kedip tiap aktivasi/restore.
- Kode TIDAK berubah dari v10. Baru: src/GameMenuPlus.manifest
  (dpiAwareness PerMonitorV2,System + dpiAware true/pm, supportedOS
  Win10+8.1, TANPA Common Controls v6 biar tampilan kontrol persis),
  src/gamemenu.rc (ikon icons/jn-logo.ico salinan gamemenu-github +
  manifest RT_MANIFEST), src/icons/jn-logo.ico.
- Build: windres src/gamemenu.rc -O coff -o build/gamemenu-v11.res,
  link server/client sama seperti biasa tapi gamemenu-v11.res
  menggantikan build/gamemenu.res. Manifest terverifikasi tertanam
  di kedua exe (strings dpiAwareness PerMonitorV2,System).
- Layout: tidak ada WM_DPICHANGED/skala font di kode, layout piksel
  tetap (TOP_H46, jendela 1120x680). Di 125% jendela fisik 1120x680
  muat 1366x768 (dulu ter-scale 1400x850). Risiko: DEFAULT_GUI_FONT
  + MakeFont chat (LOGPIXELSY) jadi ~25% lebih besar relatif kotak
  tetap, label sempit (Kategori: 55px) bisa mepet/kepotong; tile
  GDI+ UnitPixel tidak berubah. Belum dites live.
- Source sebelum edit: src-plus-v10/. Paket paket-plus-v11/
  -> GameMenuPlus-v11.zip (7 file sama v10, README v11).

GameMenu+ v12 paint cache dari bukti log DIAG (13 Des 2026 19:31 WIB):
- Bukti log Ade: PAINT rect=0,0,1087,641 durasi=437ms frameDirty=0,
  ERASEBKGND 4x sebelum paint, paint lain 0ms. Akar: rect restore
  tidak menutup 100% client jadi jalur frame-cache v7 lolos, lalu
  redraw grid+cover GDI+ dari bitmap asli makan 437ms di PC-09.
- Cover tile di-cache hasil scale persis ukuran tile
  (Game::bmpScaled/scaledSrc/scaledW/H, scaled_bitmap/cover_scaled
  GameMenuChat.cpp ~6602-6623, dipakai tile ~6820; QRIS ~6526 dan
  background ~6749 cache scale yang sama). Invalid kalau sumber/
  ukuran berubah (daftar game/zoom/lebar/tinggi/skin lewat ukuran).
  free_bitmaps + ganti poster ikut menghapus cache scale.
- Paint besar >50% client + frame tidak kotor = blit rect dari
  frame cache saja (~6687-6720), target <30ms, strip child sinkron.
- WM_ERASEBKGND jendela utama sudah return 1, dipertahankan +komentar.
- Log permanen ringkas: paint >50ms dicatat baris PAINT rect/durasi/
  frameDirty/cache ke Data\GameMenu.log (paintT0 ~6645, log ~6709/6912).
- Manifest DPI v11 + /utang hapus nama v10 tetap. WS_EX_COMPOSITED
  tetap dilarang. Source sebelum edit: src-plus-v11/.
  Paket paket-plus-v12/ -> GameMenuPlus-v12.zip (7 file sama v11).

GameMenu+ v13 frame cache kepakai (13 Des 2026 19:45 WIB, log v12 Ade):
- Bukti: PAINT rect=0,0,1087,641 durasi 63-578ms cache=0 berulang.
  Syarat gagal = g_frameDirty. WM_SIZE memanggil invalidate_full
  TANPA syarat tiap minimize/restore (ukuran sama pun kotor),
  WM_MOUSEMOVE hover juga invalidate_full. Log v12 frameDirty=0
  menyesatkan: dicetak sesudah g_frameDirty=false akhir paint.
- Fix: WM_SIZE ukuran sama/minimize tidak mengotori frame (cuma
  InvalidateRect, paint blit cache); ukuran berubah tetap
  invalidate_full. Hover invalidate tile lama+baru saja
  (tile_rect helper), paint sebagian memperbarui buffer frame.
- Log PAINT >50ms: dirty ditangkap awal paint + miss=dirty|buf|ukuran.
- Manifest DPI v11 + /utang hapus nama tetap, tanpa WS_EX_COMPOSITED.
  Source sebelum edit: src-plus-v12/. Paket paket-plus-v13/
  -> GameMenuPlus-v13.zip (7 file sama v12, README v13).
  Client md5 4406ac156e29d6083b6ee4d2bdc5aba8,
  server md5 73acd89fb350daa1f882574295f06f9f,
  zip md5 bbcbe8e01bc99f2df9ec621e5a1c3862.

Dokumentasi permanen semua fix (13 Des 2026 19:55 WIB, perintah Ade
"semua yg fix disimpan sekalian readme nya"):
- README-FIX-GameMenuPlus.md di folder ini = riwayat lengkap v1-v13
  (terbukti + gagal, v7 WS_EX_COMPOSITED hang jangan dipakai), akar
  kedip bukti log DIAG, topologi, saklar chat, cara pasang, perintah
  utang, cara tes + baca log PAINT. Baca itu dulu sebelum utak-atik
  kedip/paint lagi. Salinan ikut di paket-plus-v13/ dan zip v13
  (8 file, exe tidak berubah: client 4406ac156e29d6083b6ee4d2bdc5aba8,
  server 73acd89fb350daa1f882574295f06f9f; zip md5 baru
  04a1f3a80728fb99190006cf5845bdab, sebelumnya
  bbcbe8e01bc99f2df9ec621e5a1c3862 tanpa README-FIX).

GameMenu+ v14 /utang ringkas opsi 1 (13 Des 2026 20:03 WIB):
- Ade pilih opsi 1 preview-utang-rapi.png. ChatGabung.c UtangDoList
  mode 0: ringkas per orang satu baris urut sisa terbesar, total
  semua, petunjuk detail. Mode 1/2 detail tidak berubah.
- Source sebelum edit: src-plus-v13/. Paket paket-plus-v14/
  -> GameMenuPlus-v14.zip (8 file sama v13, README v14 + README-FIX).

GameMenu+ v15 Pengaturan lengkap + Tagihan + kunci file (13 Des 2026 20:36 WIB):
- Dialog Pengaturan 8 tab semua pengaturan (DAFTAR-PENGATURAN-SEMUA.md
  + Chat ID, port inbox, akun pending, covers, kategori), token
  tersamar, simpan file config sama. ChatGabung: Tagihan opsi 3
  (tagihan.txt format/lambang), inbox-port.txt default 18900,
  telegram ENC1 decode. Kunci file config: hidden/readonly/icacls
  deny + token teracak + backup, buka pakai password Pengaturan.
- Satu folder: dua exe boleh satu folder, jalan di PC server
  server saja; bareng berisiko mutex chat/config/Data bentrok.
- Source sebelum edit: src-plus-v14/. Paket paket-plus-v15/
  -> GameMenuPlus-v15.zip.

GameMenu+ v16 audit teliti (13 Des 2026 21:38 WIB):
- ChatGabung.c: UtangReplyBantuan lengkap (/utang bantuan, /semua,
  reply [PC-xx], pesan biasa); ringkas judul Tagihan + emoji orang;
  padding barang supaya kolom Rp sejajar.
- GameMenuChat.cpp: CFG_LOCK_FILES + akun.txt/akun_pending.txt;
  label restart Mode/IP/Port; covers read-only; label kategori.
- Source sebelum edit: src-plus-v15/. Paket paket-plus-v16/
  -> GameMenuPlus-v16.zip.

GameMenu+ v17 form edit akun (13 Des 2026 21:48 WIB):
- GameMenuChat.cpp: form akun tab Database (akun_backup,
  akun_update_form, hash pw_hash sama), kategori.txt kategori
  kosong dari Pengaturan + CFG_LOCK_FILES.
- ChatGabung.c: /utang nama <nama> + bantuan.
- Source sebelum edit: src-plus-v16/. Paket paket-plus-v17/
  -> GameMenuPlus-v17.zip.

GameMenu+ v18 pilihan kategori baku (13 Des 2026 21:50 WIB):
- GameMenuChat.cpp: KATEGORI_BAKU 12 pilihan awal + kategori_pilihan_
  load/save (Data\kategori.txt, pilihan awal digabung sekali pakai
  penanda #pilihan-baku, server saja; hapusan tidak balik sendiri).
  fill_categories + combobox Category Edit Game membaca pilihan.
  Tab Database: combobox ST_KAT_PILIH 797 + Tambah Pilihan 798 /
  Hapus Pilihan 799, langsung simpan, konfirmasi hapus, hapus pilihan
  tidak menghapus/mengubah game, hormati Kunci File, client terkunci.
  set_save_extra: rename kategori sinkron kategori.txt, baris ekstra
  jadi pilihan tanpa dobel.
- Source sebelum edit: src-plus-v17/. Paket paket-plus-v18/
  -> GameMenuPlus-v18.zip.

GameMenu+ v19 ikon Tagihan bisa diganti semua (14 Des 2026 00:10 WIB):
- ChatGabung.c TagihanCfg + emojiOrang/emojiTanggal/emojiPc/
  emojiBarangLain (default orang/kalender/komputer/paket), parse
  emoji_orang=/emoji_tanggal=/emoji_pc=/emoji_barang_lain= di
  tagihan.txt, kosong = tanpa ikon. Fallback barang lain pakai
  emojiBarangLain. Audit: itu semua emoji hardcode Tagihan/chat;
  Billing/Jajanan/Es sudah bisa diganti sejak v15.
- GameMenuChat.cpp tab Tagihan: 4 kotak ikon (ST_TAG_EMOJI_ORANG
  789/TGL 800/PC 812/LAIN 813) + daftar lambang jadi EDIT wide
  UTF-16 (utf8_to_w/dlg_text_utf8) — fix mojibake satu baris di
  screenshot Ade (edit ANSI + \n tanpa \r). Simpan tagihan.txt UTF-8.
- Source sebelum edit: src-plus-v18/. Paket paket-plus-v19/
  -> GameMenuPlus-v19.zip.

GameMenu+ v20 tombol Cari di ujung kotak path (14 Des 2026 00:12 WIB):
- GameMenuChat.cpp: ST_UTANG_BROWSE 814/ST_COVERS_BROWSE 815/
  ST_BGIMG_PATH 816/ST_QRIS_PATH 817. Tagihan + covers dapat
  tombol Cari... di ujung kotak (dialog file/folder Windows,
  hasil masuk kotak); latar gambar + QRIS dapat kotak path +
  Cari... di ujungnya; tombol folder database diganti nama
  Cari Folder... (posisi sama). Redirect = alamat web, tanpa Cari.
- covers_dir()/cover_abs(): folder covers bisa diganti beneran,
  Data\covers-path.txt (server saja, ikut CFG_LOCK_FILES),
  kosong = covers di folder database. Semua jalur cover lewat
  helper. Simpan reload cover.
- Source sebelum edit: src-plus-v19/. Paket paket-plus-v20/
  -> GameMenuPlus-v20.zip.

GameMenu+ v21 scroll grid + dialog DPI (14 Des 2026 00:16 WIB):
- GameMenuChat.cpp: scroll grid menandai g_frameDirty (akar video
  Ade: jalur cache on_paint mem-blit frame lama, scroll diam +
  tile dobel), wheel delta diakumulasi, wheel dari kontrol anak
  berfokus diteruskan ke jendela utama, PageUp/Down/Home/End/
  panah scroll grid. Dialog Pengaturan diskala DPI (kontrol+font),
  dibatasi area kerja, WS_VSCROLL + wheel + scrollbar semua tab
  (setdlg_apply_scroll/tabBase), wheel anak diteruskan ke dialog.
- Source sebelum edit: src-plus-v20/. Paket paket-plus-v21/
  -> GameMenuPlus-v21.zip.

GameMenu+ v22 pemilih emoji + paste emoji (14 Des 2026 00:26 WIB):
- GameMenuChat.cpp: loop dialog Pengaturan wide (GetMessageW/
  DispatchMessageW; ANSI lama membuang emoji panel/paste), subclass
  emoji_edit_proc WM_PASTE CF_UNICODETEXT + WM_UNICHAR, font Segoe
  UI Emoji diskala DPI, grid 36 tombol emoji ST_EMOJI_PICK0 820
  klik masuk kotak emoji terakhir fokus (EN_SETFOCUS), tabCtl 140.
- Source sebelum edit: src-plus-v21/. Paket paket-plus-v22/
  -> GameMenuPlus-v22.zip.

GameMenu+ v23 klik emoji + audit Pengaturan (14 Des 2026 01:00 WIB):
- GameMenuChat.cpp saja (ChatGabung.c tidak berubah): emoji
  subclass target/seleksi + tombol grid MA_NOACTIVATE; audit
  8 tab diperbaiki (daftar lengkap di README-FIX v23).
- Source sebelum edit: src-plus-v22/. Paket paket-plus-v23/
  -> GameMenuPlus-v23.zip.

GameMenu+ v24 Pilih per ikon + emoji 111 scroll (14 Des 2026 01:02 WIB):
- GameMenuChat.cpp saja: tombol Pilih 857..860 di sebelah tiap
  kotak ikon tab Tagihan -> popup GameMenuEmojiPop target
  eksplisit, klik emoji SetWindowTextW kotak itu + Kosongkan/
  Batal. Grid bawah khusus daftar lambang. EMOJI_PICK_N 111,
  popup scroll wheel+scrollbar, tinggi maks 85% area kerja,
  footer tetap; grid bawah 111 tombol scroll dialog; tabCtl 180.
- Build WAJIB build/gamemenu-v11.res (manifest PerMonitorV2),
  bukan build/gamemenu.res lama tanpa manifest.
- Source sebelum edit: src-plus-v23/. Paket paket-plus-v24/
  -> GameMenuPlus-v24.zip.

GameMenu+ v25 tab Tagihan berbayang sesudah scroll (14 Des 2026 01:15 WIB):
- GameMenuChat.cpp saja: grid 111 tombol emoji di tab Tagihan
  dihapus (isi tab 624px > area 472, wajib scroll), diganti
  tombol Pilih emoji lambang... ST_TAG_LAMBANG_PICK 861 ->
  popup emoji scroll mode sisip di kursor daftar lambang.
  Tab Tagihan muat tanpa scroll. setdlg_apply_scroll +
  emoji_pop_apply_scroll: hide keluar area, DeferWindowPos
  SWP_NOCOPYBITS, SetWindowRgn clip area isi, RedrawWindow
  erase all children; anak dialog WS_CLIPSIBLINGS; lebar
  dialog + SM_CXVSCROLL (dlg_rect tidak hitung WS_VSCROLL,
  tombol Pilih kanan kepotong).
- Build WAJIB build/gamemenu-v11.res (manifest PerMonitorV2).
- Source sebelum edit: src-plus-v24/. Paket paket-plus-v25/
  -> GameMenuPlus-v25.zip.

GameMenu+ v26 hapus kotak Barang tab Database + impor/ekspor txt
(14 Des 2026 01:24-01:26 WIB):
- Screenshot Ade tab Database: kotak Barang Tagihan isi
  Jajanan/Es, "ga usah ada di sini kan sudah ada di Tagihan,
  ngapain lagi di situ". Kotak + label + ST_BARANG + hBarang
  SetDlg DIHAPUS. Layout Database dua kolom sejajar kategori:
  Akun pelanggan kiri 12..312 (list/nama/password/aktif/tombol
  dilebarkan), Persetujuan akun baru kanan 325..625, info
  Daftar game pindah kanan bawah pending.
- Simpan Pengaturan TIDAK menulis barang.txt dari kotak Database
  lagi (blok lama dihapus). Daftar barang/lambang cukup tab
  Tagihan: nama daftar lambang (sebelum =) yang belum ada
  DIGABUNG ke barang.txt server pas Simpan (dedup case-
  insensitive, maks 40, isi lama tidak hilang, kosongkan
  lambang tidak mengosongkan barang.txt), barang_load() sesudah.
  Hapus/ubah nama barang tetap dialog Daftar Barang jendela
  Tagihan server. Dropdown barang form Tagihan tidak disentuh.
- Ade 01:26 kata blokir "ga bisa upload notepad?": tombol
  Impor txt + Ekspor txt (ST_IMPEXP0 940, 7 daftar x2) di semua
  kotak daftar: kata blokir, kata blokir tambahan (tab
  Proteksi, kotak dipendekkan), daftar game 1-game + kecuali
  (Umum), kategori game (Database), mapping nama PC
  (Jaringan), lambang barang (Tagihan, wide UTF-8). Akun tidak
  (isi password), HARGA/PENGUMUMAN teks bebas tidak.
  Format satu isi per baris; impor gabung daftar ada, dobel
  dilewati (lambang/mapping dedup nama/IP sebelum =, baris
  tanpa = dilewati), komentar #/; dilewati, BOM UTF-8 +
  UTF-16LE notepad dibaca, laporan nambah/dobel/lewat, permanen
  sesudah Simpan Pengaturan. Ekspor isi kotak CRLF ke txt
  pilihan (overwrite tanya). Client: tombol daftar milik
  server ikut terkunci (daftar/kecuali/kategori/mapping/lambang).
- Source sebelum edit: src-plus-v25/. Paket paket-plus-v26/
  -> GameMenuPlus-v26.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v27 kotak daftar CRLF + font terbaca (14 Des 2026 01:28 WIB):
- Screenshot Ade tab Umum daftar/kecuali 1-game nyatu satu baris.
  Akar: EDIT multiline cuma putus baris di CRLF, isi file config
  LF saja, mkEdit ANSI menerima mentah. Fix to_crlf() di mkEdit
  multiline + refresh SetWindowTextA hKata/hKategori; dlg_text
  buang CR pas Simpan, file tetap LF.
- Audit kotak daftar semua tab (daftar/kecuali, kata+tambahan,
  kategori, mapping PC, HARGA/PENGUMUMAN, lambang): font
  Consolas 15 diskala DPI (hListFont, fallback Courier New,
  lambang tetap emoji), WS_HSCROLL semua multiline, mkEditU
  EM_LIMITTEXT 60000.
- Source sebelum edit: src-plus-v26/. Paket paket-plus-v27/
  -> GameMenuPlus-v27.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v28 layout Pengaturan tumpang tindih (14 Des 2026 01:29 WIB):
- Screenshot Ade tab Proteksi Keamanan Game tumpang tindih.
  Akar: Redirect v15 y308 menimpa Kunci drive y306 + Huruf.
  Fix: Keamanan 254/276/300, Redirect 330, Kill 362, Proteksi
  file 390/410, catatan 442 dipendekkan; isi tab bawah 460.
- Audit rect 8 tab: Database label kosong x80 (tidak menimpa
  Aktif) + label Kategori pendek; Jaringan label mapping
  right 620; Chat label Token pendek; Tagihan tepi kanan
  <=625; Umum daftar/kecuali naik y186/206 h192 tombol 406.
- Source sebelum edit: src-plus-v27/. Paket paket-plus-v28/
  -> GameMenuPlus-v28.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v29 hapus form akun tab Database (14 Des 2026 01:39-01:40 WIB):
- Screenshot Ade dialog Kelola Akun Pelanggan sama persis akun
  di Pengaturan tab Database, "ini bukannya sama"; koreksi Ade:
  "yang di Pengaturan yang dihapus". Form Akun pelanggan
  (list/nama/password/Aktif/Tambah/Simpan/Hapus) + Persetujuan
  akun baru (list/Setujui/Tolak) di tab Database DIHAPUS:
  kontrol, handler ST_AKUN_*/ST_PENDING_*, field SetDlg,
  akun_backup/akun_update_form (cuma dipakai form itu).
  Dialog Kelola Akun Pelanggan TIDAK disentuh (tombol Kelola
  Akun jendela Tagihan server tetap, tambah/reset password/
  aktif-nonaktif/hapus/setujui/tolak tetap di situ).
- Layout Database dirapikan: folder covers naik y118-144,
  info Daftar game + petunjuk akun y150, kategori label y182
  kotak y202 tinggi 190 (dulu 78), pilihan baku combobox y200
  tombol y232 catatan y268/286, impor/ekspor y398. Isi tab
  berakhir y424, muat tanpa scroll.
- Source sebelum edit src-plus-v28/. Paket paket-plus-v29/
  -> GameMenuPlus-v29.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v30 kata blokir digabung satu daftar
(14 Des 2026 01:47 WIB):
- Ade: "gabungin aja ngapain ada 2". Tab Proteksi satu kotak
  kata blokir tinggi (460,60,165,186) + satu pasang Impor/
  Ekspor txt. kata_blokir_gabung() baca kata-blokir.txt +
  kata-blokir-tambahan.txt, komentar/kosong dilewati, dedup
  case-insensitive. Simpan Pengaturan + dialog Proteksi
  menulis satu file kata-blokir.txt lalu menghapus file
  tambahan lama (Data + sebelah exe). prot_load_keywords
  tetap baca dua file lama digabung dedup.
- Impor/ekspor 6 daftar, ID ST_IMPEXP0+0..11 (daftar lain
  digeser -2). hKataTambah dihapus.
- Source sebelum edit src-plus-v29/. Paket paket-plus-v30/
  -> GameMenuPlus-v30.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v31 hapus label petunjuk akun tab Database
(14 Des 2026 01:51 WIB):
- Ade: "ga usah itu" label "Akun: tombol Kelola Akun di
  Tagihan." mkLab(4,325,150) dihapus, info Daftar game
  lebar 300 -> 610. Layout Database lain tetap.
- Source sebelum edit src-plus-v30/. Paket paket-plus-v31/
  -> GameMenuPlus-v31.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v32 kotak isi teks berjalan (14 Des 2026 01:56 WIB):
- Ade checkbox "Tampilkan teks berjalan": "nulisnya di mana
  ini". Isi ticker dulu cuma dari PENGUMUMAN (kotak Isi
  PENGUMUMAN tab Panel Kiri), tidak ada kotak dekat checkbox.
- Kotak "Isi teks berjalan:" tab Umum di sebelah checkbox
  (label 325,148 kotak wide 440,144,185,24, maks 500).
  Tersimpan Data\teks-berjalan.txt (server; client kotak
  terkunci tampil nilai efektif dari server). Kosong = ikut
  isi PENGUMUMAN (perilaku lama). ticker_source_text():
  teks-berjalan menang, kosong fallback pengumuman; dipakai
  server_refresh_ticker + jawaban PENGUMUMAN ke client, jadi
  client ikut berubah tanpa restart. Terapkan langsung
  tampil, Batal pulihkan snapshot, ikut Kunci File + migrasi.
- Source sebelum edit src-plus-v31/. Paket paket-plus-v32/
  -> GameMenuPlus-v32.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v33 barang lambang + kategori sinkron (14 Des 2026 02:05 WIB):
- barang_load() gabung nama daftar lambang tagihan.txt (exeDir
  + Data) tiap baca; Simpan samakan barang.txt sebelah exe.
  Dropdown Barang server CBN_DROPDOWN refresh; client
  client_barang_refresh BARANG_LIST pas dropdown dibuka +
  Muat Ulang.
- Protokol KATEGORI_LIST (KITEM+END) server->client, cache
  g_kategoriServer, fetch pas refresh server + berkala latar
  + dropdown kategori dibuka; fill_categories client gabung
  server+lokal. Sesudah Simpan fill_categories+refilter.
- Source sebelum edit: src-plus-v32/. Paket paket-plus-v33/
  -> GameMenuPlus-v33.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v34 simpan daftar lambang persisten (14 Des 2026 02:15 WIB):
- Ade nambah Jus di daftar lambang, Simpan, buka lagi Jus hilang
  (Billing juga tidak tampil). Akar: baris tanpa "=" ditulis
  apa adanya tapi dibuang pas baca ulang; default Billing cuma
  kalau tagihan.txt kosong total + Simpan isi kotak saja;
  cfg_write_any bandingkan salinan Data\ walau nulis exeDir.
- lambang_parse_into terima baris tanpa "=" (nama awal + emoji),
  baca/simpan gabung nama lama+baru dua salinan tagihan.txt
  dedup, Billing selalu ada, dua salinan disamakan, verifikasi
  baca ulang sesudah Simpan. Bot baca baris tanpa "=" +
  fallback Data\tagihan.txt.
- Source sebelum edit: src-plus-v33/. Paket paket-plus-v34/
  -> GameMenuPlus-v34.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v54 hapus barang hilang + daftar lengkap + Muat
Ulang cepat (14 Des 2026 02:28-02:29 WIB):
- Simpan Pengaturan: nama dihapus sengaja dari daftar
  lambang (awal ada, akhir tidak ada, kecuali Billing) juga
  dibuang dari barang.txt (dulu barang.txt lama digabung
  utuh, Jus tetap terkirim BARANG_LIST ke client).
  barang_del/barang_rename ikut ubah baris lambang dua
  salinan tagihan.txt; barang_save_locked tulis dua salinan
  barang.txt. lambang_disk_gabung gabung nama barang.txt
  dua salinan (Billing/Jajanan tampil lagi). Client hapus
  cache barang.txt lokal sesudah BARANG_LIST sukses.
- Muat Ulang: timeout LIST/KATEGORI/BARANG 1200/1200/2000
  ms; bitmap cover dipakai ulang per nama file, tidak
  decode ulang semua cover tiap Muat Ulang.
- Source sebelum edit: src-plus-v34/. Paket paket-plus-v54/
  -> GameMenuPlus-v54.zip. Build WAJIB build/gamemenu-v11.res.

GameMenu+ v36 hapus barang permanen (14 Des 2026 02:36 WIB):
- Ade sudah hapus Jus + Simpan + Muat Ulang v54, Jus masih
  ada dropdown client. Akar: gabungan v34/v54 membaca semua
  salinan lama (barang/tagihan exeDir+Data) dan menghidupkan
  nama dari salinan basi; hapus cuma bersih di file yang
  kebetulan ditulis. Client refresh gagal juga diam saja.
- Kotak lambang otoritatif: Simpan menulis isi kotak saja
  (+Billing) ke dua salinan tagihan+barang paksa
  (tulis_dua_salinan, tanpa jalan pintas isi-sama), nama
  disk/kotak-awal yang tidak ada di kotak akhir dicatat
  barang-hapus.txt (tombstone dua salinan, ikut Kunci File)
  dan ditolak barang_load + lambang_disk_gabung. Nambah lagi
  mencabut tombstone. barang_del/rename ikut catat.
  Verifikasi dua salinan: terhapus wajib tidak ada.
- Client barang refresh retry 2x, Muat Ulang gagal = pesan.
  HELLO token VER=36.
- Source sebelum edit: src-plus-v54/. Paket paket-plus-v36/
  -> GameMenuPlus-v36.zip. Build WAJIB build/gamemenu-v11.res.
