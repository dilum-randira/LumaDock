#ifndef UNICODE
#define UNICODE
#endif
#define _WIN32_WINNT 0x0A00
#define WINVER 0x0A00
#define NTDDI_VERSION 0x0A00000C
#define _UNICODE
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <wchar.h>
#include <stdio.h>
#include <stdint.h>

#define MAX_TASKS 64
#define ID_FILES 100
#define ID_SETTINGS 101
#define ID_BROWSER 102
#define ID_TERMINAL 103
#define ID_TASKMGR 104
#define ID_CALC 105
#define ID_WIFI 110
#define ID_BT 111
#define ID_SOUND 112
#define ID_DISPLAY 113
#define ID_POWER 114
#define ID_DATE 115
#define ID_QUIT 119
#define ID_WINDOWS 200
typedef struct { HWND window; wchar_t title[128]; HICON icon; } Task;
static Task tasks[MAX_TASKS];
static int task_count, hot=-1, shown=0;
static HWND dock;
static HFONT font, small_font, title_font;
static int W=920,H=60,menu_open=0;
static RECT bounds[80];
static int count;
static COLORREF fg=RGB(232,239,250), muted=RGB(153,171,198);
static int scaled(int x){return MulDiv(x,GetDpiForWindow(dock),96);}
static void fill_round(HDC dc, RECT r, int radius, COLORREF color){
 HBRUSH b=CreateSolidBrush(color); HPEN p=CreatePen(PS_SOLID,1,color);
 HGDIOBJ ob=SelectObject(dc,b),op=SelectObject(dc,p);
 RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
 SelectObject(dc,ob);SelectObject(dc,op);DeleteObject(b);DeleteObject(p);
}
static void label(HDC dc,RECT r,const wchar_t *str,HFONT f,COLORREF c,UINT flags){
 HGDIOBJ old=SelectObject(dc,f);SetTextColor(dc,c);SetBkMode(dc,TRANSPARENT);
 DrawTextW(dc,str,-1,&r,flags|DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS|DT_NOPREFIX);
 SelectObject(dc,old);
}
static void line(HDC dc,int x,int y,int endx,int endy,COLORREF c){
 HPEN p=CreatePen(PS_SOLID,scaled(1),c);HGDIOBJ old=SelectObject(dc,p);
 MoveToEx(dc,x,y,NULL);LineTo(dc,endx,endy);SelectObject(dc,old);DeleteObject(p);
}
static BOOL CALLBACK collect(HWND w,LPARAM unused){
 (void)unused;
 if(w==dock||!IsWindowVisible(w)||GetWindow(w,GW_OWNER)||task_count>=MAX_TASKS)return TRUE;
 LONG_PTR ex=GetWindowLongPtrW(w,GWL_EXSTYLE);
 if((ex&WS_EX_TOOLWINDOW)&&!(ex&WS_EX_APPWINDOW))return TRUE;
 if(w==GetShellWindow())return TRUE;
 DWORD cloaked=0;if(SUCCEEDED(DwmGetWindowAttribute(w,DWMWA_CLOAKED,&cloaked,sizeof(cloaked)))&&cloaked)return TRUE;
 wchar_t name[128];if(!GetWindowTextW(w,name,128))return TRUE;
 Task *t=&tasks[task_count++];t->window=w;lstrcpynW(t->title,name,128);
 DWORD_PTR v=0;SendMessageTimeoutW(w,WM_GETICON,ICON_SMALL2,0,SMTO_ABORTIFHUNG|SMTO_BLOCK,35,&v);
 t->icon=(HICON)v;
 if(!t->icon)t->icon=(HICON)GetClassLongPtrW(w,GCLP_HICONSM);
 return TRUE;
}
static void refresh(void){task_count=0;EnumWindows(collect,0);}
static void open_uri(const wchar_t *uri){ShellExecuteW(NULL,L"open",uri,NULL,NULL,SW_SHOWNORMAL);}
static void launch(int id){
 switch(id){
 case ID_FILES:open_uri(L"explorer.exe");break;
 case ID_SETTINGS:open_uri(L"ms-settings:");break;
 case ID_BROWSER:open_uri(L"https://www.google.com");break;
 case ID_TERMINAL:open_uri(L"wt.exe");break;
 case ID_TASKMGR:open_uri(L"taskmgr.exe");break;
 case ID_CALC:open_uri(L"calc.exe");break;
 case ID_WIFI:open_uri(L"ms-settings:network-wifi");break;
 case ID_BT:open_uri(L"ms-settings:bluetooth");break;
 case ID_SOUND:open_uri(L"ms-settings:sound");break;
 case ID_DISPLAY:open_uri(L"ms-settings:display");break;
 case ID_POWER:open_uri(L"ms-settings:powersleep");break;
 case ID_DATE:open_uri(L"ms-settings:dateandtime");break;
 case ID_QUIT:DestroyWindow(dock);break;
 default:if(id>=ID_WINDOWS&&id<ID_WINDOWS+task_count){
 HWND w=tasks[id-ID_WINDOWS].window;if(IsWindow(w)){if(IsIconic(w))ShowWindow(w,SW_RESTORE);SetForegroundWindow(w);}
 }break;
 }
}
static void popup(int type,int x,int y){
 HMENU m=CreatePopupMenu();if(!m)return;
 if(type==0){
 AppendMenuW(m,MF_STRING,ID_FILES,L"File Explorer");AppendMenuW(m,MF_STRING,ID_BROWSER,L"Web browser");
 AppendMenuW(m,MF_STRING,ID_TERMINAL,L"Windows Terminal");AppendMenuW(m,MF_STRING,ID_CALC,L"Calculator");
 AppendMenuW(m,MF_SEPARATOR,0,NULL);AppendMenuW(m,MF_STRING,ID_SETTINGS,L"Settings");AppendMenuW(m,MF_STRING,ID_TASKMGR,L"Task Manager");
 }else if(type==1){
 for(int i=0;i<task_count;i++) AppendMenuW(m,MF_STRING,ID_WINDOWS+i,tasks[i].title);
 if(!task_count)AppendMenuW(m,MF_GRAYED,0,L"No open windows");
 }else{
 AppendMenuW(m,MF_STRING,ID_WIFI,L"Wi-Fi");AppendMenuW(m,MF_STRING,ID_BT,L"Bluetooth");
 AppendMenuW(m,MF_STRING,ID_SOUND,L"Sound and volume");AppendMenuW(m,MF_STRING,ID_DISPLAY,L"Display and brightness");
 AppendMenuW(m,MF_STRING,ID_POWER,L"Battery and power");AppendMenuW(m,MF_STRING,ID_DATE,L"Date and time");
 }
 AppendMenuW(m,MF_SEPARATOR,0,NULL);AppendMenuW(m,MF_STRING,ID_QUIT,L"Exit LumaDock");
 POINT p={x,y};ClientToScreen(dock,&p);SetForegroundWindow(dock);
 menu_open=1; UINT cmd=TrackPopupMenu(m,TPM_RETURNCMD|TPM_NONOTIFY|TPM_BOTTOMALIGN|TPM_LEFTALIGN,p.x,p.y,0,dock,NULL);
 menu_open=0; DestroyMenu(m);if(cmd)launch(cmd);PostMessageW(dock,WM_NULL,0,0);
}
static void draw(HDC dc){
 RECT cr={0,0,W,H};HBRUSH bg=CreateSolidBrush(RGB(13,20,34));FillRect(dc,&cr,bg);DeleteObject(bg);
 int p=scaled(7),h=H-p*2, gap=scaled(6), x=p, rad=scaled(18);
 RECT l={x,p,x+scaled(88),p+h};fill_round(dc,l,rad,hot==0?RGB(47,81,123):RGB(28,50,80));bounds[0]=l;
 RECT mark={l.left+scaled(9),l.top+scaled(10),l.left+scaled(32),l.bottom-scaled(10)};
 label(dc,mark,L"◈",title_font,RGB(111,207,255),DT_CENTER);
 RECT lr={mark.right+scaled(2),l.top,l.right-scaled(6),l.bottom};label(dc,lr,L"Apps",font,fg,DT_LEFT);
 x=l.right+gap;RECT sw={x,p,x+scaled(42),p+h};bounds[1]=sw;fill_round(dc,sw,rad,hot==1?RGB(52,67,93):RGB(29,39,57));label(dc,sw,L"▤",title_font,fg,DT_CENTER);
 x=sw.right+gap;
 int right=W-scaled(158);
 int room=right-x-gap;
 int tw=scaled(132);shown=room/tw;if(shown>task_count)shown=task_count;
 if(shown<0)shown=0;
 if(shown==0){
 RECT empty={x,p,right-gap,p+h};fill_round(dc,empty,rad,RGB(22,33,49));
 label(dc,empty,L"DESKTOP",small_font,muted,DT_CENTER);
 }
 HWND active=GetForegroundWindow();
 for(int i=0;i<shown;i++){
 RECT r={x,p,x+tw-gap,p+h};bounds[2+i]=r;
 COLORREF c=hot==i+2?RGB(45,63,88):(active==tasks[i].window?RGB(31,59,86):RGB(23,34,51));
 fill_round(dc,r,rad,c);
 int size=scaled(18),ix=r.left+scaled(8),iy=(H-size)/2;
 if(tasks[i].icon)DrawIconEx(dc,ix,iy,tasks[i].icon,size,size,0,NULL,DI_NORMAL);
 else {RECT ir={ix,iy,ix+size,iy+size};label(dc,ir,L"▣",font,muted,DT_CENTER);}
 RECT t={ix+size+scaled(7),r.top,r.right-scaled(7),r.bottom};label(dc,t,tasks[i].title,small_font,fg,DT_LEFT);
 if(active==tasks[i].window)line(dc,r.left+scaled(24),r.bottom-scaled(4),r.right-scaled(24),r.bottom-scaled(4),RGB(110,195,255));
 x+=tw;
 }
 RECT status={right,p,W-p,p+h};bounds[2+shown]=status;count=3+shown;
 fill_round(dc,status,rad,hot==2+shown?RGB(40,60,86):RGB(29,42,62));
 SYSTEMTIME now;GetLocalTime(&now);wchar_t time[32], sub[64];GetTimeFormatEx(LOCALE_NAME_USER_DEFAULT,TIME_NOSECONDS,&now,NULL,time,32);
 SYSTEM_POWER_STATUS power;if(GetSystemPowerStatus(&power)&&power.BatteryLifePercent<=100)swprintf(sub,64,L"%u%%  ·  Controls",power.BatteryLifePercent);else swprintf(sub,64,L"Quick controls");
 RECT a={status.left+scaled(10),status.top+scaled(2),status.right-scaled(8),status.top+h/2+scaled(3)};
 RECT b={a.left,status.top+h/2+scaled(1),a.right,status.bottom-scaled(2)};
 label(dc,a,time,font,fg,DT_CENTER);label(dc,b,sub,small_font,muted,DT_CENTER);
}
static void position(void){
 POINT pt;GetCursorPos(&pt);HMONITOR mon=MonitorFromPoint(pt,MONITOR_DEFAULTTONEAREST);MONITORINFO mi={.cbSize=sizeof(mi)};GetMonitorInfoW(mon,&mi);
 H=scaled(62);W=min(scaled(920),mi.rcWork.right-mi.rcWork.left-scaled(24));
 SetWindowPos(dock,HWND_TOPMOST,mi.rcWork.left+(mi.rcWork.right-mi.rcWork.left-W)/2,mi.rcWork.bottom-H-scaled(12),W,H,SWP_NOACTIVATE|SWP_SHOWWINDOW);
 SetWindowRgn(dock,CreateRoundRectRgn(0,0,W+1,H+1,scaled(26),scaled(26)),TRUE);
}
static int hit(int x,int y){POINT p={x,y};for(int i=0;i<count;i++)if(PtInRect(&bounds[i],p))return i;return -1;}
static LRESULT CALLBACK proc(HWND w,UINT msg,WPARAM wp,LPARAM lp){
 switch(msg){
 case WM_PAINT:{PAINTSTRUCT ps;HDC dc=BeginPaint(w,&ps);HDC mem=CreateCompatibleDC(dc);HBITMAP bm=CreateCompatibleBitmap(dc,W,H);HGDIOBJ old=SelectObject(mem,bm);
 draw(mem);BitBlt(dc,0,0,W,H,mem,0,0,SRCCOPY);SelectObject(mem,old);DeleteObject(bm);DeleteDC(mem);EndPaint(w,&ps);return 0;}
 case WM_ERASEBKGND:return 1;
 case WM_TIMER:if(!menu_open && hot<0){refresh();} InvalidateRect(w,NULL,FALSE);return 0;
 case WM_MOUSEMOVE:{int a=hit((short)LOWORD(lp),(short)HIWORD(lp));if(a!=hot){hot=a;InvalidateRect(w,NULL,FALSE);}TRACKMOUSEEVENT t={sizeof(t),TME_LEAVE,w,0};TrackMouseEvent(&t);return 0;}
 case WM_MOUSELEAVE:hot=-1;InvalidateRect(w,NULL,FALSE);return 0;
 case WM_LBUTTONUP:{int x=(short)LOWORD(lp),y=(short)HIWORD(lp),i=hit(x,y);
 if(i==0)popup(0,x,0);else if(i==1)popup(1,x,0);else if(i==2+shown)popup(2,x,0);else if(i>=2&&i<2+shown)launch(ID_WINDOWS+i-2);return 0;}
 case WM_RBUTTONUP:popup(2,(short)LOWORD(lp),0);return 0;
 case WM_DISPLAYCHANGE:position();return 0;
 case WM_SETTINGCHANGE:position();return 0;
 case WM_DPICHANGED:position();return 0;
 case WM_DESTROY:KillTimer(w,1);PostQuitMessage(0);return 0;
 default:return DefWindowProcW(w,msg,wp,lp);
 }
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE prev,PWSTR cmd,int show){
 (void)prev;(void)cmd;(void)show;
 HANDLE mutex=CreateMutexW(NULL,FALSE,L"Local\\LumaDock.SingleInstance");
 if(!mutex)return 1;if(GetLastError()==ERROR_ALREADY_EXISTS){CloseHandle(mutex);return 0;}
 SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
 WNDCLASSEXW wc={.cbSize=sizeof(wc)};wc.lpfnWndProc=proc;wc.hInstance=instance;wc.lpszClassName=L"LumaDockWindow";wc.hCursor=LoadCursorW(NULL,IDC_ARROW);wc.hIcon=LoadIconW(instance,MAKEINTRESOURCEW(1));
 if(!RegisterClassExW(&wc)){CloseHandle(mutex);return 1;}
 dock=CreateWindowExW(WS_EX_TOOLWINDOW|WS_EX_TOPMOST|WS_EX_NOACTIVATE,wc.lpszClassName,L"LumaDock",WS_POPUP,0,0,920,62,NULL,NULL,instance,NULL);
 if(!dock){CloseHandle(mutex);return 1;}
 font=CreateFontW(-scaled(14),0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
 small_font=CreateFontW(-scaled(12),0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
 title_font=CreateFontW(-scaled(23),0,0,0,FW_SEMIBOLD,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI Symbol");
 refresh();position();SetTimer(dock,1,1800,NULL);
 MSG msg;while(GetMessageW(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessageW(&msg);}
 DeleteObject(font);DeleteObject(small_font);DeleteObject(title_font);CloseHandle(mutex);return 0;
}
