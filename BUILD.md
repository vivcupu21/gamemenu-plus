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

GameMenu+ v3 anti-kedip (13 Des 2026 17:56 WIB, bug live PC-01):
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

GameMenu+ v4 minimize/restore berulang (13 Des 2026 18:06 WIB, bukti log PC-01):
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
- Bukti: PC-01 scaling Windows 125% custom 1366x768 (screenshot Ade);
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
  redraw grid+cover GDI+ dari bitmap asli makan 437ms di PC-01.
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
