#Requires -Version 5.1
$ErrorActionPreference = "Stop"

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$releaseDir = Join-Path $repoRoot "x64\Release"
$iconPath = Join-Path $repoRoot "co_caro\resources\logo.ico"
$stubPath = Join-Path $repoRoot "installer\setup_stub.cpp"
$stageDir = Join-Path $repoRoot "build\installer_stage"
$outputExe = Join-Path $repoRoot "installer\CoCaro_Setup.exe"
$vswhere = "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"

$requiredFiles = @(
    (Join-Path $releaseDir "co_caro.exe"),
    (Join-Path $releaseDir "sfml-graphics-2.dll"),
    (Join-Path $releaseDir "sfml-window-2.dll"),
    (Join-Path $releaseDir "sfml-audio-2.dll"),
    (Join-Path $releaseDir "sfml-system-2.dll"),
    (Join-Path $releaseDir "openal32.dll"),
    (Join-Path $releaseDir "assets\logo.png"),
    $iconPath,
    $stubPath
)

foreach ($file in $requiredFiles) {
    if (-not (Test-Path $file)) {
        throw "Required file missing: $file. Please build Release|x64 first."
    }
}

if (-not (Test-Path $vswhere)) {
    throw "vswhere.exe not found at $vswhere"
}
$vsInstallPath = & $vswhere -latest -products * -property installationPath
if (-not $vsInstallPath) {
    throw "Could not locate Visual Studio installation via vswhere.exe"
}
$vcvars64 = Join-Path $vsInstallPath "VC\Auxiliary\Build\vcvars64.bat"
if (-not (Test-Path $vcvars64)) {
    throw "vcvars64.bat not found at $vcvars64"
}

if (Test-Path $stageDir) {
    Remove-Item $stageDir -Recurse -Force
}
New-Item -ItemType Directory -Path $stageDir -Force | Out-Null

$zipPath = Join-Path $stageDir "CoCaro_Files.zip"
Write-Host "Compressing x64\Release\* to $zipPath ..."
Compress-Archive -Path (Join-Path $releaseDir "*") -DestinationPath $zipPath -CompressionLevel Optimal -Force

Copy-Item -Path $iconPath -Destination (Join-Path $stageDir "logo.ico") -Force

$installPs1 = @'
$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.Windows.Forms

$installDir = Join-Path $env:LOCALAPPDATA "Programs\CoCaro"
$stageDir = $PSScriptRoot
$zipFile = Join-Path $stageDir "CoCaro_Files.zip"
$iconSrc = Join-Path $stageDir "logo.ico"

if (-not (Test-Path $zipFile)) {
    [System.Windows.Forms.MessageBox]::Show("Khong tim thay goi du lieu cai dat (CoCaro_Files.zip).", "Co Caro Setup", "OK", "Error") | Out-Null
    exit 1
}

if (Test-Path $installDir) {
    Remove-Item $installDir -Recurse -Force -ErrorAction SilentlyContinue
}
New-Item -ItemType Directory -Path $installDir -Force | Out-Null

Expand-Archive -Path $zipFile -DestinationPath $installDir -Force
Copy-Item -Path $iconSrc -Destination (Join-Path $installDir "logo.ico") -Force

$exePath = Join-Path $installDir "co_caro.exe"
$iconDest = Join-Path $installDir "logo.ico"

