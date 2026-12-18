// Copyright (C) 2026 Selbster
// SPDX-License-Identifier: GPL-3.0-only

#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0A00
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>
#include <stdio.h>
#include <string.h>

#include "letters.h"
#include "lifecycle.h"
#include <tlhelp32.h>

static HWND target;
static HHOOK hook;
#include <shellapi.h>
static wchar_t gameDir[32768], expected[32768];
static HANDLE launcher, runningGame;
static bool directGame;
static ULONGLONG launcherExit;
static DWORD gameId;
static bool exactGame(HANDLE p){
    wchar_t path[32768];
    DWORD n=32768;
    return QueryFullProcessImageNameW(p,0,path,&n) && !_wcsicmp(path,expected);
}
static HANDLE findGame(DWORD* id){
    HANDLE snap=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);
    if(snap==INVALID_HANDLE_VALUE) return NULL;
    HANDLE result=NULL;
    PROCESSENTRY32W e={};e.dwSize=sizeof(e);
    if(Process32FirstW(snap,&e)) do{
        if(_wcsicmp(e.szExeFile,L"CK2game.exe")) continue;
        HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,e.th32ProcessID);
        if(!p) continue;
        if(exactGame(p) && WaitForSingleObject(p,0)==WAIT_TIMEOUT){
            result=p; *id=e.th32ProcessID; break;
        }
        CloseHandle(p);
    }while(Process32NextW(snap,&e));
    CloseHandle(snap);
    return result;
}
static bool game(HWND w){
    DWORD id=0;
    GetWindowThreadProcessId(w,&id);
    return gameId && id==gameId && runningGame && WaitForSingleObject(runningGame,0)==WAIT_TIMEOUT;
}
static void error(const wchar_t* message){
    MessageBoxW(NULL,message,L"CK2 Cyrillic Fix 1.2",MB_ICONERROR|MB_OK);
}
static bool launch(){
    // The app is installed in <game directory>\CK2Cyr.
    DWORD n=GetModuleFileNameW(NULL,gameDir,32768);
    if(!n || n>=32768) return false;
    auto slash=wcsrchr(gameDir,L'\\');
    if(!slash)return false;
    *slash=0;
    slash=wcsrchr(gameDir,L'\\');
    if(!slash)return false;
    *slash=0;
    if(wcslen(gameDir)+20>=32768)return false;
    wcscpy(expected,gameDir);wcscat(expected,L"\\CK2game.exe");
    DWORD attrs=GetFileAttributesW(expected);
    if(attrs==INVALID_FILE_ATTRIBUTES || (attrs&FILE_ATTRIBUTE_DIRECTORY)){
        error(L"Install CK2Cyr inside the CK2 folder, alongside CK2game.exe (see README).");
        return false;
    }
    // Preserve the original Steam command line, including quoted paths and arguments.
    const wchar_t* raw=GetCommandLineW();
    if(*raw==L'"'){++raw;while(*raw && *raw!=L'"')++raw;if(*raw)++raw;}
    else while(*raw && *raw!=L' ' && *raw!=L'\t')++raw;
    while(*raw==L' ' || *raw==L'\t')++raw;
    if(!*raw){error(L"Launch from Steam using the Launch Options copied by Setup.cmd.");return false;}
    int argc=0;
    LPWSTR* args=CommandLineToArgvW(raw,&argc);
    if(!args || argc<1){if(args)LocalFree(args);return false;}
    // Resolve the original executable within the game directory.
    wchar_t exe[32768];
    if(!SetCurrentDirectoryW(gameDir)){LocalFree(args);return false;}
    DWORD length=GetFullPathNameW(args[0],32768,exe,NULL);
    LocalFree(args);
    size_t root=wcslen(gameDir);
    if(!length || length>=32768 || _wcsnicmp(exe,gameDir,root) || exe[root]!=L'\\'){
        error(L"Steam launch command must point to an executable inside the CK2 folder.");
        return false;
    }
    const wchar_t* base=wcsrchr(exe,L'\\');
    if(!base || !_wcsicmp(base+1,L"CK2Cyr.exe")){
        error(L"Invalid or recursive Steam launch option. Copy it again with Setup.cmd.");
        return false;
    }
    directGame=!_wcsicmp(exe,expected);
    size_t len=wcslen(raw)+1;
    auto cmd=(wchar_t*)HeapAlloc(GetProcessHeap(),0,len*sizeof(wchar_t));
    if(!cmd)return false;
    memcpy(cmd,raw,len*sizeof(wchar_t));
    STARTUPINFOW si={};si.cb=sizeof(si);PROCESS_INFORMATION pi={};
    BOOL ok=CreateProcessW(exe,cmd,NULL,NULL,FALSE,0,NULL,gameDir,&si,&pi);
    DWORD code=GetLastError();
    HeapFree(GetProcessHeap(),0,cmd);
    if(!ok){
        wchar_t msg[256];wsprintfW(msg,L"Unable to launch the original CK2 command. Windows error %lu.",code);
        error(msg);return false;
    }
    CloseHandle(pi.hThread);
    launcher=pi.hProcess;
    if(directGame){
        // Keep two independent handles so normal shutdown is straightforward.
        if(DuplicateHandle(GetCurrentProcess(),launcher,GetCurrentProcess(),&runningGame,0,FALSE,DUPLICATE_SAME_ACCESS)){
            gameId=pi.dwProcessId;
        }
    }
    return true;
}
static bool sendLetter(HWND w,wchar_t c){
    if(GetForegroundWindow()!=w) return false;
    char b;
    BOOL lost=FALSE;
    if(WideCharToMultiByte(1251,WC_NO_BEST_FIT_CHARS,&c,1,&b,1,NULL,&lost)!=1 || lost) return false;
    WORD code=(unsigned char)b;
    return PostMessageW(w,WM_CHAR,code,1)!=0;
}
static LRESULT CALLBACK filter(int n,WPARAM m,LPARAM data){
    if(n==HC_ACTION && (m==WM_KEYDOWN || m==WM_SYSKEYDOWN) && target && GetForegroundWindow()==target){
        const auto& k=*reinterpret_cast<const KBDLLHOOKSTRUCT*>(data);
        if(!(k.flags&LLKHF_INJECTED)){
            const auto down=[](int vk){return (GetAsyncKeyState(vk)&0x8000)!=0;};
            if(k.vkCode=='U' && down(VK_RMENU)){
                HKL hkl=GetKeyboardLayout(GetWindowThreadProcessId(target,NULL));
                unsigned code=altLetter(LOWORD((ULONG_PTR)hkl),k.vkCode,true,
                    down(VK_LMENU)||down(VK_RCONTROL)||down(VK_LWIN)||down(VK_RWIN),
                    down(VK_SHIFT),(GetKeyState(VK_CAPITAL)&1)!=0);
                if(code && PostMessageW(target,WM_CHAR,code,1)) return 1;
            }
        }
        if(m==WM_KEYDOWN && !(k.flags&LLKHF_INJECTED) && k.vkCode>=32 && k.vkCode<256 &&
           !((GetAsyncKeyState(VK_CONTROL)|GetAsyncKeyState(VK_MENU)|
              GetAsyncKeyState(VK_LWIN)|GetAsyncKeyState(VK_RWIN))&0x8000)){
            BYTE keys[256]={};
            keys[VK_SHIFT]=(GetAsyncKeyState(VK_SHIFT)&0x8000)?128:0;
            keys[VK_CAPITAL]=GetKeyState(VK_CAPITAL)&1;
            wchar_t s[8]={};
            HKL layout=GetKeyboardLayout(GetWindowThreadProcessId(target,NULL));
            if(ToUnicodeEx(k.vkCode,k.scanCode,keys,s,8,4,layout)==1 &&
               s[0]>=0x400 && s[0]<=0x4ff && sendLetter(target,s[0])) return 1;
        }
    }
    return CallNextHookEx(NULL,n,m,data);
}
static void stop(){
    target=NULL;
    if(hook){UnhookWindowsHookEx(hook);hook=NULL;}
}
static NOTIFYICONDATAW tray={};
static bool failed;
static HWINEVENTHOOK events;
static HWND app;
static UINT restart;
static void update(){
    tray.hIcon=LoadIconW(GetModuleHandleW(NULL),MAKEINTRESOURCEW(101));
    lstrcpyW(tray.szTip,failed?L"CK2Cyr 1.2: hook error":target?L"CK2Cyr 1.2: ON":L"CK2Cyr 1.2: waiting for CK2");
    Shell_NotifyIconW(NIM_MODIFY,&tray);
}
static void check(){
    if(!launcher)return;
    if(!runningGame) runningGame=findGame(&gameId);
    bool alive=runningGame && WaitForSingleObject(runningGame,0)==WAIT_TIMEOUT;
    bool launchAlive=WaitForSingleObject(launcher,0)==WAIT_TIMEOUT;
    ULONGLONG now=GetTickCount64();
    if(!launchAlive && !launcherExit) launcherExit=now;
    if(sessionDone(runningGame!=NULL,alive,launchAlive,launcherExit && now-launcherExit>=30000,directGame)){
        DestroyWindow(app);return;
    }
    HWND w=GetForegroundWindow();
    if(target && w==target) return;
    if(target || failed){ stop(); failed=false; update(); }
    if(!w || !game(w)) return;
    target=w;
    hook=SetWindowsHookExW(WH_KEYBOARD_LL,filter,GetModuleHandleW(NULL),0);
    if(!hook){target=NULL;failed=true;}
    update();
}
static void CALLBACK changed(HWINEVENTHOOK,DWORD,HWND,LONG,LONG,DWORD,DWORD){
    if(app) PostMessageW(app,WM_APP+2,0,0);
}
static LRESULT CALLBACK window(HWND h,UINT m,WPARAM a,LPARAM b){
    if(restart && m==restart){Shell_NotifyIconW(NIM_ADD,&tray);return 0;}
    switch(m){
    case WM_APP+2:
    case WM_TIMER: check();return 0;
    case WM_APP+1:
        if(b==WM_RBUTTONUP || b==WM_LBUTTONUP){
            HMENU menu=CreatePopupMenu();
            AppendMenuW(menu,MF_STRING,2,L"Exit");
            POINT p;GetCursorPos(&p);SetForegroundWindow(h);
            int cmd=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,p.x,p.y,0,h,NULL);
            DestroyMenu(menu);
            if(cmd)SendMessageW(h,WM_COMMAND,cmd,0);
        }
        return 0;
    case WM_COMMAND:
        if(a==2) DestroyWindow(h);
        return 0;
    case WM_CLOSE: DestroyWindow(h);return 0;
    case WM_DESTROY:
        app=NULL;
        KillTimer(h,1);
        if(events)UnhookWinEvent(events);
        stop();Shell_NotifyIconW(NIM_DELETE,&tray);
        if(runningGame){CloseHandle(runningGame);runningGame=NULL;}
        if(launcher){CloseHandle(launcher);launcher=NULL;}
        PostQuitMessage(0);return 0;
    }
    return DefWindowProcW(h,m,a,b);
}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR,int){
    HANDLE lock=CreateMutexW(NULL,FALSE,L"Local\\CK2CyrTrayV1");
    if(!lock || GetLastError()==ERROR_ALREADY_EXISTS){
        MessageBoxW(NULL,L"CK2Cyr is already running or unavailable. Check the tray. Close older versions first.",L"CK2Cyr 1.2",MB_OK);
        return 1;
    }
    restart=RegisterWindowMessageW(L"TaskbarCreated");
    WNDCLASSW cls={};cls.lpfnWndProc=window;cls.hInstance=instance;cls.lpszClassName=L"CK2CyrTray1";
    if(!RegisterClassW(&cls))return 2;
    HWND h=CreateWindowW(cls.lpszClassName,L"CK2Cyr",0,0,0,0,0,NULL,NULL,instance,NULL);
    if(!h)return 3;
    tray.cbSize=sizeof(tray);tray.hWnd=h;tray.uID=1;tray.uFlags=NIF_ICON|NIF_MESSAGE|NIF_TIP;
    tray.uCallbackMessage=WM_APP+1;tray.hIcon=LoadIconW(NULL,MAKEINTRESOURCEW(32512));
    app=h;
    events=SetWinEventHook(EVENT_SYSTEM_FOREGROUND,EVENT_SYSTEM_FOREGROUND,NULL,changed,0,0,WINEVENT_OUTOFCONTEXT);
    if(!SetTimer(h,1,500,NULL)){DestroyWindow(h);return 4;}
    if(!Shell_NotifyIconW(NIM_ADD,&tray)){
        for(int i=0;i<20;i++){Sleep(500);if(Shell_NotifyIconW(NIM_ADD,&tray))break;
            if(i==19){DestroyWindow(h);return 5;}}
    }
    if(!launch()){DestroyWindow(h);return 6;}
    update();check();
    MSG msg;
    while(GetMessageW(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
    return 0;
}
