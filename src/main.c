/* win10_midbar - a centered, docked taskbar for Windows 10. One source, built twice (..\build.bat):
     clang -DMIDBAR_HOOK -shared main.c -> hook.dll, the part that runs inside explorer.exe
     clang main.c                       -> win10_midbar.exe, which embeds hook.dll and loads it into explorer
   No Windows SDK is needed: the few Win32 declarations used are below. */

/* ================================================================== Win32 declarations */
typedef int BOOL;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned short WCHAR;
typedef void *HANDLE, *HWND, *HINSTANCE, *HMODULE, *HHOOK, *HRGN, *HDC;
typedef unsigned long long WPARAM;
typedef long long LPARAM, LRESULT, LONG_PTR;
typedef LRESULT (*WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef LRESULT (*HOOKPROC)(int, WPARAM, LPARAM);
typedef DWORD (*THREADPROC)(void *);
typedef struct { int left, top, right, bottom; } RECT;
typedef struct { int x, y; } POINT;
typedef struct { HWND hwnd, after; int x, y, cx, cy; UINT flags; } WINDOWPOS;
typedef struct { DWORD cbSize; RECT rcMonitor, rcWork; DWORD dwFlags; } MONITORINFO;
typedef struct { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore, fIncUpdate; unsigned char reserved[32]; } PAINTSTRUCT;

#define DECL __declspec(dllimport)
/* user32 */
DECL HWND    FindWindowW(const WCHAR *, const WCHAR *);
DECL HWND    FindWindowExW(HWND, HWND, const WCHAR *, const WCHAR *);
DECL DWORD   GetWindowThreadProcessId(HWND, DWORD *);
DECL HHOOK   SetWindowsHookExW(int, HOOKPROC, HINSTANCE, DWORD);
DECL BOOL    UnhookWindowsHookEx(HHOOK);
DECL LRESULT CallNextHookEx(HHOOK, int, WPARAM, LPARAM);
DECL BOOL    PostMessageW(HWND, UINT, WPARAM, LPARAM);
DECL LRESULT SendMessageW(HWND, UINT, WPARAM, LPARAM);
DECL BOOL    SystemParametersInfoW(UINT, UINT, void *, UINT);
DECL LRESULT SendMessageTimeoutW(HWND, UINT, WPARAM, LPARAM, UINT, UINT, unsigned long long *);
DECL UINT    RegisterWindowMessageW(const WCHAR *);
DECL BOOL    GetWindowRect(HWND, RECT *);
DECL BOOL    GetClientRect(HWND, RECT *);
DECL int     MapWindowPoints(HWND, HWND, POINT *, UINT);
DECL BOOL    SetWindowPos(HWND, HWND, int, int, int, int, UINT);
DECL int     SetWindowRgn(HWND, HRGN, BOOL);
DECL int     GetWindowRgn(HWND, HRGN);
DECL HWND    GetWindow(HWND, UINT);
DECL int     GetClassNameW(HWND, WCHAR *, int);
DECL UINT    GetDpiForWindow(HWND);
DECL UINT    GetDpiForSystem(void);
DECL LONG_PTR SetWindowLongPtrW(HWND, int, LONG_PTR);
DECL LONG_PTR GetWindowLongPtrW(HWND, int);
DECL BOOL    InvalidateRect(HWND, const RECT *, BOOL);
DECL LRESULT CallWindowProcW(WNDPROC, HWND, UINT, WPARAM, LPARAM);
DECL LRESULT DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
DECL HWND    GetForegroundWindow(void);
DECL BOOL    IsZoomed(HWND);
DECL BOOL    SetPropW(HWND, const WCHAR *, HANDLE);
DECL HANDLE  GetPropW(HWND, const WCHAR *);
DECL HDC     BeginPaint(HWND, PAINTSTRUCT *);
DECL BOOL    EndPaint(HWND, const PAINTSTRUCT *);
DECL HANDLE  SetWinEventHook(DWORD, DWORD, HMODULE, void *, DWORD, DWORD, DWORD);
DECL BOOL    UnhookWinEvent(HANDLE);
DECL HANDLE  MonitorFromWindow(HWND, DWORD);
DECL HANDLE  MonitorFromPoint(POINT, DWORD);
DECL BOOL    GetMonitorInfoW(HANDLE, MONITORINFO *);
DECL unsigned long long SetTimer(HWND, unsigned long long, UINT, void *);
DECL BOOL    KillTimer(HWND, unsigned long long);
DECL BOOL    RegisterShellHookWindow(HWND);
DECL BOOL    DeregisterShellHookWindow(HWND);
DECL BOOL    PeekMessageW(void *, HWND, UINT, UINT, UINT);
DECL BOOL    GetMessageW(void *, HWND, UINT, UINT);
DECL BOOL    PostThreadMessageW(DWORD, UINT, WPARAM, LPARAM);
DECL int     wsprintfA(char *, const char *, ...);
/* gdi32 */
DECL HRGN    CreateRectRgn(int, int, int, int);
DECL int     CombineRgn(HRGN, HRGN, HRGN, int);
DECL DWORD   SetLayout(HDC, DWORD);
DECL HDC     CreateCompatibleDC(HDC);
DECL HANDLE  CreateDIBSection(HDC, const void *, UINT, void **, HANDLE, DWORD);
DECL HANDLE  SelectObject(HDC, HANDLE);
DECL BOOL    BitBlt(HDC, int, int, int, int, HDC, int, int, DWORD);
DECL BOOL    DeleteDC(HDC);
DECL BOOL    DeleteObject(HANDLE);
DECL BOOL    GdiFlush(void);
DECL int     IntersectClipRect(HDC, int, int, int, int);
/* oleacc / oleaut32 */
DECL long    AccessibleObjectFromWindow(HWND, DWORD, const void *, void **);
DECL long    AccessibleChildren(void *, long, long, void *, long *);
DECL void    SysFreeString(WCHAR *);
DECL long    VariantClear(void *);
/* ole32 */
DECL long    CoInitializeEx(void *, DWORD);
DECL void    CoUninitialize(void);
/* advapi32 */
DECL long    RegSetKeyValueW(HANDLE, const WCHAR *, const WCHAR *, DWORD, const void *, DWORD);
DECL long    RegGetValueW(HANDLE, const WCHAR *, const WCHAR *, DWORD, DWORD *, void *, DWORD *);
DECL long    RegDeleteKeyValueW(HANDLE, const WCHAR *, const WCHAR *);
/* kernel32 */
DECL HMODULE LoadLibraryW(const WCHAR *);
DECL HMODULE GetModuleHandleW(const WCHAR *);
DECL BOOL    VirtualProtect(void *, unsigned long long, DWORD, DWORD *);
DECL void   *GetProcAddress(HMODULE, const char *);
DECL DWORD   GetModuleFileNameW(HMODULE, WCHAR *, DWORD);
DECL DWORD   GetCurrentThreadId(void);
DECL DWORD   GetCurrentProcessId(void);
DECL HANDLE  CreateThread(void *, unsigned long long, THREADPROC, void *, DWORD, DWORD *);
DECL BOOL    CloseHandle(HANDLE);
DECL void    FreeLibraryAndExitThread(HMODULE, DWORD);
DECL void    Sleep(DWORD);
DECL int     MulDiv(int, int, int);
DECL DWORD   GetTickCount(void);
DECL HANDLE  OpenProcess(DWORD, BOOL, DWORD);
DECL BOOL    QueryFullProcessImageNameW(HANDLE, DWORD, WCHAR *, DWORD *);
DECL BOOL    TerminateProcess(HANDLE, UINT);
DECL DWORD   WaitForSingleObject(HANDLE, DWORD);
DECL BOOL    CreateProcessW(const WCHAR *, WCHAR *, void *, void *, BOOL, DWORD, void *, const WCHAR *, void *, void *);
DECL DWORD   GetLastError(void);
DECL WCHAR  *GetCommandLineW(void);
DECL BOOL    AttachConsole(DWORD);
DECL HANDLE  CreateFileW(const WCHAR *, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
DECL BOOL    WriteFile(HANDLE, const void *, DWORD, DWORD *, void *);
DECL DWORD   GetEnvironmentVariableW(const WCHAR *, WCHAR *, DWORD);
DECL BOOL    CreateDirectoryW(const WCHAR *, void *);
DECL DWORD   GetFileAttributesW(const WCHAR *);
DECL HANDLE  FindFirstFileW(const WCHAR *, void *);
DECL BOOL    FindNextFileW(HANDLE, void *);
DECL BOOL    FindClose(HANDLE);
DECL BOOL    DeleteFileW(const WCHAR *);
DECL void    ExitProcess(UINT);

#define WM_NULL              0x0000
#define WM_PAINT             0x000F
#define WM_SETTINGCHANGE     0x001A
#define WM_WINDOWPOSCHANGING 0x0046
#define WM_WINDOWPOSCHANGED  0x0047
#define WM_DISPLAYCHANGE     0x007E
#define WM_LBUTTONDOWN       0x0201
#define WM_DPICHANGED        0x02E0
#define WM_ENTERSIZEMOVE     0x0231
#define WM_QUIT              0x0012
#define TB_DELETEBUTTON      0x0416
#define TB_GETBUTTON         0x0417
#define TB_BUTTONCOUNT       0x0418
#define TB_GETITEMRECT       0x041D
#define TB_INSERTBUTTONW     0x0443
#define TB_ADDBUTTONSW       0x0444
#define TB_HITTEST           0x0445
#define TB_MOVEBUTTON        0x0452
typedef struct { int iBitmap, idCommand; unsigned char fsState, fsStyle, reserved[6]; unsigned long long dwData; long long iString; } TBBUTTON;
#define SWP_NOSIZE     0x1
#define SWP_NOMOVE     0x2
#define SWP_NOZORDER   0x4
#define SWP_NOACTIVATE 0x10
#define SWP_FRAMECHANGED 0x20
#define GW_HWNDNEXT 2
#define GW_CHILD    5
#define GWLP_WNDPROC (-4)
#define GWL_EXSTYLE  (-20)
#define WS_EX_LAYOUTRTL 0x400000
#define WH_GETMESSAGE 3
#define SMTO_ABORTIFHUNG 2
#define HKCU ((HANDLE)0x80000001)

/* shared by win10_midbar.exe and the hook */
#define MAGIC 0x7BC3
static const WCHAR MSG_CONFIG[]    = L"Win10Midbar.Config";     /* wParam = middle gap in DIPs; returns MAGIC */
static const WCHAR MSG_UNINSTALL[] = L"Win10Midbar.Uninstall";  /* returns MAGIC */
static const WCHAR MSG_PING[]      = L"Win10Midbar.Ping";       /* returns MAGIC while active */

void *memset(void *d, int c, unsigned long long n) { unsigned char *p = d; while (n--) *p++ = (unsigned char)c; return d; }

#ifdef MIDBAR_HOOK
/* ================================================================== hook.dll (inside explorer.exe) */
/* The part that runs inside explorer.exe, on the taskbar's own thread.
   Built as hook.dll and embedded in win10_midbar.exe, which loads it into explorer.

   Works on any screen edge. Along the bar (C = its center, D = half the middle gap), left to right or
   top to bottom:

     [pad][open apps .. pinned][Start]<- D ->clock<- D ->[volume network .. user icons][pad]

   - both sides start at the middle gap and grow outwards, so Start and the system icons never move
   - both halves run in reverse of explorer's own order:
     horizontal: the task list and the tray icon toolbars are mirrored (right-to-left), and paint with
     bitmap orientation preserved, so the icons themselves are not flipped
     vertical (windows can only be mirrored horizontally): the task list is painted with its button rows
     in reverse order, upright, and its mouse input and explorer's coordinate conversions for it
     (explorer.exe's imports of ScreenToClient, ClientToScreen, MapWindowPoints) are flipped to match, so
     clicks, drag and drop and thumbnails line up; the tray icons are moved into reverse order
   - the task area keeps one empty, clipped-away button slot past its end: a newly opened app always
     fits at once, so explorer never squeezes the buttons or shows scroll arrows while we catch up
   - everything outside [pad .. pad] is cut away by a window region: not drawn, not clickable
   - tray icons are kept in order of arrival: a new one is always added at the outer end
   - the work area is the full monitor: maximized windows go under the topmost bar
   - Start opens centered on the clock; tray / clock flyouts open centered on what was clicked,
     always flush against the bar
   Event driven: nothing runs while nothing changes. */

extern char __ImageBase;
#define g_self ((HINSTANCE)&__ImageBase)

/* ------------------------------------------------------------------ state */
enum {
    K_LEFT,    /* bar child left of the task area: Start, search, task view */
    K_REBAR,   /* bar child holding the task list */
    K_TN,      /* bar child TrayNotifyWnd: clock and tray */
    K_HIDE,    /* any other bar child (news and interests ...): hidden */
    K_ITEM,    /* TrayNotifyWnd child: left of the clock = icons (mirrored), right of it = hidden */
    K_CLOCK,
    K_NONE     /* not positioned by us: only mirrored (task list, icon toolbars) */
};
typedef struct { HWND h; WNDPROC old; int kind, mirror, toolbar, order, x, y, cx, cy; } Child;  /* x..cy: what explorer wants */
/* all lengths are along the bar: x for a horizontal bar, y for a vertical one.
   "left" = Start + task area (left / top of the gap), "right" = tray (right / below it) */
typedef struct { int active, vert, W, T, C, D, pad, leftW, tasksW, spare, rightW, clockX, clockW; } Layout;
#define POS(c, v) ((v) ? (c)->y : (c)->x)
#define LEN(c, v) ((v) ? (c)->cy : (c)->cx)

static HWND g_tray, g_taskList;
static DWORD g_trayTid;
static WNDPROC g_trayOld;
static Child g_c[48];
static int g_n, g_installed, g_enabled, g_inRelayout, g_posted;
static int g_gapDip = 256;
static Layout g_last, g_cur;
static UINT g_msgConfig, g_msgUninstall, g_msgPing, g_msgRelayout, g_msgReorder, g_msgShell;
static HANDLE g_tlHook;
/* task buttons, measured along the bar: count, task list offset/end margin inside the rebar,
   button length per bar shape (thickness and orientation) */
static int g_slots, g_tlOff, g_tlEnd, g_bwH[4], g_bwW[4], g_measureDirty = 1, g_mirrored;
/* vertical bar: the task list is shown flipped (see flipping the task list); explorer's first button row
   and button length, in its own task list coordinates */
static volatile int g_vflip, g_flipFirst, g_flipBw, g_noRemap;
/* read by the popup thread */
enum { E_LEFT, E_TOP, E_RIGHT, E_BOTTOM };
static volatile int g_active, g_vert, g_edge, g_mid, g_barL, g_barT, g_barR, g_barB, g_monL, g_monT, g_monR, g_monB;
static volatile int g_anchor, g_anchorSet;
static volatile DWORD g_anchorTick;

#define TIMER_MEASURE 0x7BC4

static Child *find(HWND h) { for (int i = 0; i < g_n; i++) if (g_c[i].h == h) return &g_c[i]; return 0; }
static Child *kind(int k)  { for (int i = 0; i < g_n; i++) if (g_c[i].kind == k) return &g_c[i]; return 0; }
static int classIs(HWND h, const WCHAR *name) {
    WCHAR b[64]; int n = GetClassNameW(h, b, 64);
    for (int i = 0; i <= n; i++) if (b[i] != name[i]) return 0;
    return 1;
}
static void post(void) { if (!g_posted) { g_posted = 1; PostMessageW(g_tray, g_msgRelayout, 0, 0); } }

/* explorer squeezes buttons slightly when their area is tight: keep the largest length seen per bar shape
   (key = thickness * 2 + vertical) */
static int btnW(int h) { for (int i = 0; i < 4; i++) if (g_bwH[i] == h) return g_bwW[i]; return 0; }
static void rememberBtnW(int h, int w) {
    for (int i = 0; i < 4; i++) if (g_bwH[i] == h || !g_bwH[i]) { g_bwH[i] = h; if (w > g_bwW[i]) g_bwW[i] = w; return; }
    g_bwH[0] = h; g_bwW[0] = w;
}

/* ------------------------------------------------------------------ layout */
static Layout calc(void) {
    Layout L; memset(&L, 0, sizeof L);
    RECT rc; GetClientRect(g_tray, &rc);
    L.vert = rc.bottom > rc.right;
    L.W = L.vert ? rc.bottom : rc.right;        /* length along the bar */
    L.T = L.vert ? rc.right : rc.bottom;        /* thickness */
    Child *rb = kind(K_REBAR), *tn = kind(K_TN), *ck = kind(K_CLOCK);
    if (!g_enabled || !rb || !tn || !ck || L.W <= 0) return L;
    int v = L.vert, dpi = GetDpiForWindow(g_tray);
    L.C = L.W / 2;
    L.D = MulDiv(g_gapDip, dpi, 96) / 2;
    if (2 * L.D < LEN(ck, v)) L.D = (LEN(ck, v) + 1) / 2;
    L.pad = MulDiv(6, dpi, 96);
    L.leftW = POS(rb, v);                       /* natively everything before the task area */
    L.clockX = POS(ck, v); L.clockW = LEN(ck, v);
    for (int i = 0; i < g_n; i++) {             /* natively: to the end of the last visible tray item before the clock */
        Child *c = &g_c[i];
        if (c->kind == K_ITEM && LEN(c, v) > 0 && POS(c, v) < L.clockX && POS(c, v) + LEN(c, v) > L.rightW) L.rightW = POS(c, v) + LEN(c, v);
    }
    int bw = btnW(L.T * 2 + v); if (!bw) bw = v ? MulDiv(36, dpi, 96) : L.T * 6 / 5;
    /* visible part of the task area: from the rebar's end (the list is mirrored / flipped, so its first
       button is there); the clipped spare slot lies past the far end */
    L.tasksW = g_slots ? g_slots * bw + g_tlEnd + (v ? g_flipFirst : 0) : 0;
    /* a vertical list keeps its first-row margin at both ends: without room for both, a new button would
       not fit, and explorer would shrink the list for scroll arrows */
    L.spare = g_tlOff + bw + 2 + (v ? 2 * g_flipFirst : 0);
    int maxTasks = L.C - L.D - L.leftW - L.pad;
    int maxTray  = L.W - L.C - L.D - L.pad;
    if (L.tasksW > maxTasks) L.tasksW = maxTasks > 0 ? maxTasks : 0;
    if (L.rightW > maxTray) L.rightW = maxTray > 0 ? maxTray : 0;
    L.active = 1;
    return L;
}

static int changed(const Layout *a, const Layout *b) {
    const int *p = (const int *)a, *q = (const int *)b;
    for (unsigned i = 0; i < sizeof *a / sizeof(int); i++) if (p[i] != q[i]) return 1;
    return 0;
}

/* turn explorer's wanted position (in c) into ours (in wp) */
static void apply(Child *c, const Layout *L, WINDOWPOS *wp) {
    if (!L->active || c->kind == K_NONE) return;
    wp->x = c->x; wp->y = c->y; wp->cx = c->cx; wp->cy = c->cy;
    wp->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
    int v = L->vert, p = POS(c, v), n = LEN(c, v), pos = p, len = n, hide = 0;
    int gapA = L->C - L->D;                     /* bar coordinate where the middle gap starts */
    switch (c->kind) {                          /* [tasks|Start] gap [tray], both halves reversed */
    case K_LEFT:  pos = gapA - (p + n); break;                                 /* Start next to the gap */
    case K_REBAR: pos = gapA - L->leftW - L->tasksW - L->spare; len = L->tasksW + L->spare; break;
    case K_TN:    pos = gapA; len = 2 * L->D + L->rightW; break;               /* the gap + the icons */
    case K_CLOCK: pos = L->D - L->clockW / 2; break;                           /* TrayNotifyWnd coordinates */
    case K_ITEM:  if (p < L->clockX) pos = 2 * L->D + L->rightW - (p + n); else hide = 1; break;
    case K_HIDE:  hide = 1; break;
    }
    if (v) { wp->y = pos; wp->cy = len; } else { wp->x = pos; wp->cx = len; }
    if (hide) { wp->x = wp->y = wp->cx = wp->cy = 0; }   /* zero size: not drawn, not clickable */
}

/* Explorer sets a region on the bar itself: an auto-hidden bar is clipped to its monitor (so a hidden
   left / right bar does not show on the neighbouring screen), and the clip is removed again (a null
   region) when it slides back in. Explorer's calls are caught (hookRegion) and kept as g_exClip; what
   the bar gets is always our cut-away region intersected with explorer's clip. */
static int rectEq(const RECT *a, const RECT *b) { return a->left == b->left && a->top == b->top && a->right == b->right && a->bottom == b->bottom; }
static RECT g_rgn; static HRGN g_exClip; static int g_rgnDirty;
static void setRegion(const Layout *L) {
    RECT a = {0, 0, 0, 0};
    if (L->active) {
        RECT wr; GetWindowRect(g_tray, &wr);
        POINT o = {0, 0}; MapWindowPoints(g_tray, 0, &o, 1);
        int lo = L->C - L->D - L->leftW - L->tasksW - L->pad, hi = L->C + L->D + L->rightW + L->pad;
        if (L->vert) { int d = o.y - wr.top;  a.top = d + lo;  a.bottom = d + hi; a.right = wr.right - wr.left; }
        else         { int d = o.x - wr.left; a.left = d + lo; a.right = d + hi;  a.bottom = wr.bottom - wr.top; }
    }
    if (!g_rgnDirty && rectEq(&a, &g_rgn)) return;  /* it causes a WINDOWPOSCHANGED */
    g_rgn = a; g_rgnDirty = 0;
    HRGN r = 0;
    if (a.right > a.left && a.bottom > a.top) {
        r = CreateRectRgn(a.left, a.top, a.right, a.bottom);
        if (r && g_exClip) CombineRgn(r, r, g_exClip, 1 /* RGN_AND */);
    } else if (g_exClip && (r = CreateRectRgn(0, 0, 0, 0))) CombineRgn(r, g_exClip, 0, 5 /* RGN_COPY */);   /* inactive: explorer's own */
    SetWindowRgn(g_tray, r, 1);         /* our own import: never patched */
}

typedef int (*SWRFN)(HWND, HRGN, BOOL);
static SWRFN g_realSwr; static void **g_swrSlot;
static int swrHook(HWND h, HRGN r, BOOL redraw) {
    if (h != g_tray || GetCurrentThreadId() != g_trayTid) return g_realSwr(h, r, redraw);
    if (g_exClip) DeleteObject(g_exClip);
    g_exClip = r;                       /* owned by us now, as it would have been by the window */
    g_rgnDirty = 1;
    setRegion(&g_last);
    return 1;
}

/* screen positions for the popup thread */
static void snapshot(void) {
    MONITORINFO mi; memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi;
    if (!g_enabled || !g_last.active || !GetMonitorInfoW(MonitorFromWindow(g_tray, 2 /* NEAREST */), &mi)) { g_active = 0; return; }
    RECT wr; GetWindowRect(g_tray, &wr);
    const RECT *m = &mi.rcMonitor;
    POINT o = {g_last.vert ? 0 : g_last.C, g_last.vert ? g_last.C : 0}; MapWindowPoints(g_tray, 0, &o, 1);
    g_vert = g_last.vert; g_mid = g_vert ? o.y : o.x;
    g_barL = wr.left; g_barT = wr.top; g_barR = wr.right; g_barB = wr.bottom;
    g_monL = m->left; g_monT = m->top; g_monR = m->right; g_monB = m->bottom;
    g_edge = g_vert ? (wr.left - m->left < m->right - wr.right ? E_LEFT : E_RIGHT)
                    : (wr.top - m->top < m->bottom - wr.bottom ? E_TOP : E_BOTTOM);
    g_active = 1;
}

/* ------------------------------------------------------------------ tray icon order */
/* Explorer puts a new icon wherever it remembers that app's icon, not at the end. We let it insert, then
   move icons by arrival: the oldest (the system icons, already at explorer's right / bottom end) next to
   the clock, every new one at the outer end. Horizontal: the toolbars are mirrored, so the outer end is
   native index 0 (newest first). Vertical: the toolbars are not mirrored and sit below the clock, so the
   outer end is the native last index (oldest first). This is also what turns the icons around on a
   vertical bar. */
static struct { unsigned long long data; int rank; } g_rank[96];
static int g_nRank, g_nextRank, g_reordering, g_reorderPosted, g_oldestFirst;
static HWND g_orderTb[4]; static int g_nOrderTb;

static int rankOf(unsigned long long d) { for (int i = 0; i < g_nRank; i++) if (g_rank[i].data == d) return g_rank[i].rank; return -1; }

static void reorderTray(void) {
    if (!g_nOrderTb) return;
    static unsigned long long d[4][96]; static int r[4][96]; int n[4];
    for (int t = 0; t < g_nOrderTb; t++) {
        n[t] = (int)SendMessageW(g_orderTb[t], TB_BUTTONCOUNT, 0, 0);
        if (n[t] > 96) n[t] = 96;
        if (n[t] < 0) n[t] = 0;
        for (int i = 0; i < n[t]; i++) { TBBUTTON b; memset(&b, 0, sizeof b); SendMessageW(g_orderTb[t], TB_GETBUTTON, (WPARAM)i, (LPARAM)&b); d[t][i] = b.dwData; }
    }
    int k = 0;                          /* forget icons that are gone */
    for (int i = 0; i < g_nRank; i++) {
        int live = 0;
        for (int t = 0; t < g_nOrderTb && !live; t++) for (int j = 0; j < n[t] && !live; j++) live = d[t][j] == g_rank[i].data;
        if (live) g_rank[k++] = g_rank[i];
    }
    g_nRank = k;
    for (int t = 0; t < g_nOrderTb; t++)  /* new icons rank last; the first pass keeps explorer's order */
        for (int i = n[t] - 1; i >= 0; i--)
            if (rankOf(d[t][i]) < 0 && g_nRank < 96) { g_rank[g_nRank].data = d[t][i]; g_rank[g_nRank++].rank = g_nextRank++; }
    g_reordering = 1;
    for (int t = 0; t < g_nOrderTb; t++) {
        unsigned long long *dd = d[t]; int *rr = r[t];
        for (int i = 0; i < n[t]; i++) rr[i] = rankOf(dd[i]);
        for (int i = 0; i < n[t]; i++) {    /* sorted by rank in native order; normally a single move */
            int best = i;
            for (int j = i + 1; j < n[t]; j++) if (g_oldestFirst ? rr[j] < rr[best] : rr[j] > rr[best]) best = j;
            if (best == i) continue;
            SendMessageW(g_orderTb[t], TB_MOVEBUTTON, (WPARAM)best, (LPARAM)i);
            unsigned long long td = dd[best]; int tr = rr[best];
            for (int j = best; j > i; j--) { dd[j] = dd[j - 1]; rr[j] = rr[j - 1]; }
            dd[i] = td; rr[i] = tr;
        }
    }
    g_reordering = 0;
}

/* ------------------------------------------------------------------ full-screen work area */
/* Maximized windows fill the whole monitor and go under the (topmost) bar: explorer's request to reserve
   the bar strip is turned into the full monitor. Explorer.exe's imports of SystemParametersInfoW and
   GetMonitorInfoW are patched; the taskbar thread is shown the work area it asked for, or it would
   re-assert it forever. Explorer still drops the bar behind real fullscreen apps by itself. */
typedef BOOL (*SPIFN)(UINT, UINT, void *, UINT);
typedef BOOL (*GMIFN)(HANDLE, MONITORINFO *);
static SPIFN g_realSpi; static void **g_spiSlot;
static GMIFN g_realGmi; static void **g_gmiSlot;
static RECT g_wantedWork, g_fullWork; static int g_haveWanted;
static DWORD g_spiTick; static int g_spiCount, g_spiGaveUp;

static int barMonitor(MONITORINFO *mi) {
    memset(mi, 0, sizeof *mi); mi->cbSize = sizeof *mi;
    return GetMonitorInfoW(MonitorFromWindow(g_tray, 2 /* NEAREST */), mi);   /* our own import: never patched */
}
static int isBarStrip(const RECT *r, const MONITORINFO *mi) {   /* the monitor minus a strip at one edge */
    const RECT *m = &mi->rcMonitor;
    int qh = (m->bottom - m->top) / 4, qw = (m->right - m->left) / 4;
    int L = r->left - m->left, T = r->top - m->top, R = m->right - r->right, B = m->bottom - r->bottom;
    if (L < 0 || T < 0 || R < 0 || B < 0) return 0;
    return (!L && !R && ((T > 0 && T < qh && !B) || (B > 0 && B < qh && !T))) ||
           (!T && !B && ((L > 0 && L < qw && !R) || (R > 0 && R < qw && !L)));
}
/* explorer re-sets the work area whenever the bar moves or changes size (the strip, or the full monitor
   while it moves): while it already is the full monitor, there is nothing to do */
static BOOL spiHook(UINT a, UINT b, void *p, UINT f) {
    MONITORINFO mi;
    if (a == 0x2F /* SPI_SETWORKAREA */ && p && g_enabled && g_last.active && !g_spiGaveUp && barMonitor(&mi) &&
        (isBarStrip((RECT *)p, &mi) || rectEq((RECT *)p, &mi.rcMonitor))) {
        g_wantedWork = *(RECT *)p; g_haveWanted = 1;        /* what the taskbar thread is shown */
        if (rectEq(&mi.rcWork, &mi.rcMonitor)) return 1;      /* already full: no change, no broadcast */
        DWORD now = GetTickCount();                           /* safety valve against a fight with explorer */
        if (now - g_spiTick > 2000) { g_spiTick = now; g_spiCount = 0; }
        if (++g_spiCount > 10) { g_spiGaveUp = 1; return g_realSpi(a, b, p, f); }
        RECT full = mi.rcMonitor;
        return g_realSpi(a, b, &full, f);
    }
    return g_realSpi(a, b, p, f);
}
static BOOL gmiHook(HANDLE mon, MONITORINFO *mi) {
    BOOL ok = g_realGmi(mon, mi);
    if (ok && g_enabled && g_haveWanted && !g_spiGaveUp && GetCurrentThreadId() == g_trayTid &&
        rectEq(&mi->rcWork, &mi->rcMonitor)) {
        MONITORINFO bm;
        if (barMonitor(&bm) && rectEq(&bm.rcMonitor, &mi->rcMonitor)) mi->rcWork = g_wantedWork;
    }
    return ok;
}

static int nameEq(const char *a, const char *b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
static void **findImport(unsigned char *base, const char *fn) {
    unsigned char *nt = base + *(int *)(base + 0x3C);
    unsigned char *dirs = nt + 24 + 112;                      /* PE32+ data directories */
    for (int pass = 0; pass < 2; pass++) {
        DWORD rva = *(DWORD *)(dirs + (pass ? 13 : 1) * 8);   /* 1 = imports, 13 = delay imports */
        if (!rva) continue;
        for (DWORD *d = (DWORD *)(base + rva); pass ? d[1] : d[3]; d += pass ? 8 : 5) {
            DWORD intRva = pass ? d[4] : d[0], iatRva = pass ? d[3] : d[4];
            if (!intRva) intRva = iatRva;
            unsigned long long *names = (unsigned long long *)(base + intRva);
            void **iat = (void **)(base + iatRva);
            for (int i = 0; names[i]; i++)
                if (!(names[i] >> 63) && nameEq((const char *)(base + (DWORD)names[i] + 2), fn)) return &iat[i];
        }
    }
    return 0;
}
static void patchSlot(void **slot, void *val) {
    DWORD old;
    VirtualProtect(slot, 8, 0x04 /* PAGE_READWRITE */, &old); *slot = val; VirtualProtect(slot, 8, old, &old);
}
static DWORD waThread(void *p) { SystemParametersInfoW(0x2F, 0, p, 2 /* SPIF_SENDCHANGE */); return 0; }

static void hookWorkArea(void) {
    if (g_spiSlot) return;
    HMODULE u = GetModuleHandleW(L"user32.dll"), exe = GetModuleHandleW(0);
    g_realSpi = (SPIFN)GetProcAddress(u, "SystemParametersInfoW");
    g_realGmi = (GMIFN)GetProcAddress(u, "GetMonitorInfoW");
    void **s = g_realSpi ? findImport((unsigned char *)exe, "SystemParametersInfoW") : 0;
    void **g = g_realGmi ? findImport((unsigned char *)exe, "GetMonitorInfoW") : 0;
    if (!s || !g) return;
    MONITORINFO mi;
    if (barMonitor(&mi) && !rectEq(&mi.rcWork, &mi.rcMonitor)) { g_wantedWork = mi.rcWork; g_haveWanted = 1; }
    g_gmiSlot = g; g_spiSlot = s;
    patchSlot(g, (void *)gmiHook);
    patchSlot(s, (void *)spiHook);
    if (g_haveWanted && !rectEq(&mi.rcWork, &mi.rcMonitor)) {   /* apply now, off-thread: SPIF_SENDCHANGE broadcasts */
        g_fullWork = mi.rcMonitor;
        HANDLE t = CreateThread(0, 0, waThread, &g_fullWork, 0, 0);
        if (t) CloseHandle(t);
    }
}
static void unhookWorkArea(void) {
    if (!g_spiSlot) return;
    patchSlot(g_spiSlot, (void *)g_realSpi);
    patchSlot(g_gmiSlot, (void *)g_realGmi);
    g_spiSlot = g_gmiSlot = 0;
    if (g_haveWanted) SystemParametersInfoW(0x2F, 0, &g_wantedWork, 2);   /* give the bar its strip back */
    g_haveWanted = 0;
}

/* ------------------------------------------------------------------ left / right bar width */
/* Explorer bug with screens of different DPI: when it starts, it sizes a left / right bar for the system DPI
   (the main screen's at sign-in) instead of the DPI of the screen the bar is on, e.g. 93 px instead of 62 on
   a 100% screen next to a 150% main screen. Moving the bar by hand makes explorer size it right, and it
   ignores any other resize. So that exact width is changed after explorer has positioned the bar
   (WM_WINDOWPOSCHANGING), to the same width for the bar's DPI; the bar stays docked to its edge, also
   while an auto-hidden bar slides out and in. Explorer keeps working with its own rectangle (the fix is
   only applied to that), until the bar is moved or resized by hand (then explorer gets it right) or
   explorer picks another size by itself. From then on explorer's width is left alone for the rest of its
   session, also after "off" and on again: a property on the bar remembers it. */
static const WCHAR PROP_WIDTH_OK[] = L"Win10Midbar.WidthOk";
static int g_fixFrom, g_fixTo, g_fixEdge = -1, g_wpcDepth;
static int g_exX, g_exY, g_exW, g_exH;          /* where explorer wants the bar */
static DWORD g_fixTick; static int g_fixCount;

static void widthOk(void) { g_fixFrom = 0; SetPropW(g_tray, PROP_WIDTH_OK, (HANDLE)1); }

/* the edge of the monitor the vertical bar rect r is docked to: E_LEFT / E_RIGHT and that monitor side
   (x) in *side, or -1. Even an auto-hidden bar keeps a few pixels on its monitor, at its outer end. */
static int vEdge(const RECT *r, int *side) {
    POINT a = {r->left, (r->top + r->bottom) / 2}, b = {r->right - 1, a.y};
    HANDLE ma = MonitorFromPoint(a, 0 /* NULL */), mb = MonitorFromPoint(b, 0);
    MONITORINFO mi; memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi;
    int e;
    if (ma && ma == mb) {                       /* all on one monitor: the nearer side */
        if (!GetMonitorInfoW(ma, &mi)) return -1;
        e = r->left - mi.rcMonitor.left <= mi.rcMonitor.right - r->right ? E_LEFT : E_RIGHT;
    } else if (ma && mb) e = g_fixEdge;         /* hidden against a neighbouring monitor: as it was */
    else if (ma || mb) e = ma ? E_RIGHT : E_LEFT;   /* the other end is off the screens */
    else return -1;
    if (e != E_LEFT && e != E_RIGHT) return -1;
    if (!(ma && ma == mb) && !GetMonitorInfoW(e == E_RIGHT ? ma : mb, &mi)) return -1;
    *side = e == E_LEFT ? mi.rcMonitor.left : mi.rcMonitor.right;
    g_fixEdge = e;
    return e;
}

static void fixThickness(WINDOWPOS *wp) {        /* wp: as explorer has left it */
    if (!g_fixFrom) return;
    if (!(wp->flags & SWP_NOSIZE) && (wp->cx != g_fixFrom || wp->cy <= wp->cx)) { widthOk(); return; }   /* sized anew */
    if (!(wp->flags & SWP_NOMOVE)) { g_exX = wp->x; g_exY = wp->y; }
    if (!(wp->flags & SWP_NOSIZE)) { g_exW = wp->cx; g_exH = wp->cy; }
    RECT r = {g_exX, g_exY, g_exX + g_exW, g_exY + g_exH};
    int side, e = vEdge(&r, &side), w = g_fixTo;
    if (e < 0) return;
    /* the part on the screen: all of it when docked, a sliver when auto-hidden */
    int vis = e == E_RIGHT ? side - r.left : r.right - side;
    if (vis < 0) vis = 0;
    vis = vis >= g_exW ? w : vis < w ? vis : w;
    RECT t = {e == E_RIGHT ? side - vis : side + vis - w, g_exY, 0, g_exY + g_exH}, cur;
    t.right = t.left + w;
    /* explorer re-asserts its own rect at every turn, and turns any move it did not ask for into none:
       so also applied with SWP_NOMOVE | SWP_NOSIZE, unless the bar is already there */
    if (GetWindowRect(g_tray, &cur) && rectEq(&cur, &t)) {
        if ((wp->flags & (SWP_NOMOVE | SWP_NOSIZE)) == (SWP_NOMOVE | SWP_NOSIZE)) return;
    } else {                                    /* an actual change: safety valve against a fight with explorer */
        DWORD now = GetTickCount();
        if (now - g_fixTick > 2000) { g_fixTick = now; g_fixCount = 0; }
        if (++g_fixCount > 50 || g_wpcDepth > 2) { widthOk(); return; }
    }
    wp->x = t.left; wp->y = t.top; wp->cx = w; wp->cy = g_exH;
    wp->flags &= ~(SWP_NOMOVE | SWP_NOSIZE);
}

static void startThicknessFix(void) {
    if (g_fixFrom || GetPropW(g_tray, PROP_WIDTH_OK)) return;
    RECT wr; GetWindowRect(g_tray, &wr);
    int w = wr.right - wr.left, h = wr.bottom - wr.top;
    UINT sys = GetDpiForSystem(), dpi = GetDpiForWindow(g_tray);
    if (h <= w || !sys || !dpi || sys == dpi) return;
    int to = MulDiv(w, (int)dpi, (int)sys);
    if (to <= 0 || to == w) return;
    g_exX = wr.left; g_exY = wr.top; g_exW = w; g_exH = h; g_fixEdge = -1;
    g_fixFrom = w; g_fixTo = to;
    SetWindowPos(g_tray, 0, wr.left, wr.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);   /* explorer's own rect, fixed */
}
static void stopThicknessFix(void) {             /* the bar back to where explorer wants it */
    if (!g_fixFrom) return;
    g_fixFrom = 0;
    SetWindowPos(g_tray, 0, g_exX, g_exY, g_exW, g_exH, SWP_NOZORDER | SWP_NOACTIVATE);
}

/* ------------------------------------------------------------------ flipping the task list (vertical bar) */
/* Windows mirrors only horizontally, so on a vertical bar the task list is flipped by hand: its rows are
   permuted so that explorer's k-th button from the top is shown k-th from the bottom, the right way up;
   rows outside the buttons are simply mirrored. Explorer keeps working in its own (unflipped) coordinates:
   it paints into a buffer that is copied out row by row, its mouse input is mapped back, and its own
   conversions between the task list and the screen (thumbnails, drag and drop, context menus) go through
   the patched imports below. As Windows does for mirrored windows, two points passed to MapWindowPoints
   are taken as a RECT. */
static void flipRows(int H, int *f, int *b, int *K) {
    *f = g_flipFirst; *b = g_flipBw;
    *K = *b > 0 && H > *f && *f >= 0 ? (H - *f) / *b : 0;
}
static int toShown(int y, int H) {          /* explorer's row -> row on screen */
    int f, b, K; flipRows(H, &f, &b, &K);
    if (K && y >= f && y < f + K * b) { int k = (y - f) / b; return H - f - (k + 1) * b + (y - f - k * b); }
    return H - 1 - y;
}
static int toNative(int y, int H) {         /* row on screen -> explorer's row */
    int f, b, K; flipRows(H, &f, &b, &K);
    if (K && y >= H - f - K * b && y < H - f) { int k = (H - f - 1 - y) / b; return f + k * b + (y - (H - f - (k + 1) * b)); }
    return H - 1 - y;
}
/* rows [*a, *b) -> the span of their rows on the other side */
static void flipSpan(int *a, int *b, int H, int toScreen) {
    int lo = *a, hi = *b, mn = 0x7FFFFFFF, mx = -0x7FFFFFFF;
    if (hi <= lo) { *a = *b = H - lo; return; }
    int s = lo < 0 ? 0 : lo, e = hi > H ? H : hi;
    if (lo < 0) { int m = hi < 0 ? hi : 0; mn = H - m; mx = H - lo; }   /* outside the window: mirrored */
    if (hi > H) { int m = lo > H ? lo : H; if (H - hi < mn) mn = H - hi; if (H - m > mx) mx = H - m; }
    for (int y = s; y < e; y++) {
        int v = toScreen ? toShown(y, H) : toNative(y, H);
        if (v < mn) mn = v;
        if (v + 1 > mx) mx = v + 1;
    }
    *a = mn; *b = mx;
}
static void flipPts(POINT *p, UINT n, int H, int toScreen) {
    if (n == 2 && p[0].y <= p[1].y && p[0].x <= p[1].x) { flipSpan(&p[0].y, &p[1].y, H, toScreen); return; }
    for (UINT i = 0; i < n; i++) p[i].y = toScreen ? toShown(p[i].y, H) : toNative(p[i].y, H);
}
static int flipHeight(HWND h) {             /* the task list's height while it is flipped, else 0 */
    RECT rc;
    if (!g_vflip || g_noRemap || !h || h != g_taskList || !GetClientRect(h, &rc)) return 0;
    return rc.bottom;
}

typedef BOOL (*PTFN)(HWND, POINT *);
typedef int (*MWPFN)(HWND, HWND, POINT *, UINT);
static PTFN g_realS2C, g_realC2S; static MWPFN g_realMwp;
static void **g_s2cSlot, **g_c2sSlot, **g_mwpSlot;
static BOOL s2cHook(HWND h, POINT *p) {
    BOOL r = g_realS2C(h, p); int H;
    if (r && p && (H = flipHeight(h))) p->y = toNative(p->y, H);
    return r;
}
static BOOL c2sHook(HWND h, POINT *p) {
    int H = p ? flipHeight(h) : 0;
    if (!H) return g_realC2S(h, p);
    POINT q = *p; q.y = toShown(q.y, H);
    BOOL r = g_realC2S(h, &q);
    if (r) *p = q;
    return r;
}
static int mwpHook(HWND from, HWND to, POINT *p, UINT n) {
    int Hf = p && from != to ? flipHeight(from) : 0, Ht = p && from != to ? flipHeight(to) : 0;
    if (Hf) flipPts(p, n, Hf, 1);
    int r = g_realMwp(from, to, p, n);
    if (Ht) flipPts(p, n, Ht, 0);
    return r;
}
static void **hookImport(const char *fn, void **real, void *hook) {
    *real = GetProcAddress(GetModuleHandleW(L"user32.dll"), fn);
    void **s = *real ? findImport((unsigned char *)GetModuleHandleW(0), fn) : 0;
    if (s) patchSlot(s, hook);
    return s;
}
static void hookCoords(void) {
    if (!g_s2cSlot) g_s2cSlot = hookImport("ScreenToClient", (void **)&g_realS2C, (void *)s2cHook);
    if (!g_c2sSlot) g_c2sSlot = hookImport("ClientToScreen", (void **)&g_realC2S, (void *)c2sHook);
    if (!g_mwpSlot) g_mwpSlot = hookImport("MapWindowPoints", (void **)&g_realMwp, (void *)mwpHook);
}
static void unhookCoords(void) {
    if (g_s2cSlot) patchSlot(g_s2cSlot, (void *)g_realS2C);
    if (g_c2sSlot) patchSlot(g_c2sSlot, (void *)g_realC2S);
    if (g_mwpSlot) patchSlot(g_mwpSlot, (void *)g_realMwp);
    g_s2cSlot = g_c2sSlot = g_mwpSlot = 0;
}

/* explorer's SetWindowRgn (a delay import): see setRegion. A clip explorer set before we came is kept. */
static void hookRegion(void) {
    if (g_swrSlot) return;
    HRGN cur = CreateRectRgn(0, 0, 0, 0);
    if (cur && GetWindowRgn(g_tray, cur) <= 1 /* ERROR / NULLREGION: none */) { DeleteObject(cur); cur = 0; }
    g_swrSlot = hookImport("SetWindowRgn", (void **)&g_realSwr, (void *)swrHook);
    if (g_swrSlot) { g_exClip = cur; g_rgnDirty = 1; } else if (cur) DeleteObject(cur);
}
static void unhookRegion(void) {        /* after the last setRegion: the bar is left with explorer's clip */
    if (g_swrSlot) patchSlot(g_swrSlot, (void *)g_realSwr);
    g_swrSlot = 0;
    if (g_exClip) DeleteObject(g_exClip);
    g_exClip = 0;
}

static void flipTasks(int on) {
    if (!g_taskList || on == g_vflip) return;
    if (on) hookCoords();
    g_vflip = on;
    InvalidateRect(g_taskList, 0, 1);
}

/* explorer paints into the top half of a buffer twice the task list's height; the bottom half gets its
   rows in shown order and goes to the screen */
typedef struct { DWORD biSize; int biWidth, biHeight; unsigned short biPlanes, biBitCount; DWORD biCompression, biSizeImage; int biXPels, biYPels; DWORD biClrUsed, biClrImportant; } BMIH;
static LRESULT paintFlipped(Child *c, HWND h) {
    InvalidateRect(h, 0, 0);                /* explorer invalidates its own rows, elsewhere on screen: redraw all */
    PAINTSTRUCT ps; HDC dc = BeginPaint(h, &ps);
    RECT rc; GetClientRect(h, &rc);
    int W = rc.right, H = rc.bottom; LRESULT r = 0;
    BMIH bi; memset(&bi, 0, sizeof bi);
    bi.biSize = sizeof bi; bi.biWidth = W; bi.biHeight = -2 * H; bi.biPlanes = 1; bi.biBitCount = 32;   /* top-down */
    void *bits = 0;
    HDC mem = W > 0 && H > 0 ? CreateCompatibleDC(dc) : 0;
    HANDLE bmp = mem ? CreateDIBSection(dc, &bi, 0 /* DIB_RGB_COLORS */, &bits, 0, 0) : 0;
    if (bmp && bits) {
        HANDLE old = SelectObject(mem, bmp);
        IntersectClipRect(mem, 0, 0, W, H);
        r = CallWindowProcW(c->old, h, WM_PAINT, (WPARAM)mem, 0);
        GdiFlush();
        DWORD *px = (DWORD *)bits;
        for (int y = 0; y < H; y++) {
            const DWORD *s = px + (unsigned long long)toNative(y, H) * W;
            DWORD *d = px + (unsigned long long)(H + y) * W;
            for (int x = 0; x < W; x++) d[x] = s[x];
        }
        BitBlt(dc, 0, 0, W, H, mem, 0, H, 0x00CC0020 /* SRCCOPY */);
        SelectObject(mem, old);
    } else r = CallWindowProcW(c->old, h, WM_PAINT, (WPARAM)dc, 0);
    if (bmp) DeleteObject(bmp);
    if (mem) DeleteDC(mem);
    EndPaint(h, &ps);
    return r;
}

/* ------------------------------------------------------------------ measuring task buttons (MSAA) */
typedef struct { unsigned short vt, r1, r2, r3; union { long lVal; void *p; long long ll; } u; long long pad; } VARIANT;
typedef struct IAcc IAcc;
typedef struct {
    long (*QueryInterface)(IAcc *, const void *, void **);
    void *AddRef;
    unsigned long (*Release)(IAcc *);
    void *disp[4];
    void *get_accParent, *get_accChildCount, *get_accChild;
    long (*get_accName)(IAcc *, VARIANT, WCHAR **);
    void *get_accValue, *get_accDescription;
    long (*get_accRole)(IAcc *, VARIANT, VARIANT *);
    void *more[8];
    long (*accLocation)(IAcc *, long *, long *, long *, long *, VARIANT);
} IAccVtbl;
struct IAcc { IAccVtbl *v; };
static const unsigned char IID_IAccessible[16] = {0xe0,0x36,0x87,0x61,0x3d,0x3c,0xcf,0x11,0x81,0x0c,0x00,0xaa,0x00,0x38,0x9b,0x71};

static int wcsEq(const WCHAR *a, const WCHAR *b) {
    if (!a || !b) return a == b;
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

/* returns 1 when anything that affects the layout changed */
static int measureTasks(void) {
    Child *rb = kind(K_REBAR);
    if (!rb || !g_taskList) return 0;
    IAcc *acc = 0;
    g_noRemap = 1;                      /* explorer's own button positions, even while the list is flipped */
    if (AccessibleObjectFromWindow(g_taskList, (DWORD)-4 /* OBJID_CLIENT */, IID_IAccessible, (void **)&acc) < 0 || !acc) { g_noRemap = 0; return 0; }
    static VARIANT kids[128];
    static WCHAR *names[128];
    long got = 0;
    AccessibleChildren(acc, 0, 128, kids, &got);
    RECT bc; GetClientRect(g_tray, &bc);
    int v = bc.bottom > bc.right, key = (v ? bc.right : bc.bottom) * 2 + v;
    int slots = 0, bw = 0, nn = 0, first = 0x7FFFFFFF;
    for (long i = 0; i < got; i++) {
        if (kids[i].vt != 3 /* VT_I4 */) { VariantClear(&kids[i]); continue; }
        VARIANT id; memset(&id, 0, sizeof id); id.vt = 3; id.u.lVal = kids[i].u.lVal;
        VARIANT role; memset(&role, 0, sizeof role);
        acc->v->get_accRole(acc, id, &role);
        /* a single window is a push button (43); a group of several windows is a menu button (57) */
        long rl = role.vt == 3 ? role.u.lVal : 0;
        if (rl != 43 && rl != 56 && rl != 57 && rl != 58 && rl != 62) continue;
        long x, y, w, h;
        if (acc->v->accLocation(acc, &x, &y, &w, &h, id) >= 0 && w > 0 && h > 0) {
            if ((v ? h : w) > bw) bw = v ? h : w;
            if (y < first) first = y;
        }
        WCHAR *nm = 0;
        acc->v->get_accName(acc, id, &nm);
        /* one slot per distinct name: a running app is listed twice (once hidden, zero width),
           a window group up to three times */
        int seen = 0;
        for (int j = 0; j < nn && !seen; j++) seen = wcsEq(nm, names[j]);
        if (!seen && nn < 128) { names[nn++] = nm; slots++; } else if (nm) SysFreeString(nm);
    }
    for (int j = 0; j < nn; j++) if (names[j]) SysFreeString(names[j]);
    acc->v->Release(acc);
    g_noRemap = 0;
    RECT rr, tr; GetWindowRect(rb->h, &rr); GetWindowRect(g_taskList, &tr);
    int off = v ? tr.top - rr.top : tr.left - rr.left, end = v ? rr.bottom - tr.bottom : rr.right - tr.right;
    if (off < 0) off = 0;
    if (end < 0) end = 0;
    int before = btnW(key);
    if (bw) rememberBtnW(key, bw);
    /* for flipping: explorer's first button row in task list coordinates, and the buttons' actual length */
    POINT o = {0, 0}; MapWindowPoints(g_taskList, 0, &o, 1);   /* our own import: never flipped */
    int f = v && first != 0x7FFFFFFF && first > o.y ? first - o.y : 0, fb = v ? (bw ? bw : btnW(key)) : 0;
    int flipCh = f != g_flipFirst || fb != g_flipBw;
    g_flipFirst = f; g_flipBw = fb;
    if (flipCh && g_vflip) InvalidateRect(g_taskList, 0, 1);
    int ch = slots != g_slots || off != g_tlOff || end != g_tlEnd || btnW(key) != before || (flipCh && v);
    g_slots = slots; g_tlOff = off; g_tlEnd = end;
    return ch;
}

/* ------------------------------------------------------------------ popups: Start, tray and clock flyouts */
/* A dedicated thread moves them, so it reacts within a millisecond: the hosts position a popup while it
   is still cloaked (LOCATIONCHANGE), so it is moved before it is ever shown at its native spot. */
enum { H_START, H_SHELL, H_SEARCH, H_SEARCH_OLD, NHOST };   /* Start, tray/clock flyouts, search (2004+ / older) */
static DWORD g_hostPid[NHOST];
static HANDLE g_hostHook[NHOST][2], g_globHook[2];
static HWND g_bound; static int g_boundPos; /* flyout opened by a click: kept centered on it */
static DWORD g_flyTid; static HANDLE g_flyThread; static volatile int g_flyReady;

static int hostIndex(DWORD pid) {
    static const WCHAR *names[NHOST] = { L"\\startmenuexperiencehost.exe", L"\\shellexperiencehost.exe", L"\\searchapp.exe", L"\\searchui.exe" };
    HANDLE p = OpenProcess(0x1000 /* QUERY_LIMITED_INFORMATION */, 0, pid);
    if (!p) return -1;
    WCHAR b[520]; DWORD n = 520; int found = -1;
    if (QueryFullProcessImageNameW(p, 0, b, &n))
        for (int k = 0; k < NHOST && found < 0; k++) {
            int sl = 0; while (names[k][sl]) sl++;
            if ((int)n < sl) continue;
            int ok = 1;
            for (int i = 0; i < sl && ok; i++) { WCHAR a = b[n - sl + i]; if (a >= 'A' && a <= 'Z') a += 32; ok = a == names[k][i]; }
            if (ok) found = k;
        }
    CloseHandle(p);
    return found;
}

static void weProc(HANDLE hk, DWORD ev, HWND h, long obj, long child, DWORD tid, DWORD t);
static int hostOf(DWORD pid) {
    static DWORD notHost[8]; static int next;   /* other apps' CoreWindows: their process is looked up once */
    if (!pid) return -1;
    for (int k = 0; k < NHOST; k++) if (g_hostPid[k] == pid) return k;
    for (int i = 0; i < 8; i++) if (notHost[i] == pid) return -1;
    int k = hostIndex(pid);
    if (k < 0) { notHost[next++ & 7] = pid; return -1; }
    for (int e = 0; e < 2; e++) if (g_hostHook[k][e]) UnhookWinEvent(g_hostHook[k][e]);   /* host restarted */
    g_hostPid[k] = pid;
    g_hostHook[k][0] = SetWinEventHook(0x800B, 0x800B /* LOCATIONCHANGE */, 0, weProc, pid, 0, 0 /* OUTOFCONTEXT */);
    g_hostHook[k][1] = SetWinEventHook(0x8017, 0x8017 /* CLOAKED */,        0, weProc, pid, 0, 0);
    return k;
}

/* Move popup window h (now at r) so that its visible part m (relative to the window) is centered on
   'anchor' along the bar, kept on the monitor, and sits flush against the bar on the screen side
   (the full-screen work area would otherwise let it overlap the bar). */
static void place(HWND h, const RECT *r, const RECT *m, int anchor) {
    int x, y;
    if (g_vert) {
        y = anchor - (m->top + m->bottom) / 2;
        if (y + m->bottom > g_monB) y = g_monB - m->bottom;
        if (y + m->top < g_monT) y = g_monT - m->top;
        x = g_edge == E_LEFT ? g_barR - m->left : g_barL - m->right;
    } else {
        x = anchor - (m->left + m->right) / 2;
        if (x + m->right > g_monR) x = g_monR - m->right;
        if (x + m->left < g_monL) x = g_monL - m->left;
        y = g_edge == E_TOP ? g_barB - m->top : g_barT - m->bottom;
    }
    if (x != r->left || y != r->top) SetWindowPos(h, 0, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);   /* equal: ends our own echo */
}

/* Start's window is a transparent canvas the size of the screen with the menu drawn inside it: the menu's
   rectangle relative to the window is the largest accessible child that is not the whole window */
#define FLY_PLACE (0x8000 + 1)   /* WM_APP + 1 */
static RECT g_startMenu; static int g_startMenuOk;
static int startMenuRect(HWND h, RECT *out) {
    IAcc *acc = 0;
    if (AccessibleObjectFromWindow(h, (DWORD)-4 /* OBJID_CLIENT */, IID_IAccessible, (void **)&acc) < 0 || !acc) return 0;
    RECT wr; GetWindowRect(h, &wr);
    int ww = wr.right - wr.left, wh = wr.bottom - wr.top, found = 0; long long bestArea = 0;
    VARIANT kids[32]; long got = 0;
    AccessibleChildren(acc, 0, 32, kids, &got);
    for (long i = 0; i < got; i++) {
        long x = 0, y = 0, w = 0, hh = 0;
        VARIANT self; memset(&self, 0, sizeof self); self.vt = 3;   /* CHILDID_SELF */
        if (kids[i].vt == 9 /* VT_DISPATCH */ && kids[i].u.p) {
            IAcc *d = (IAcc *)kids[i].u.p, *ch = 0;
            if (d->v->QueryInterface(d, IID_IAccessible, (void **)&ch) >= 0 && ch) {
                if (ch->v->accLocation(ch, &x, &y, &w, &hh, self) < 0) w = 0;
                ch->v->Release(ch);
            }
        } else if (kids[i].vt == 3) {
            VARIANT id = self; id.u.lVal = kids[i].u.lVal;
            if (acc->v->accLocation(acc, &x, &y, &w, &hh, id) < 0) w = 0;
        }
        VariantClear(&kids[i]);
        if (w <= 0 || hh <= 0 || (w >= ww * 9 / 10 && hh >= wh * 9 / 10)) continue;
        if ((long long)w * hh <= bestArea) continue;
        bestArea = (long long)w * hh; found = 1;
        /* relative to the window, without the part of the shadow that hangs outside it */
        out->left = x - wr.left; out->top = y - wr.top; out->right = out->left + w; out->bottom = out->top + hh;
        if (out->left < 0) out->left = 0;
        if (out->top < 0) out->top = 0;
        if (out->right > ww) out->right = ww;
        if (out->bottom > wh) out->bottom = wh;
    }
    acc->v->Release(acc);
    return found && out->right > out->left && out->bottom > out->top;
}

static void weProc(HANDLE hk, DWORD ev, HWND h, long obj, long child, DWORD tid, DWORD t) {
    (void)hk; (void)tid; (void)t;
    if (obj != 0 || child != 0 || !h || !classIs(h, L"Windows.UI.Core.CoreWindow")) return;
    DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
    int k = hostOf(pid);
    if (k < 0) return;
    if (ev == 0x8017) { if (h == g_bound) g_bound = 0; return; }       /* flyout closed */
    if (!g_active) return;
    RECT r; GetWindowRect(h, &r);
    int w = r.right - r.left, hh = r.bottom - r.top, monW = g_monR - g_monL, monH = g_monB - g_monT;
    if (w <= 0 || hh <= 0) return;
    RECT whole = {0, 0, w, hh};
    int canvas = w >= monW * 9 / 10 && hh >= monH * 9 / 10;
    if (k != H_SHELL) {                                                 /* Start / search: centered on the clock */
        if (!canvas) { place(h, &r, &whole, g_mid); return; }
        if (k != H_START) return;
        /* measured again each time it opens: the menu can be resized */
        if (!g_startMenuOk || ev == 0x8018 /* UNCLOAKED */) { RECT m; if (startMenuRect(h, &m)) { g_startMenu = m; g_startMenuOk = 1; } }
        if (g_startMenuOk) place(h, &r, &g_startMenu, g_mid);
        return;
    }
    if (h != g_bound) {
        /* only a flyout opened by a click on the tray or clock moves (never toasts or Action Center) */
        if (!g_anchorSet || GetTickCount() - g_anchorTick > 1500 || canvas || hh > monH * 3 / 4) return;
        int thick = g_vert ? g_barR - g_barL : g_barB - g_barT, dist;
        if (g_vert) dist = r.left >= g_barR ? r.left - g_barR : r.right <= g_barL ? g_barL - r.right : 0;
        else        dist = r.top >= g_barB ? r.top - g_barB : r.bottom <= g_barT ? g_barT - r.bottom : 0;
        if (dist > 2 * thick) return;                                   /* not (yet) at the bar */
        g_bound = h; g_boundPos = g_anchor; g_anchorSet = 0;
    }
    place(h, &r, &whole, g_boundPos);
}

static DWORD flyThreadProc(void *p) {
    (void)p;
    unsigned char msg[48];
    PeekMessageW(msg, 0, 0, 0, 0);          /* create this thread's message queue */
    CoInitializeEx(0, 2 /* APARTMENTTHREADED */);   /* measuring the Start menu goes through accessibility (COM) */
    /* any process: finds the hosts (also after they restart); per host, LOCATIONCHANGE / CLOAKED */
    g_globHook[0] = SetWinEventHook(0x8002, 0x8002 /* SHOW */,      0, weProc, 0, 0, 0);
    g_globHook[1] = SetWinEventHook(0x8018, 0x8018 /* UNCLOAKED */, 0, weProc, 0, 0, 0);
    for (HWND h = FindWindowExW(0, 0, L"Windows.UI.Core.CoreWindow", 0); h; h = FindWindowExW(0, h, L"Windows.UI.Core.CoreWindow", 0)) {
        DWORD pid = 0; GetWindowThreadProcessId(h, &pid); hostOf(pid);
    }
    g_flyReady = 1;
    while (GetMessageW(msg, 0, 0, 0) > 0)      /* out-of-context events are delivered in here */
        if (*(UINT *)(msg + 8) == FLY_PLACE)    /* bar laid out: put the (hidden) Start window in place now */
            for (HWND h = FindWindowExW(0, 0, L"Windows.UI.Core.CoreWindow", 0); h; h = FindWindowExW(0, h, L"Windows.UI.Core.CoreWindow", 0)) {
                DWORD pid = 0; GetWindowThreadProcessId(h, &pid);
                if (hostOf(pid) == H_START) weProc(0, 0x8018 /* as if opened: measure */, h, 0, 0, 0, 0);
            }
    for (int k = 0; k < NHOST; k++) {
        for (int e = 0; e < 2; e++) { if (g_hostHook[k][e]) UnhookWinEvent(g_hostHook[k][e]); g_hostHook[k][e] = 0; }
        g_hostPid[k] = 0;
    }
    for (int e = 0; e < 2; e++) { if (g_globHook[e]) UnhookWinEvent(g_globHook[e]); g_globHook[e] = 0; }
    g_bound = 0;
    CoUninitialize();
    return 0;
}
static void startFlyThread(void) {
    if (g_flyThread) return;
    g_flyReady = 0;
    g_flyThread = CreateThread(0, 0, flyThreadProc, 0, 0, &g_flyTid);
    for (int i = 0; i < 200 && g_flyThread && !g_flyReady; i++) Sleep(5);
}
static void stopFlyThread(void) {
    if (!g_flyThread) return;
    PostThreadMessageW(g_flyTid, WM_QUIT, 0, 0);
    WaitForSingleObject(g_flyThread, 3000);
    CloseHandle(g_flyThread); g_flyThread = 0; g_flyTid = 0;
}

/* a click on a tray icon or the clock: remember its center, the flyout it opens is aligned to it */
static void noteClick(Child *c, LPARAM l) {
    RECT r;
    if (c->toolbar) {
        POINT p = { (short)(l & 0xFFFF), (short)((l >> 16) & 0xFFFF) };
        int i = (int)CallWindowProcW(c->old, c->h, TB_HITTEST, 0, (LPARAM)&p);
        if (i < 0 || !CallWindowProcW(c->old, c->h, TB_GETITEMRECT, (WPARAM)i, (LPARAM)&r)) return;
        MapWindowPoints(c->h, 0, (POINT *)&r, 2);
    } else GetWindowRect(c->h, &r);
    g_anchor = g_last.vert ? (r.top + r.bottom) / 2 : (r.left + r.right) / 2;
    g_anchorTick = GetTickCount();
    g_anchorSet = 1;
}

/* ------------------------------------------------------------------ relayout */
static void setMirror(HWND h, int on);
static void mirrorAll(int on) {         /* only a horizontal bar is mirrored */
    if (on == g_mirrored) return;
    g_mirrored = on;
    for (int i = 0; i < g_n; i++) if (g_c[i].mirror) setMirror(g_c[i].h, on);
}
static void relayout(void) {
    if (g_enabled && g_measureDirty) { measureTasks(); g_measureDirty = 0; }
    g_cur = calc();                     /* once: explorer's wanted positions do not change during this pass */
    mirrorAll(g_cur.active && !g_cur.vert);
    flipTasks(g_cur.active && g_cur.vert);
    int oldestFirst = g_cur.active && g_cur.vert;
    if (oldestFirst != g_oldestFirst) { g_oldestFirst = oldestFirst; reorderTray(); }   /* also back to explorer's order when off */
    g_inRelayout = 1;
    for (int i = 0; i < g_n; i++)       /* re-send explorer's own wanted positions; childProc transforms them */
        if (g_c[i].kind != K_NONE)
            SetWindowPos(g_c[i].h, 0, g_c[i].x, g_c[i].y, g_c[i].cx, g_c[i].cy, SWP_NOZORDER | SWP_NOACTIVATE);
    g_last = g_cur;
    setRegion(&g_last);
    g_inRelayout = 0;
    snapshot();
    static int lastEdge = -1;           /* moved to another edge: Start's menu sits elsewhere in its canvas */
    if (g_active && g_edge != lastEdge) { lastEdge = g_edge; g_startMenuOk = 0; if (g_flyTid) PostThreadMessageW(g_flyTid, FLY_PLACE, 0, 0); }
}

/* task buttons may have changed: measure once the burst is over (opening a window fires several events) */
static void measureTimer(HWND h, UINT m, unsigned long long id, DWORD t) {
    (void)h; (void)m; (void)id; (void)t;
    KillTimer(g_tray, TIMER_MEASURE);
    if (g_enabled && measureTasks()) relayout();
}
static void buttonsChanged(int ms) { if (g_enabled) SetTimer(g_tray, TIMER_MEASURE, ms, measureTimer); }
static void tlEvent(HANDLE hk, DWORD ev, HWND h, long obj, long child, DWORD tid, DWORD t) {
    (void)hk; (void)ev; (void)obj; (void)child; (void)tid; (void)t;
    if (h == g_taskList) buttonsChanged(15);
}

/* ------------------------------------------------------------------ window procs */
static void setMirror(HWND h, int on) {
    LONG_PTR ex = GetWindowLongPtrW(h, GWL_EXSTYLE), want = on ? ex | WS_EX_LAYOUTRTL : ex & ~(LONG_PTR)WS_EX_LAYOUTRTL;
    if (want == ex) return;
    SetWindowLongPtrW(h, GWL_EXSTYLE, want);
    SetWindowPos(h, 0, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    InvalidateRect(h, 0, 1);
}

static LRESULT childProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    Child *c = find(h);
    if (!c) return DefWindowProcW(h, m, w, l);
    /* explorer resizes the task list inside its parent on its own (for scroll arrows, while it lays out a
       new button): measure again once it settles, or a passing state would stick */
    if (m == WM_WINDOWPOSCHANGED && h == g_taskList && g_enabled && !(((WINDOWPOS *)l)->flags & SWP_NOSIZE)) buttonsChanged(15);
    if (m == WM_WINDOWPOSCHANGING && c->kind != K_NONE) {
        WINDOWPOS *wp = (WINDOWPOS *)l;
        if (!(wp->flags & SWP_NOMOVE)) { c->x = wp->x; c->y = wp->y; }
        if (!(wp->flags & SWP_NOSIZE)) { c->cx = wp->cx; c->cy = wp->cy; }
        if (g_enabled) {
            Layout L = g_inRelayout ? g_cur : calc();
            apply(c, &L, wp);
            if (!g_inRelayout && changed(&L, &g_last)) post();
        }
    } else if (h == g_taskList && g_vflip) {
        if (m == WM_PAINT) return paintFlipped(c, h);
        /* mouse messages in client coordinates (not the wheel's screen ones): back to explorer's rows */
        if ((m >= 0x0200 && m <= 0x020D && m != 0x020A /* WM_MOUSEWHEEL */) || m == 0x02A1 /* WM_MOUSEHOVER */) {
            RECT rc; GetClientRect(h, &rc);
            int y = toNative((short)((l >> 16) & 0xFFFF), rc.bottom);
            l = (LPARAM)(DWORD)((l & 0xFFFF) | ((DWORD)(unsigned short)y << 16));
        }
    } else if (m == WM_PAINT && c->mirror && g_mirrored) {
        /* a mirrored DC also flips every bitmap drawn into it: keep the icons the right way round */
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(h, &ps);
        SetLayout(dc, 1 /* LAYOUT_RTL */ | 8 /* LAYOUT_BITMAPORIENTATIONPRESERVED */);
        LRESULT r = CallWindowProcW(c->old, h, WM_PAINT, (WPARAM)dc, 0);
        EndPaint(h, &ps);
        return r;
    } else if (m == WM_LBUTTONDOWN && g_enabled && (c->toolbar || c->kind == K_CLOCK)) {
        noteClick(c, l);
    } else if (c->order && g_enabled && !g_reordering && !g_reorderPosted &&
               (m == TB_INSERTBUTTONW || m == TB_ADDBUTTONSW || m == TB_DELETEBUTTON || m == TB_MOVEBUTTON)) {
        g_reorderPosted = 1;                            /* once explorer is done with the icon(s): one pass per burst */
        PostMessageW(g_tray, g_msgReorder, 0, 0);
    }
    return CallWindowProcW(c->old, h, m, w, l);
}

static DWORD unloadThread(void *p) { (void)p; Sleep(1000); FreeLibraryAndExitThread(g_self, 0); return 0; }

static void enable(int gapDip) {
    if (gapDip > 0 && gapDip <= 2000) g_gapDip = gapDip;
    if (!g_enabled) {
        g_enabled = 1;
        startFlyThread();
        /* window opened/closed: shell notifications; pinned/unpinned: task list events */
        g_msgShell = RegisterWindowMessageW(L"SHELLHOOK");
        RegisterShellHookWindow(g_tray);
        if (g_taskList) g_tlHook = SetWinEventHook(0x8000 /* CREATE */, 0x8001 /* DESTROY */, 0, tlEvent, GetCurrentProcessId(), g_trayTid, 0);
        g_nRank = 0; reorderTray();     /* the icons there now keep explorer's order */
        hookRegion();
        startThicknessFix();
    }
    g_measureDirty = 1;
    relayout();                         /* also has the popup thread put Start in place */
    if (g_last.active) hookWorkArea();
}

static void uninstall(void) {
    KillTimer(g_tray, TIMER_MEASURE);
    if (g_tlHook) { UnhookWinEvent(g_tlHook); g_tlHook = 0; }
    DeregisterShellHookWindow(g_tray); g_msgShell = 0;
    g_enabled = 0; g_active = 0;
    stopThicknessFix();
    stopFlyThread();
    relayout();                         /* everything back where explorer wants it, unmirrored, unflipped, region removed */
    for (int i = g_n - 1; i >= 0; i--) SetWindowLongPtrW(g_c[i].h, GWLP_WNDPROC, (LONG_PTR)g_c[i].old);
    SetWindowLongPtrW(g_tray, GWLP_WNDPROC, (LONG_PTR)g_trayOld);
    unhookWorkArea();
    unhookCoords();
    unhookRegion();
    g_nOrderTb = 0; g_nRank = 0; g_spiGaveUp = 0;
    g_n = 0; g_installed = 0;
    HANDLE t = CreateThread(0, 0, unloadThread, 0, 0, 0);   /* drop the reference taken at install */
    if (t) CloseHandle(t);
}

static LRESULT trayProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == g_msgConfig) { enable((int)w); return MAGIC; }
    if (m == g_msgUninstall) { uninstall(); return MAGIC; }
    if (m == g_msgPing) return g_enabled ? MAGIC : 0;
    if (m == g_msgRelayout) { g_posted = 0; if (g_installed) relayout(); return 0; }
    if (m == g_msgReorder) { g_reorderPosted = 0; if (g_enabled) reorderTray(); return 0; }
    if (g_msgShell && m == g_msgShell) {                /* registered by us, not explorer: ours only */
        if (w == 1 /* CREATED */ || w == 2 /* DESTROYED */ || w == 13 /* REPLACED */) buttonsChanged(15);
        return 0;
    }
    if (m == WM_ENTERSIZEMOVE && g_fixFrom) widthOk();  /* moved / resized by hand: explorer sizes it right */
    if (m == WM_WINDOWPOSCHANGED) g_wpcDepth++;
    LRESULT r = CallWindowProcW(g_trayOld, h, m, w, l);
    if (m == WM_WINDOWPOSCHANGED) g_wpcDepth--;
    if (!g_enabled) return r;
    if (m == WM_WINDOWPOSCHANGING) fixThickness((WINDOWPOS *)l);
    if (m == WM_WINDOWPOSCHANGING && g_last.active) {
        /* With the full-screen work area a maximized window covers the whole monitor, so Windows reports it
           as a fullscreen ("rude") app and explorer drops the bar behind it (its own folder windows are
           exempt). Keep the bar on top of maximized windows; real fullscreen apps (games, F11, video) are
           not maximized, or have no frame at all, and still cover it. */
        WINDOWPOS *wp = (WINDOWPOS *)l;
        HWND f = GetForegroundWindow();
        if (!(wp->flags & SWP_NOZORDER) && wp->after != (HWND)-1 /* HWND_TOPMOST */ && f && f != g_tray && IsZoomed(f) &&
            (GetWindowLongPtrW(f, -16 /* GWL_STYLE */) & (0x00C00000 /* WS_CAPTION */ | 0x00040000 /* WS_THICKFRAME */)))
            wp->after = (HWND)-1;
    }
    if (m == WM_WINDOWPOSCHANGED && !g_inRelayout) {
        RECT rc; GetClientRect(g_tray, &rc);
        static RECT seen;               /* size: icon size / DPI / moved to another edge */
        if (rc.right != seen.right || rc.bottom != seen.bottom) { seen = rc; g_measureDirty = 1; post(); buttonsChanged(300); }
        snapshot();
    } else if (m == WM_DISPLAYCHANGE || m == WM_DPICHANGED) {
        g_measureDirty = 1; post();
    } else if (m == WM_SETTINGCHANGE && l && wcsEq((const WCHAR *)l, L"TraySettings")) {
        buttonsChanged(300);            /* e.g. combine buttons: their width changes, the bar's size does not */
    }
    return r;
}

/* ------------------------------------------------------------------ install */
static Child *add(HWND h, HWND parent, int k) {
    if (g_n >= 48) return 0;
    Child *c = &g_c[g_n++]; memset(c, 0, sizeof *c);
    RECT r; GetWindowRect(h, &r); MapWindowPoints(0, parent, (POINT *)&r, 2);
    c->h = h; c->kind = k; c->x = r.left; c->y = r.top; c->cx = r.right - r.left; c->cy = r.bottom - r.top;
    return c;
}

static void install(void) {
    g_tray = FindWindowW(L"Shell_TrayWnd", 0);
    if (!g_tray || GetWindowThreadProcessId(g_tray, 0) != GetCurrentThreadId()) return;
    g_installed = 1;
    g_trayTid = GetCurrentThreadId();
    WCHAR path[520]; GetModuleFileNameW(g_self, path, 520); LoadLibraryW(path);   /* stay loaded after the hook is gone */
    g_msgConfig = RegisterWindowMessageW(MSG_CONFIG);
    g_msgUninstall = RegisterWindowMessageW(MSG_UNINSTALL);
    g_msgPing = RegisterWindowMessageW(MSG_PING);
    g_msgRelayout = RegisterWindowMessageW(L"Win10Midbar.Relayout");
    g_msgReorder = RegisterWindowMessageW(L"Win10Midbar.Reorder");

    HWND rebar = 0, tn = 0;
    for (HWND h = GetWindow(g_tray, GW_CHILD); h; h = GetWindow(h, GW_HWNDNEXT)) {
        int k = classIs(h, L"ReBarWindow32") ? K_REBAR : classIs(h, L"TrayNotifyWnd") ? K_TN : K_HIDE;
        if (!add(h, g_tray, k)) break;
        if (k == K_REBAR) rebar = h;
        if (k == K_TN) tn = h;
    }
    Child *rb = rebar ? find(rebar) : 0;
    RECT bc; GetClientRect(g_tray, &bc);
    int v = bc.bottom > bc.right;           /* before the task area along the bar: Start, search, task view */
    for (int i = 0; i < g_n && rb; i++) if (g_c[i].kind == K_HIDE && POS(&g_c[i], v) < POS(rb, v)) g_c[i].kind = K_LEFT;
    HWND sw = rebar ? FindWindowExW(rebar, 0, L"MSTaskSwWClass", 0) : 0;
    g_taskList = sw ? FindWindowExW(sw, 0, L"MSTaskListWClass", 0) : 0;
    if (g_taskList) { Child *c = add(g_taskList, sw, K_NONE); if (c) c->mirror = 1; }
    for (HWND h = tn ? GetWindow(tn, GW_CHILD) : 0; h; h = GetWindow(h, GW_HWNDNEXT)) {
        Child *c = add(h, tn, classIs(h, L"TrayClockWClass") ? K_CLOCK : K_ITEM);
        if (!c) break;
        if (classIs(h, L"ToolbarWindow32")) {                                         /* system icons */
            c->mirror = c->toolbar = 1;
            if (g_nOrderTb < 4) { c->order = 1; g_orderTb[g_nOrderTb++] = h; }
        }
        if (classIs(h, L"SysPager"))                                                  /* user (and, on most builds, system) icons */
            for (HWND t = GetWindow(h, GW_CHILD); t; t = GetWindow(t, GW_HWNDNEXT))
                if (classIs(t, L"ToolbarWindow32")) {
                    Child *d = add(t, h, K_NONE);
                    if (d) { d->mirror = d->toolbar = 1; if (g_nOrderTb < 4) { d->order = 1; g_orderTb[g_nOrderTb++] = t; } }
                }
    }
    for (int i = 0; i < g_n; i++) g_c[i].old = (WNDPROC)SetWindowLongPtrW(g_c[i].h, GWLP_WNDPROC, (LONG_PTR)childProc);
    g_trayOld = (WNDPROC)SetWindowLongPtrW(g_tray, GWLP_WNDPROC, (LONG_PTR)trayProc);
}

__declspec(dllexport) LRESULT GetMsgProc(int code, WPARAM w, LPARAM l) {
    if (code >= 0 && !g_installed) install();
    return CallNextHookEx(0, code, w, l);
}

#else
/* ================================================================== win10_midbar.exe */
/* win10_midbar.exe [gap] | off        (enable.bat / disable.bat: also add / remove it from Windows startup)
   gap = width of the middle section holding the clock, in DIPs (default 256).
   Loads the hook (the half of this file above, embedded as hook.dll) into explorer's taskbar thread; it
   stays active after this program exits, until "off" or an explorer restart. Enabling while active does
   nothing. Started with Windows, it first waits for explorer to build the taskbar.
   Works with the taskbar on any edge. The first launch on a machine applies the default taskbar settings
   (top edge, small icons ...; explorer restarted if anything changed), later launches leave them alone.
   While active all tray icons are always shown (no ^ overflow button), so the icon row only ever grows. */

/* Windows only accepts a DLL file as the module of a hook into another process: it is written to
   %LOCALAPPDATA%\win10_midbar\hook-<checksum>.dll */
__asm__(".section .rdata,\"dr\"\n.globl g_dll\ng_dll:\n.incbin \"hook.dll\"\n.globl g_dllEnd\ng_dllEnd:\n.text\n");
extern const unsigned char g_dll[], g_dllEnd[];

static int append(WCHAR *d, int n, const WCHAR *s) { while (*s) d[n++] = *s++; d[n] = 0; return n; }

static HMODULE loadEmbeddedDll(void) {
    WCHAR dir[600], path[600];
    DWORD n = GetEnvironmentVariableW(L"LOCALAPPDATA", dir, 500);
    if (!n || n >= 500) return 0;
    n = append(dir, n, L"\\win10_midbar");
    CreateDirectoryW(dir, 0);
    unsigned h = 2166136261u; unsigned long long len = g_dllEnd - g_dll;
    for (unsigned long long i = 0; i < len; i++) h = (h ^ g_dll[i]) * 16777619u;
    WCHAR name[24]; int k = append(name, 0, L"hook-");
    for (int i = 7; i >= 0; i--) { unsigned v = (h >> (i * 4)) & 15; name[k++] = (WCHAR)(v < 10 ? '0' + v : 'a' + v - 10); }
    append(name, k, L".dll");

    /* remove DLLs of older builds (one still loaded in explorer just stays until it unloads) */
    append(path, append(path, 0, dir), L"\\hook-*.dll");
    unsigned char fd[600];                  /* WIN32_FIND_DATAW, cFileName at offset 44 */
    HANDLE f = FindFirstFileW(path, fd);
    if (f != (HANDLE)-1) {
        do {
            const WCHAR *fn = (const WCHAR *)(fd + 44);
            int same = 1; for (int i = 0; same && (fn[i] || name[i]); i++) same = fn[i] == name[i];
            if (!same) { int m = append(path, append(path, 0, dir), L"\\"); append(path, m, fn); DeleteFileW(path); }
        } while (FindNextFileW(f, fd));
        FindClose(f);
    }

    append(path, append(path, append(path, 0, dir), L"\\"), name);
    if (GetFileAttributesW(path) == 0xFFFFFFFF) {
        HANDLE o = CreateFileW(path, 0x40000000 /* GENERIC_WRITE */, 0, 0, 2 /* CREATE_ALWAYS */, 0x80, 0);
        if (o == (HANDLE)-1) return 0;
        DWORD w = 0; WriteFile(o, g_dll, (DWORD)len, &w, 0); CloseHandle(o);
        if (w != len) { DeleteFileW(path); return 0; }
    }
    return LoadLibraryW(path);
}

/* "Always show all icons in the notification area" (EnableAutoTray = 0). The user's own value is kept
   in HKCU\Software\win10_midbar while active and put back by "off". */
static const WCHAR EXPL[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer";
static const WCHAR OURS[] = L"Software\\win10_midbar";
static void broadcastTraySettings(void) {
    unsigned long long r;
    SendMessageTimeoutW((HWND)0xFFFF, WM_SETTINGCHANGE, 0, (LPARAM)L"TraySettings", SMTO_ABORTIFHUNG, 2000, &r);
}
static void showAllTrayIcons(void) {
    DWORD v = 1, sz = 4, saved, ssz = 4;
    if (RegGetValueW(HKCU, EXPL, L"EnableAutoTray", 0x10 /* RRF_RT_DWORD */, 0, &v, &sz) != 0) v = 1;
    if (RegGetValueW(HKCU, OURS, L"OrigEnableAutoTray", 0x10, 0, &saved, &ssz) != 0)
        RegSetKeyValueW(HKCU, OURS, L"OrigEnableAutoTray", 4 /* REG_DWORD */, &v, 4);
    if (v != 0) { DWORD z = 0; RegSetKeyValueW(HKCU, EXPL, L"EnableAutoTray", 4, &z, 4); broadcastTraySettings(); }
}
static void restoreTrayIcons(void) {
    DWORD saved, ssz = 4;
    if (RegGetValueW(HKCU, OURS, L"OrigEnableAutoTray", 0x10, 0, &saved, &ssz) != 0) return;
    RegSetKeyValueW(HKCU, EXPL, L"EnableAutoTray", 4, &saved, 4);
    RegDeleteKeyValueW(HKCU, OURS, L"OrigEnableAutoTray");
    broadcastTraySettings();
}

/* First launch on a machine only (marker HKCU\Software\win10_midbar\DefaultsApplied): the taskbar settings
   this bar was set up with. Later launches leave them alone, so the normal Windows settings rule. */
#define ADV L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced"
static const struct { const WCHAR *key, *name; DWORD val; } DEFAULTS[] = {
    { ADV, L"TaskbarSmallIcons", 1 },              /* small taskbar buttons */
    { ADV, L"TaskbarGlomLevel", 0 },               /* always combine, hide labels */
    { ADV, L"ShowTaskViewButton", 0 },
    { ADV, L"ShowCortanaButton", 0 },
    { ADV, L"TaskbarAnimations", 0 },
    { ADV, L"TaskbarBadges", 0 },
    { ADV, L"TaskbarSizeMove", 0 },                /* taskbar locked */
    { ADV, L"MMTaskbarEnabled", 0 },               /* taskbar on the main display only */
    { ADV, L"ShowSecondsInSystemClock", 0 },
    { ADV L"\\People", L"PeopleBand", 0 },
    { L"Software\\Microsoft\\Windows\\CurrentVersion\\Search", L"SearchboxTaskbarMode", 0 },          /* no search box */
    { L"Software\\Microsoft\\Windows\\CurrentVersion\\Feeds", L"ShellFeedsTaskbarViewMode", 2 },      /* no news and interests */
    { L"Software\\Microsoft\\Windows\\CurrentVersion\\PenWorkspace", L"PenWorkspaceButtonDesiredVisibility", 0 },
    { L"Software\\Microsoft\\TabletTip\\1.7", L"TipbandDesiredVisibility", 0 },                       /* no touch keyboard button */
    { L"Software\\Microsoft\\Windows\\CurrentVersion\\PushNotifications", L"ToastEnabled", 0 },        /* no notification toasts */
};
static const WCHAR STUCK[] = L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\StuckRects3";
static int applyFirstLaunchDefaults(void) {     /* returns 1 when explorer must restart to pick them up */
    DWORD done = 0, sz = 4;
    if (RegGetValueW(HKCU, OURS, L"DefaultsApplied", 0x10, 0, &done, &sz) == 0 && done) return 0;
    int changed = 0;
    for (unsigned i = 0; i < sizeof DEFAULTS / sizeof DEFAULTS[0]; i++) {
        DWORD v = 0, vs = 4;
        if (RegGetValueW(HKCU, DEFAULTS[i].key, DEFAULTS[i].name, 0x10, 0, &v, &vs) == 0 && v == DEFAULTS[i].val) continue;
        RegSetKeyValueW(HKCU, DEFAULTS[i].key, DEFAULTS[i].name, 4 /* REG_DWORD */, &DEFAULTS[i].val, 4);
        changed = 1;
    }
    /* StuckRects3\Settings: byte 8 bit 0 = auto-hide (off), byte 12 = edge (0 left, 1 top, 2 right, 3 bottom: top) */
    unsigned char b[256]; DWORD bs = sizeof b;
    if (RegGetValueW(HKCU, STUCK, L"Settings", 0x08 /* RRF_RT_REG_BINARY */, 0, b, &bs) == 0 && bs >= 16 && ((b[8] & 1) || b[12] != 1)) {
        b[8] &= ~1; b[12] = 1;
        RegSetKeyValueW(HKCU, STUCK, L"Settings", 3 /* REG_BINARY */, b, bs); changed = 1;
    }
    DWORD one = 1; RegSetKeyValueW(HKCU, OURS, L"DefaultsApplied", 4, &one, 4);
    return changed;
}

/* a GUI-subsystem exe (no console flash on double-click); messages go to the terminal it was started from */
static void out(const char *s) {
    static HANDLE con; static int tried;
    if (!tried) { tried = 1; if (AttachConsole((DWORD)-1 /* ATTACH_PARENT_PROCESS */))
        con = CreateFileW(L"CONOUT$", 0x40000000, 2 /* FILE_SHARE_WRITE */, 0, 3 /* OPEN_EXISTING */, 0, 0); }
    if (!con || con == (HANDLE)-1) return;
    DWORD n = 0, w; while (s[n]) n++; WriteFile(con, s, n, &w, 0);
}

/* the taskbar, once explorer has built it: with 'all', also the windows the hook takes over at install
   (task list, tray icon toolbar). Explorer creates them all within a few hundred ms of the bar itself;
   the icons and buttons that follow are handled by the hook as they come. */
static HWND findTray(int all) {
    HWND t = FindWindowW(L"Shell_TrayWnd", 0), n = t ? FindWindowExW(t, 0, L"TrayNotifyWnd", 0) : 0;
    HWND rb = n ? FindWindowExW(t, 0, L"ReBarWindow32", 0) : 0;
    if (!rb || !FindWindowExW(n, 0, L"TrayClockWClass", 0)) return 0;
    if (!all) return t;
    HWND sw = FindWindowExW(rb, 0, L"MSTaskSwWClass", 0), pg = FindWindowExW(n, 0, L"SysPager", 0);
    return sw && FindWindowExW(sw, 0, L"MSTaskListWClass", 0) && pg && FindWindowExW(pg, 0, L"ToolbarWindow32", 0) ? t : 0;
}
/* at sign-in this starts before explorer: wait for the taskbar, checking often so the bar is centered
   before it is first seen. A build without some of those windows is taken as it is after a few seconds. */
static HWND waitTray(DWORD ms) {
    DWORD start = GetTickCount(), partial = 0;
    for (;;) {
        HWND t = findTray(1);
        if (t) return t;
        DWORD now = GetTickCount();
        if (!findTray(0)) partial = 0;
        else if (!partial) partial = now;
        else if (now - partial > 3000) return findTray(0);
        if (now - start > ms) return 0;
        Sleep(5);
    }
}

static HWND restartExplorer(HWND tray) {
    out("Applying the default taskbar settings (restarting explorer)...\n");
    /* explorer saves its position on a normal exit, so end it hard; it re-reads the setting on start */
    DWORD pid = 0; GetWindowThreadProcessId(tray, &pid);
    HANDLE p = OpenProcess(0x0001 /* TERMINATE */ | 0x00100000 /* SYNCHRONIZE */, 0, pid);
    if (!p) { out("Could not restart explorer.\n"); return 0; }
    TerminateProcess(p, 1);
    WaitForSingleObject(p, 5000);
    CloseHandle(p);
    Sleep(2000);
    if (!FindWindowW(L"Shell_TrayWnd", 0)) {   /* Windows may already have restarted the shell by itself */
        unsigned char si[104]; memset(si, 0, sizeof si); *(DWORD *)si = sizeof si;
        struct { HANDLE hp, ht; DWORD pid, tid; } pi;
        WCHAR cmd[] = L"explorer.exe";
        if (CreateProcessW(0, cmd, 0, 0, 0, 0, 0, 0, si, &pi)) { CloseHandle(pi.hp); CloseHandle(pi.ht); }
    }
    return waitTray(15000);
}

void mainEntry(void) {
    WCHAR *p = GetCommandLineW();
    if (*p == '"') { p++; while (*p && *p != '"') p++; if (*p) p++; } else while (*p && *p != ' ') p++;
    while (*p == ' ') p++;

    int off = *p == 'o' || *p == 'O';
    HWND tray = off ? findTray(0) : waitTray(5 * 60 * 1000);   /* at sign-in explorer may still be starting */
    if (!tray) { out("Taskbar not found.\n"); ExitProcess(1); }
    unsigned long long res = 0;

    if (off) {
        SendMessageTimeoutW(tray, RegisterWindowMessageW(MSG_UNINSTALL), 0, 0, SMTO_ABORTIFHUNG, 3000, &res);
        restoreTrayIcons();
        out(res == MAGIC ? "Taskbar restored.\n" : "Was not active.\n");
        ExitProcess(0);
    }
    SendMessageTimeoutW(tray, RegisterWindowMessageW(MSG_PING), 0, 0, SMTO_ABORTIFHUNG, 2000, &res);
    if (res == MAGIC) { out("Already active (run \"win10_midbar off\" first to reload).\n"); ExitProcess(0); }

    unsigned gap = 0;
    while (*p >= '0' && *p <= '9') gap = gap * 10 + (*p++ - '0');
    if (!gap) gap = 256;

    int restart = applyFirstLaunchDefaults();
    showAllTrayIcons();
    if (restart) {
        tray = restartExplorer(tray);
        if (!tray) { out("Taskbar did not come back.\n"); ExitProcess(1); }
    }

    HMODULE mod = loadEmbeddedDll();
    HOOKPROC proc = mod ? (HOOKPROC)GetProcAddress(mod, "GetMsgProc") : 0;
    if (!proc) { out("Could not write or load the hook DLL.\n"); ExitProcess(1); }
    HHOOK hook = SetWindowsHookExW(WH_GETMESSAGE, proc, mod, GetWindowThreadProcessId(tray, 0));
    if (!hook) { char m[64]; wsprintfA(m, "SetWindowsHookEx failed (error %lu).\n", GetLastError()); out(m); ExitProcess(1); }
    UINT msg = RegisterWindowMessageW(MSG_CONFIG);
    res = 0;
    DWORD t0 = GetTickCount();
    do {                                    /* the hook installs itself on the next posted message */
        PostMessageW(tray, WM_NULL, 0, 0);
        Sleep(10);                          /* time to pick it up: a sent message would be handled first */
        SendMessageTimeoutW(tray, msg, gap, 0, SMTO_ABORTIFHUNG, 1000, &res);
    } while (res != MAGIC && GetTickCount() - t0 < 10000);
    UnhookWindowsHookEx(hook);
    out(res == MAGIC ? "Taskbar centered. Run \"win10_midbar off\" to restore.\n" : "Hook did not respond.\n");
    ExitProcess(res == MAGIC ? 0 : 1);
}
#endif