$uninstallLines = @(
    '$ErrorActionPreference = "SilentlyContinue"',
    'Add-Type -AssemblyName System.Windows.Forms',
    '$installDir = $PSScriptRoot',
    '$desktopShortcut = Join-Path ([Environment]::GetFolderPath("Desktop")) "Co Caro.lnk"',
    '$startMenuDir = Join-Path ([Environment]::GetFolderPath("Programs")) "Co Caro"',
    'if (Test-Path $desktopShortcut) { Remove-Item $desktopShortcut -Force }',
    'if (Test-Path $startMenuDir) { Remove-Item $startMenuDir -Recurse -Force }',
    'Remove-Item "HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CoCaro" -Recurse -Force',
    'Start-Process -FilePath "cmd.exe" -ArgumentList "/c timeout /t 2 /nobreak >nul & rmdir /s /q `"$installDir`"" -WindowStyle Hidden',
    '[System.Windows.Forms.MessageBox]::Show("Da go cai dat Co Caro thanh cong.", "Co Caro Uninstall", "OK", "Information") | Out-Null'
)
Set-Content -Path (Join-Path $installDir "uninstall.ps1") -Value ($uninstallLines -join "`r`n") -Encoding UTF8
Set-Content -Path (Join-Path $installDir "uninstall.cmd") -Value "@echo off`r`npowershell -NoProfile -ExecutionPolicy Bypass -File `"%~dp0uninstall.ps1`"`r`n" -Encoding ASCII

$wsh = New-Object -ComObject WScript.Shell

$desktopPath = [Environment]::GetFolderPath("Desktop")
$scDesktop = $wsh.CreateShortcut((Join-Path $desktopPath "Co Caro.lnk"))
$scDesktop.TargetPath = $exePath
$scDesktop.WorkingDirectory = $installDir
$scDesktop.IconLocation = $iconDest
$scDesktop.Description = "Co Caro (Gomoku 12x12)"
$scDesktop.Save()

$startMenuDir = Join-Path ([Environment]::GetFolderPath("Programs")) "Co Caro"
New-Item -ItemType Directory -Path $startMenuDir -Force | Out-Null

$scStart = $wsh.CreateShortcut((Join-Path $startMenuDir "Co Caro.lnk"))
$scStart.TargetPath = $exePath
$scStart.WorkingDirectory = $installDir
$scStart.IconLocation = $iconDest
$scStart.Description = "Co Caro (Gomoku 12x12)"
$scStart.Save()

$scUninst = $wsh.CreateShortcut((Join-Path $startMenuDir "Uninstall Co Caro.lnk"))
$scUninst.TargetPath = (Join-Path $installDir "uninstall.cmd")
$scUninst.WorkingDirectory = $installDir
$scUninst.IconLocation = $iconDest
$scUninst.Save()

$regPath = "HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CoCaro"
New-Item -Path $regPath -Force | Out-Null
Set-ItemProperty -Path $regPath -Name "DisplayName" -Value "Co Caro (Gomoku 12x12)"
Set-ItemProperty -Path $regPath -Name "DisplayVersion" -Value "1.0.0"
Set-ItemProperty -Path $regPath -Name "Publisher" -Value "Co Caro Contributors"
Set-ItemProperty -Path $regPath -Name "InstallLocation" -Value $installDir
Set-ItemProperty -Path $regPath -Name "DisplayIcon" -Value $iconDest
Set-ItemProperty -Path $regPath -Name "UninstallString" -Value "`"$(Join-Path $installDir 'uninstall.cmd')`""
Set-ItemProperty -Path $regPath -Name "NoModify" -Value 1 -Type DWord
Set-ItemProperty -Path $regPath -Name "NoRepair" -Value 1 -Type DWord

$res = [System.Windows.Forms.MessageBox]::Show(
    "Cai dat Co Caro hoan tat tai:`n$installDir`n`nBan co muon mo game ngay bay gio khong?",
    "Co Caro Setup",
    [System.Windows.Forms.MessageBoxButtons]::YesNo,
    [System.Windows.Forms.MessageBoxIcon]::Information
)

if ($res -eq [System.Windows.Forms.DialogResult]::Yes) {
    Start-Process -FilePath $exePath -WorkingDirectory $installDir
}
'@

Set-Content -Path (Join-Path $stageDir "install.ps1") -Value $installPs1 -Encoding UTF8

$rcContent = @'
101 ICON "logo.ico"
201 RCDATA "CoCaro_Files.zip"
202 RCDATA "install.ps1"
203 RCDATA "logo.ico"
'@
Set-Content -Path (Join-Path $stageDir "setup.rc") -Value $rcContent -Encoding ASCII

if (Test-Path $outputExe) {
    Remove-Item $outputExe -Force
}

Write-Host "Compiling native Win32 installer $outputExe ..."
$buildCmd = "call `"$vcvars64`" >nul && cd /d `"$stageDir`" && rc /nologo /fo setup.res setup.rc && cl /nologo /O2 /EHsc /MT /DUNICODE /D_UNICODE /Fo:`"$stageDir\setup_stub.obj`" `"$stubPath`" setup.res user32.lib shell32.lib /link /SUBSYSTEM:WINDOWS /OUT:`"$outputExe`""
cmd.exe /c $buildCmd
if ($LASTEXITCODE -ne 0) {
    throw "Failed to compile installer (exit code $LASTEXITCODE)"
}

if (-not (Test-Path $outputExe)) {
    throw "Failed to create $outputExe"
}

$sizeMB = [Math]::Round((Get-Item $outputExe).Length / 1MB, 2)
Write-Host "Created installer: $outputExe ($sizeMB MB)"
