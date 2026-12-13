@echo off
REM ==================================================================
REM  Pasang-GameMenuPlus-Server.bat - GameMenu+ v4 (SERVER)
REM  Lokasi pasang: C:\GameMenuPlus (perintah Ade 13 Des 2026).
REM  Program + pengaturan chat + folder Data SEMUA satu folder di
REM  C:\GameMenuPlus. TIDAK lagi baca folder lama.
REM  Bat ini: buat C:\GameMenuPlus kalau belum ada, copy exe,
REM  MIGRASI sekali (hanya kalau file tujuan belum ada, tidak
REM  menimpa): config chat dari C:\Chat-JinkNet dan folder
REM  Data GameMenu dari D:\Game Menu Server\Data (disalin, yang
REM  di D: TIDAK dihapus/dipindah) + buka firewall 18899 + 18900.
REM  Sesudah GameMenu+ terbukti jalan, folder lama BOLEH DIHAPUS.
REM  PENTING: sebelum jalanin GameMenu+, MATIKAN dulu GameMenu
REM  server lama DAN chat server lama (port + poller Telegram
REM  bentrok kalau jalan bareng).
REM ==================================================================
net session >nul 2>&1
if errorlevel 1 (
  echo HARUS Run as administrator. Klik kanan file ini, pilih "Run as administrator".
  pause
  exit /b 1
)
if not exist "%~dp0GameMenuPlusServer.exe" (
  echo GameMenuPlusServer.exe tidak ketemu di sebelah file ini.
  echo Extract dulu semua isi zip ke SATU folder, baru jalanin file ini.
  pause
  exit /b 1
)
set "TARGET=C:\GameMenuPlus"
if not exist "%TARGET%" mkdir "%TARGET%"
if not exist "%TARGET%" (
  echo GAGAL membuat folder %TARGET%.
  echo Pastikan drive F: ada di PC server ini.
  pause
  exit /b 1
)
echo Komputer: %COMPUTERNAME%
echo Target  : %TARGET%
echo.
echo [1/5] Copy GameMenu+ ke %TARGET%...
copy /Y "%~dp0GameMenuPlusServer.exe" "%TARGET%\GameMenuPlusServer.exe" >nul
if errorlevel 1 (
  echo GAGAL copy. Mungkin GameMenu+ masih jalan. Matikan dulu, coba lagi.
  pause
  exit /b 1
)
if exist "%~dp0Matikan-GameMenuPlus.bat" copy /Y "%~dp0Matikan-GameMenuPlus.bat" "%TARGET%\Matikan-GameMenuPlus.bat" >nul
echo [2/5] Migrasi pengaturan chat lama ke %TARGET%...
REM Hanya menyalin kalau file tujuan BELUM ada. Isi file tidak ditampilkan.
if not exist "%TARGET%\telegram.txt" if exist "C:\Chat-JinkNet\telegram.txt" copy /Y "C:\Chat-JinkNet\telegram.txt" "%TARGET%\telegram.txt" >nul
if not exist "%TARGET%\nama-pc.txt" if exist "C:\Chat-JinkNet\nama-pc.txt" copy /Y "C:\Chat-JinkNet\nama-pc.txt" "%TARGET%\nama-pc.txt" >nul
if not exist "%TARGET%\server.txt" if exist "C:\Chat-JinkNet\server.txt" copy /Y "C:\Chat-JinkNet\server.txt" "%TARGET%\server.txt" >nul
if not exist "%TARGET%\nama-operator.txt" if exist "C:\Chat-JinkNet\nama-operator.txt" copy /Y "C:\Chat-JinkNet\nama-operator.txt" "%TARGET%\nama-operator.txt" >nul
if not exist "%TARGET%\call-interval.txt" if exist "C:\Chat-JinkNet\call-interval.txt" copy /Y "C:\Chat-JinkNet\call-interval.txt" "%TARGET%\call-interval.txt" >nul
if not exist "%TARGET%\utang-path.txt" if exist "C:\Chat-JinkNet\utang-path.txt" copy /Y "C:\Chat-JinkNet\utang-path.txt" "%TARGET%\utang-path.txt" >nul
if exist "%TARGET%\telegram.txt" (
  echo Pengaturan chat siap di %TARGET%
) else (
  echo PERINGATAN: telegram.txt belum ada di %TARGET% dan tidak ketemu di folder lama.
  echo Chat Telegram tidak akan jalan sampai telegram.txt ditaruh di %TARGET%.
)
echo [3/5] Migrasi folder Data GameMenu dari D:\Game Menu Server\Data...
REM Disalin saja, yang di D: tidak dihapus dan tidak dipindah.
REM robocopy /XC /XN /XO = hanya file yang BELUM ada di tujuan yang
REM disalin; file yang sudah ada di C:\GameMenuPlus\Data tidak ditimpa.
if exist "D:\Game Menu Server\Data" (
  robocopy "D:\Game Menu Server\Data" "%TARGET%\Data" /E /XC /XN /XO /NFL /NDL /NJH /NJS /NP >nul
  echo Folder Data tersalin ke %TARGET%\Data ^(yang di D: tetap utuh^).
) else (
  echo Folder D:\Game Menu Server\Data tidak ketemu, migrasi Data dilewati.
)
if not exist "%TARGET%\Data" mkdir "%TARGET%\Data"
if exist "%TARGET%\Data\utang.txt" (
  echo Buku utang siap di %TARGET%\Data\utang.txt
) else (
  echo PERINGATAN: %TARGET%\Data\utang.txt belum ada.
  echo Buku utang akan kosong sampai file itu ada.
)
echo [4/5] Samakan utang-path.txt ke Data baru di F:...
REM Kalau salinan utang-path.txt masih menunjuk path D: lama, tulis
REM ulang HANYA salinan di %TARGET% jadi Data\utang.txt (relatif
REM folder GameMenu+). File lama tidak diubah.
if not exist "%TARGET%\utang-path.txt" goto buatutangpath
findstr /I /B /C:"D:" "%TARGET%\utang-path.txt" >nul 2>&1
if errorlevel 1 goto utangpathok
echo Data\utang.txt>"%TARGET%\utang-path.txt"
echo utang-path.txt diarahkan ke Data\utang.txt di folder GameMenu+.
goto utangpathdone
:buatutangpath
echo Data\utang.txt>"%TARGET%\utang-path.txt"
echo utang-path.txt dibuat: Data\utang.txt
goto utangpathdone
:utangpathok
echo utang-path.txt sudah benar, tidak diubah.
:utangpathdone
echo [5/5] Buka firewall inbound TCP 18899 (GameMenu) + 18900 (chat)...
netsh advfirewall firewall delete rule name="GameMenuChat Gabung 18899" protocol=TCP localport=18899 >nul 2>&1
netsh advfirewall firewall delete rule name="GameMenuChat Gabung 18900" protocol=TCP localport=18900 >nul 2>&1
netsh advfirewall firewall delete rule name="GameMenuPlus 18899" protocol=TCP localport=18899 >nul 2>&1
netsh advfirewall firewall add rule name="GameMenuPlus 18899" dir=in action=allow protocol=TCP localport=18899 >nul
netsh advfirewall firewall delete rule name="GameMenuPlus 18900" protocol=TCP localport=18900 >nul 2>&1
netsh advfirewall firewall add rule name="GameMenuPlus 18900" dir=in action=allow protocol=TCP localport=18900 >nul
echo Firewall OK.
echo.
echo Selesai. GameMenu+ BELUM dijalankan otomatis.
echo.
echo LANGKAH TES:
echo   1. Matikan GameMenu server lama DAN chat server lama.
echo   2. Jalanin %TARGET%\GameMenuPlusServer.exe
echo   3. Cek GameMenu tampil seperti biasa, lalu tes chat dari client
echo      dan kirim /utang ke bot Telegram.
echo   4. Kalau sudah terbukti jalan, folder lama boleh dihapus:
echo      D:\Game Menu Server dan C:\Chat-JinkNet.
pause
