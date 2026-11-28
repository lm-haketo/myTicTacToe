#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shellapi.h>

#include <cwchar>
#include <string>

#define IDI_APP_ICON 101
#define IDR_PAYLOAD_ZIP 201
#define IDR_INSTALL_SCRIPT 202
#define IDR_ICON_RAW 203

namespace {

bool isSilentMode() {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return false;

    bool silent = false;
    for (int i = 1; i < argc; ++i) {
        if (_wcsicmp(argv[i], L"/S") == 0 ||
            _wcsicmp(argv[i], L"-s") == 0 ||
            _wcsicmp(argv[i], L"--silent") == 0 ||
            _wcsicmp(argv[i], L"/quiet") == 0 ||
            _wcsicmp(argv[i], L"/q") == 0) {
            silent = true;
            break;
        }
    }
    LocalFree(argv);
    return silent;
}

bool extractResourceToFile(int resourceId, const std::wstring& outPath) {
    HRSRC res = FindResourceW(nullptr, MAKEINTRESOURCEW(resourceId), RT_RCDATA);
    if (!res) return false;

    HGLOBAL resData = LoadResource(nullptr, res);
    if (!resData) return false;

    DWORD resSize = SizeofResource(nullptr, res);
    const void* rawPtr = LockResource(resData);
    if (!rawPtr || resSize == 0) return false;

    HANDLE file = CreateFileW(outPath.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                              FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;

    DWORD totalWritten = 0;
    const BYTE* bytes = static_cast<const BYTE*>(rawPtr);
    bool ok = true;
    while (totalWritten < resSize) {
        DWORD chunk = 0;
        if (!WriteFile(file, bytes + totalWritten, resSize - totalWritten, &chunk, nullptr)) {
            ok = false;
            break;
        }
        totalWritten += chunk;
    }

    CloseHandle(file);
    return ok && totalWritten == resSize;
}

void cleanupDirectory(const std::wstring& dir) {
    DeleteFileW((dir + L"\\CoCaro_Files.zip").c_str());
    DeleteFileW((dir + L"\\install.ps1").c_str());
    DeleteFileW((dir + L"\\logo.ico").c_str());
    RemoveDirectoryW(dir.c_str());
}

}  // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    const bool silent = isSilentMode();

    if (!silent) {
        int choice = MessageBoxW(
            nullptr,
            L"Ban co muon cai dat Co Caro (Gomoku 12x12) vao may tinh khong?",
            L"Co Caro Setup",
            MB_YESNO | MB_ICONQUESTION);
        if (choice != IDYES) {
            return 0;
        }
    }

    wchar_t tempBuf[MAX_PATH] = {};
    DWORD tempLen = GetTempPathW(MAX_PATH, tempBuf);
    if (tempLen == 0 || tempLen >= MAX_PATH) {
        if (!silent) {
            MessageBoxW(nullptr, L"Khong the xac dinh thu muc tam (TEMP).", L"Co Caro Setup",
                        MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    std::wstring tempDir = std::wstring(tempBuf) + L"CoCaro_Setup_" +
                           std::to_wstring(GetCurrentProcessId());
    if (!CreateDirectoryW(tempDir.c_str(), nullptr) && GetLastError() != ERROR_ALREADY_EXISTS) {
        if (!silent) {
            MessageBoxW(nullptr, L"Khong the tao thu muc tam de giai nen.", L"Co Caro Setup",
                        MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    std::wstring zipPath = tempDir + L"\\CoCaro_Files.zip";
    std::wstring scriptPath = tempDir + L"\\install.ps1";
    std::wstring iconPath = tempDir + L"\\logo.ico";

    if (!extractResourceToFile(IDR_PAYLOAD_ZIP, zipPath) ||
        !extractResourceToFile(IDR_INSTALL_SCRIPT, scriptPath) ||
        !extractResourceToFile(IDR_ICON_RAW, iconPath)) {
        cleanupDirectory(tempDir);
        if (!silent) {
            MessageBoxW(nullptr, L"Giai nen du lieu cai dat that bai.", L"Co Caro Setup",
                        MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    std::wstring cmdLine =
        L"powershell.exe -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File \"" +
        scriptPath + L"\"";
    if (silent) {
        cmdLine += L" -Silent";
    }

    STARTUPINFOW si = {};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi = {};

    if (!CreateProcessW(nullptr, &cmdLine[0], nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr,
                        tempDir.c_str(), &si, &pi)) {
        cleanupDirectory(tempDir);
        if (!silent) {
            MessageBoxW(nullptr, L"Khong the khoi chay trinh cai dat PowerShell.", L"Co Caro Setup",
                        MB_OK | MB_ICONERROR);
        }
        return 1;
    }

    WaitForSingleObject(pi.hProcess, INFINITE);

    DWORD exitCode = 1;
    GetExitCodeProcess(pi.hProcess, &exitCode);
    CloseHandle(pi.hThread);
    CloseHandle(pi.hProcess);

    cleanupDirectory(tempDir);

    if (exitCode != 0 && !silent) {
        MessageBoxW(nullptr, L"Qua trinh cai dat gap loi. Vui long thu lai.", L"Co Caro Setup",
                    MB_OK | MB_ICONERROR);
    }
    return static_cast<int>(exitCode);
}
