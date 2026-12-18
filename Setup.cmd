@echo off
REM Copyright (C) 2026 Selbster
REM SPDX-License-Identifier: GPL-3.0-only
setlocal
set "CK2_TOOL=%~dp0CK2Cyr.exe"
powershell.exe -NoProfile -STA -Command "$ErrorActionPreference='Stop'; $exe=$env:CK2_TOOL; if (!(Test-Path -LiteralPath $exe -PathType Leaf)){throw 'Extract the whole ZIP first.'}; $folder=Split-Path (Split-Path $exe -Parent) -Parent; if (!(Test-Path -LiteralPath (Join-Path $folder 'CK2game.exe') -PathType Leaf)){throw 'Extract the ZIP into a CK2Cyr subfolder next to CK2game.exe.'}; if (Get-Process -Name CK2Cyr -ErrorAction SilentlyContinue){throw 'Close the previous CK2Cyr using Exit in the tray, then run Setup again.'}; $old=Join-Path ([Environment]::GetFolderPath('Startup')) 'CK2Cyr - Cyrillic Fix.lnk'; if(Test-Path -LiteralPath $old){Remove-Item -LiteralPath $old}; $line=[string][char]34 + $exe + [char]34 + ' ' + [char]37 + 'command' + [char]37; Write-Host ''; Write-Host $line; Write-Host ''; try {Set-Clipboard -Value $line; Write-Host 'Copied to clipboard.'} catch {Write-Host 'Clipboard unavailable. Copy the line manually.'}; Write-Host 'Paste into Steam - CK2 - Properties - General - Launch Options.'"
if errorlevel 1 echo Setup did not finish. See the message above.
pause
