#Requires -Version 5.1
param(
    [string]$ReleaseDir = "",
    [string]$OutputExe = "",
    [string]$PortableZip = "",
    [string]$Version = "1.0.0"
)

$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem

$repoRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
if ([string]::IsNullOrWhiteSpace($ReleaseDir)) {
    $ReleaseDir = Join-Path $repoRoot "x64\Release"
} else {
    $ReleaseDir = [System.IO.Path]::GetFullPath($ReleaseDir)
}

if ([string]::IsNullOrWhiteSpace($OutputExe)) {
    $OutputExe = Join-Path $repoRoot "installer\CoCaro_Setup.exe"
} else {
    $OutputExe = [System.IO.Path]::GetFullPath($OutputExe)
}

$outputExeDir = Split-Path -Parent $OutputExe
if (-not (Test-Path $outputExeDir)) {
    New-Item -ItemType Directory -Path $outputExeDir -Force | Out-Null
}

$iconPath = Join-Path $repoRoot "co_caro\resources\logo.ico"
$stubPath = Join-Path $repoRoot "installer\setup_stub.cpp"
$stageDir = Join-Path $repoRoot "build\installer_stage"
$vswhere = "C:\Program Files (x86)\Microsoft Visual Studio\Installer\vswhere.exe"

$requiredFiles = @(
    (Join-Path $ReleaseDir "co_caro.exe"),
    (Join-Path $ReleaseDir "sfml-graphics-2.dll"),
    (Join-Path $ReleaseDir "sfml-window-2.dll"),
    (Join-Path $ReleaseDir "sfml-audio-2.dll"),
    (Join-Path $ReleaseDir "sfml-system-2.dll"),
    (Join-Path $ReleaseDir "openal32.dll"),
    (Join-Path $ReleaseDir "assets\logo.png"),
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
$vsInstallPath = (& $vswhere -latest -products * -property installationPath | Select-Object -First 1)
if (-not $vsInstallPath) {
    throw "Could not locate Visual Studio installation via vswhere.exe"
}
$vsInstallPath = $vsInstallPath.Trim()
$vcvars64 = Join-Path $vsInstallPath "VC\Auxiliary\Build\vcvars64.bat"
if (-not (Test-Path $vcvars64)) {
    throw "vcvars64.bat not found at $vcvars64"
}

if (Test-Path $stageDir) {
    Remove-Item $stageDir -Recurse -Force
}
New-Item -ItemType Directory -Path $stageDir -Force | Out-Null

$zipPath = Join-Path $stageDir "CoCaro_Files.zip"
Write-Host "Compressing $ReleaseDir\* to $zipPath ..."
if (Test-Path $zipPath) {
    Remove-Item $zipPath -Force
}
[System.IO.Compression.ZipFile]::CreateFromDirectory(
    $ReleaseDir,
    $zipPath,
    [System.IO.Compression.CompressionLevel]::Optimal,
    $false
)

Copy-Item -Path $iconPath -Destination (Join-Path $stageDir "logo.ico") -Force

$installPs1 = @'
param(
    [switch]$Silent
)

$ErrorActionPreference = "Stop"
Add-Type -AssemblyName System.IO.Compression
Add-Type -AssemblyName System.IO.Compression.FileSystem
if (-not $Silent) {
    Add-Type -AssemblyName System.Windows.Forms
}

$logFile = Join-Path $env:TEMP "CoCaro_Setup_error.log"
if (Test-Path $logFile) {
    Remove-Item $logFile -Force -ErrorAction SilentlyContinue
}

try {
    $installDir = Join-Path $env:LOCALAPPDATA "Programs\CoCaro"
    $stageDir = $PSScriptRoot
    $zipFile = Join-Path $stageDir "CoCaro_Files.zip"
    $iconSrc = Join-Path $stageDir "logo.ico"

    if (-not (Test-Path $zipFile)) {
        if (-not $Silent) {
            [System.Windows.Forms.MessageBox]::Show("Khong tim thay goi du lieu cai dat (CoCaro_Files.zip).", "Co Caro Setup", "OK", "Error") | Out-Null
        }
        throw "CoCaro_Files.zip not found at $zipFile"
    }

    if (-not (Test-Path $installDir)) {
        New-Item -ItemType Directory -Path $installDir -Force | Out-Null
    }

    Add-Type -AssemblyName System.IO.Compression
    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $archive = [System.IO.Compression.ZipFile]::OpenRead($zipFile)
    try {
        foreach ($entry in $archive.Entries) {
            $destPath = [System.IO.Path]::GetFullPath((Join-Path $installDir $entry.FullName))
            if ([string]::IsNullOrEmpty($entry.Name)) {
                if (-not (Test-Path $destPath)) {
                    New-Item -ItemType Directory -Path $destPath -Force | Out-Null
                }
            } else {
                $parentDir = Split-Path -Parent $destPath
                if (-not (Test-Path $parentDir)) {
                    New-Item -ItemType Directory -Path $parentDir -Force | Out-Null
                }
                [System.IO.Compression.ZipFileExtensions]::ExtractToFile($entry, $destPath, $true)
            }
        }
    } finally {
        $archive.Dispose()
    }
    Copy-Item -Path $iconSrc -Destination (Join-Path $installDir "logo.ico") -Force

    $exePath = Join-Path $installDir "co_caro.exe"
    $iconDest = Join-Path $installDir "logo.ico"

    $uninstallLines = @(
        'param([switch]$Silent)',
        '$ErrorActionPreference = "SilentlyContinue"',
        'if (-not $Silent) { Add-Type -AssemblyName System.Windows.Forms }',
        '$installDir = $PSScriptRoot',
        '$desktopShortcut = Join-Path ([Environment]::GetFolderPath("Desktop")) "Co Caro.lnk"',
        '$startMenuDir = Join-Path ([Environment]::GetFolderPath("Programs")) "Co Caro"',
        'if (Test-Path $desktopShortcut) { Remove-Item $desktopShortcut -Force }',
        'if (Test-Path $startMenuDir) { Remove-Item $startMenuDir -Recurse -Force }',
        'Remove-Item "HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CoCaro" -Recurse -Force',
        'Start-Process -FilePath "cmd.exe" -ArgumentList "/c timeout /t 2 /nobreak >nul & rmdir /s /q `"$installDir`"" -WindowStyle Hidden',
        'if (-not $Silent) { [System.Windows.Forms.MessageBox]::Show("Da go cai dat Co Caro thanh cong.", "Co Caro Uninstall", "OK", "Information") | Out-Null }'
    )
    Set-Content -Path (Join-Path $installDir "uninstall.ps1") -Value ($uninstallLines -join "`r`n") -Encoding UTF8
    Set-Content -Path (Join-Path $installDir "uninstall.cmd") -Value "@echo off`r`npowershell -NoProfile -ExecutionPolicy Bypass -File `"%~dp0uninstall.ps1`" %*`r`n" -Encoding ASCII

    try {
        $wsh = New-Object -ComObject WScript.Shell

        $desktopPath = [Environment]::GetFolderPath("Desktop")
        if (-not [string]::IsNullOrWhiteSpace($desktopPath)) {
            if (-not (Test-Path $desktopPath)) { New-Item -ItemType Directory -Path $desktopPath -Force | Out-Null }
            $scDesktop = $wsh.CreateShortcut((Join-Path $desktopPath "Co Caro.lnk"))
            $scDesktop.TargetPath = $exePath
            $scDesktop.WorkingDirectory = $installDir
            $scDesktop.IconLocation = $iconDest
            $scDesktop.Description = "Co Caro (Gomoku 12x12)"
            $scDesktop.Save()
        }

        $programsPath = [Environment]::GetFolderPath("Programs")
        if (-not [string]::IsNullOrWhiteSpace($programsPath)) {
            $startMenuDir = Join-Path $programsPath "Co Caro"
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
        }
    } catch {
        $_ | Out-String | Add-Content -Path $logFile -Encoding UTF8
    }

    $regPath = "HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CoCaro"
    New-Item -Path $regPath -Force | Out-Null
    Set-ItemProperty -Path $regPath -Name "DisplayName" -Value "Co Caro (Gomoku 12x12)"
    Set-ItemProperty -Path $regPath -Name "DisplayVersion" -Value "__APP_VERSION__"
    Set-ItemProperty -Path $regPath -Name "Publisher" -Value "haketo"
    Set-ItemProperty -Path $regPath -Name "InstallLocation" -Value $installDir
    Set-ItemProperty -Path $regPath -Name "DisplayIcon" -Value $iconDest
    Set-ItemProperty -Path $regPath -Name "UninstallString" -Value "`"$(Join-Path $installDir 'uninstall.cmd')`""
    Set-ItemProperty -Path $regPath -Name "QuietUninstallString" -Value "`"$(Join-Path $installDir 'uninstall.cmd')`" -Silent"
    Set-ItemProperty -Path $regPath -Name "NoModify" -Value 1 -Type DWord
    Set-ItemProperty -Path $regPath -Name "NoRepair" -Value 1 -Type DWord

    if (-not $Silent) {
        $res = [System.Windows.Forms.MessageBox]::Show(
            "Cai dat Co Caro hoan tat tai:`n$installDir`n`nBan co muon mo game ngay bay gio khong?",
            "Co Caro Setup",
            [System.Windows.Forms.MessageBoxButtons]::YesNo,
            [System.Windows.Forms.MessageBoxIcon]::Information
        )

        if ($res -eq [System.Windows.Forms.DialogResult]::Yes) {
            Start-Process -FilePath $exePath -WorkingDirectory $installDir
        }
    }
} catch {
    $_ | Out-String | Set-Content -Path $logFile -Encoding UTF8
    exit 1
}
'@

