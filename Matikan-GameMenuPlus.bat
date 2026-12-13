@echo off
REM Matikan GameMenu+ (server dan/atau client).
REM Sekalian matikan nama lama GameMenuChatServer/Client kalau masih
REM jalan, biar tidak dobel. Program lama lain tidak disentuh.
taskkill /F /IM GameMenuPlusServer.exe >nul 2>&1
taskkill /F /IM GameMenuPlusClient.exe >nul 2>&1
taskkill /F /IM GameMenuChatServer.exe >nul 2>&1
taskkill /F /IM GameMenuChatClient.exe >nul 2>&1
echo GameMenu+ dimatikan (kalau tadi jalan).
ping -n 3 127.0.0.1 >nul
exit /b 0
