@echo off
setlocal
if not defined QEMU set "QEMU=qemu-system-aarch64.exe"
"%QEMU%" -M raspi3b -kernel "%~dp0kernel8.img" -serial stdio %*
exit /b %errorlevel%