$installPs1 = $installPs1.Replace("__APP_VERSION__", $Version)
Set-Content -Path (Join-Path $stageDir "install.ps1") -Value $installPs1 -Encoding UTF8

$verParts = @($Version.Split('.') | ForEach-Object { [int]$_ })
while ($verParts.Count -lt 4) { $verParts += 0 }
$rcVerComma = "$($verParts[0]),$($verParts[1]),$($verParts[2]),$($verParts[3])"

$rcContent = @"
#include <windows.h>

101 ICON "logo.ico"
201 RCDATA "CoCaro_Files.zip"
202 RCDATA "install.ps1"
203 RCDATA "logo.ico"

VS_VERSION_INFO VERSIONINFO
 FILEVERSION $rcVerComma
 PRODUCTVERSION $rcVerComma
 FILEFLAGSMASK 0x3fL
 FILEFLAGS 0x0L
 FILEOS VOS_NT_WINDOWS32
 FILETYPE VFT_APP
 FILESUBTYPE 0x0L
BEGIN
    BLOCK "StringFileInfo"
    BEGIN
        BLOCK "040904b0"
        BEGIN
            VALUE "CompanyName", "haketo"
            VALUE "FileDescription", "Co Caro (Gomoku 12x12) Windows Installer"
            VALUE "FileVersion", "$Version"
            VALUE "InternalName", "CoCaro_Setup"
            VALUE "OriginalFilename", "CoCaro_Setup.exe"
            VALUE "ProductName", "Co Caro (Gomoku 12x12)"
            VALUE "ProductVersion", "$Version"
        END
    END
    BLOCK "VarFileInfo"
    BEGIN
        VALUE "Translation", 0x409, 1200
    END
END
"@
Set-Content -Path (Join-Path $stageDir "setup.rc") -Value $rcContent -Encoding ASCII

if (Test-Path $OutputExe) {
    Remove-Item $OutputExe -Force
}

Write-Host "Compiling native Win32 installer $OutputExe ..."
$buildCmd = "call `"$vcvars64`" >nul && cd /d `"$stageDir`" && rc /nologo /fo setup.res setup.rc && cl /nologo /O2 /EHsc /MT /DUNICODE /D_UNICODE /Fo:`"$stageDir\setup_stub.obj`" `"$stubPath`" setup.res user32.lib shell32.lib /link /SUBSYSTEM:WINDOWS /OUT:`"$OutputExe`""
cmd.exe /c $buildCmd
if ($LASTEXITCODE -ne 0) {
    throw "Failed to compile installer (exit code $LASTEXITCODE)"
}

if (-not (Test-Path $OutputExe)) {
    throw "Failed to create $OutputExe"
}

$sizeMB = [Math]::Round((Get-Item $OutputExe).Length / 1MB, 2)
Write-Host "Created installer: $OutputExe ($sizeMB MB)"

if (-not [string]::IsNullOrWhiteSpace($PortableZip)) {
    $PortableZip = [System.IO.Path]::GetFullPath($PortableZip)
    $portableOutDir = Split-Path -Parent $PortableZip
    if (-not (Test-Path $portableOutDir)) {
        New-Item -ItemType Directory -Path $portableOutDir -Force | Out-Null
    }

    $portableRoot = Join-Path $stageDir "portable\CoCaro"
    New-Item -ItemType Directory -Path $portableRoot -Force | Out-Null
    Copy-Item -Path (Join-Path $ReleaseDir "*") -Destination $portableRoot -Recurse -Force

    foreach ($extraDoc in @("LICENSE", "README.md")) {
        $srcDoc = Join-Path $repoRoot $extraDoc
        $dstDoc = Join-Path $portableRoot $extraDoc
        if ((Test-Path $srcDoc) -and (-not (Test-Path $dstDoc))) {
            Copy-Item -Path $srcDoc -Destination $dstDoc -Force
        }
    }

    if (Test-Path $PortableZip) {
        Remove-Item $PortableZip -Force
    }
    Write-Host "Creating portable zip $PortableZip ..."
    [System.IO.Compression.ZipFile]::CreateFromDirectory(
        $portableRoot,
        $PortableZip,
        [System.IO.Compression.CompressionLevel]::Optimal,
        $true
    )

    $zipSizeMB = [Math]::Round((Get-Item $PortableZip).Length / 1MB, 2)
    Write-Host "Created portable package: $PortableZip ($zipSizeMB MB)"

    $checksumPath = Join-Path $portableOutDir "SHA256SUMS.txt"
    $hashLines = @(
        "$((Get-FileHash -Path $OutputExe -Algorithm SHA256).Hash.ToLowerInvariant())  $(Split-Path -Leaf $OutputExe)",
        "$((Get-FileHash -Path $PortableZip -Algorithm SHA256).Hash.ToLowerInvariant())  $(Split-Path -Leaf $PortableZip)"
    )
    Set-Content -Path $checksumPath -Value ($hashLines -join "`r`n") -Encoding ASCII
    Write-Host "Created checksums: $checksumPath"
}
