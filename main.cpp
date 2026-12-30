#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#define NOMINMAX
#include <windows.h>
#include <psapi.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cstdint>
#include <string>
#include <vector>
#include <deque>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <functional>

static const double PI = 3.14159265358979323846;

struct U {
    static std::string trim(const std::string& s) {
        size_t a = 0;
        while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) a++;
        size_t b = s.size();
        while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) b--;
        return s.substr(a, b - a);
    }

    static std::string low(const std::string& s) {
        std::string r = s;
        for (size_t i = 0; i < r.size(); i++) {
            if (r[i] >= 'A' && r[i] <= 'Z') r[i] = (char)(r[i] - 'A' + 'a');
        }
        return r;
    }

    static std::vector<std::string> split(const std::string& s) {
        std::vector<std::string> out;
        std::string cur;
        bool q = false;
        for (size_t i = 0; i < s.size(); i++) {
            char c = s[i];
            if (c == '"') {
                q = !q;
                continue;
            }
            if (!q && (c == ' ' || c == '\t')) {
                if (!cur.empty()) {
                    out.push_back(cur);
                    cur.clear();
                }
            } else {
                cur.push_back(c);
            }
        }
        if (!cur.empty()) out.push_back(cur);
        return out;
    }

    static bool starts(const std::string& s, const std::string& pre) {
        if (pre.size() > s.size()) return false;
        return s.compare(0, pre.size(), pre) == 0;
    }

    static int clampi(int v, int lo, int hi) {
        if (v < lo) return lo;
        if (v > hi) return hi;
        return v;
    }

    static double clampd(double v, double lo, double hi) {
        if (v < lo) return lo;
        if (v > hi) return hi;
        return v;
    }

    static int toInt(const std::string& s, int def) {
        if (s.empty()) return def;
        char* end = 0;
        long v = std::strtol(s.c_str(), &end, 10);
        if (end == s.c_str()) return def;
        return (int)v;
    }

    static double toDbl(const std::string& s, double def) {
        if (s.empty()) return def;
        char* end = 0;
        double v = std::strtod(s.c_str(), &end);
        if (end == s.c_str()) return def;
        return v;
    }

    static std::string fmtUp(uint64_t sec) {
        uint64_t h = sec / 3600;
        uint64_t m = (sec % 3600) / 60;
        uint64_t s = sec % 60;
        char b[32];
        std::snprintf(b, sizeof(b), "%02u:%02u:%02u", (unsigned)h, (unsigned)m, (unsigned)s);
        return std::string(b);
    }

    static std::string fmtClock() {
        SYSTEMTIME lt{};
        GetLocalTime(&lt);
        char b[32];
        std::snprintf(b, sizeof(b), "%02u:%02u:%02u", lt.wHour, lt.wMinute, lt.wSecond);
        return std::string(b);
    }
};

struct Cfg {
    int wx = -1;
    int wy = -1;
    int ww = 720;
    int wh = 470;
    int theme = 0;
    int alpha = 244;
    int top = 0;
    int vol = 78;
    int rate = 1;
    int page = 0;
    int grid = 1;
    int sfx = 1;
    int ticks = 1;
    int audioOnly = 1;
    std::string path = "jarvis.cfg";

    void load() {
        std::ifstream f(path.c_str());
        if (!f.is_open()) return;
        std::string ln;
        while (std::getline(f, ln)) {
            ln = U::trim(ln);
            if (ln.empty() || ln[0] == '#' || ln[0] == ';') continue;
            size_t eq = ln.find('=');
            if (eq == std::string::npos) continue;
            std::string k = U::low(U::trim(ln.substr(0, eq)));
            std::string v = U::trim(ln.substr(eq + 1));
            if (k == "wx") wx = U::toInt(v, wx);
            else if (k == "wy") wy = U::toInt(v, wy);
            else if (k == "ww") ww = U::clampi(U::toInt(v, ww), 560, 1280);
            else if (k == "wh") wh = U::clampi(U::toInt(v, wh), 380, 900);
            else if (k == "theme") theme = U::clampi(U::toInt(v, theme), 0, 3);
            else if (k == "alpha") alpha = U::clampi(U::toInt(v, alpha), 150, 255);
            else if (k == "top") top = U::toInt(v, top) ? 1 : 0;
            else if (k == "vol") vol = U::clampi(U::toInt(v, vol), 0, 100);
            else if (k == "rate") rate = U::clampi(U::toInt(v, rate), -5, 5);
            else if (k == "page") page = U::clampi(U::toInt(v, page), 0, 2);
            else if (k == "grid") grid = U::toInt(v, grid) ? 1 : 0;
            else if (k == "sfx") sfx = U::toInt(v, sfx) ? 1 : 0;
            else if (k == "ticks") ticks = U::toInt(v, ticks) ? 1 : 0;
            else if (k == "audio_only") audioOnly = U::toInt(v, audioOnly) ? 1 : 0;
        }
    }

    void save() const {
        std::ofstream f(path.c_str(), std::ios::trunc);
        if (!f.is_open()) return;
        f << "wx=" << wx << "\n";
        f << "wy=" << wy << "\n";
        f << "ww=" << ww << "\n";
        f << "wh=" << wh << "\n";
        f << "theme=" << theme << "\n";
        f << "alpha=" << alpha << "\n";
        f << "top=" << top << "\n";
        f << "vol=" << vol << "\n";
        f << "rate=" << rate << "\n";
        f << "page=" << page << "\n";
        f << "grid=" << grid << "\n";
        f << "sfx=" << sfx << "\n";
        f << "ticks=" << ticks << "\n";
        f << "audio_only=" << audioOnly << "\n";
    }
};

struct Pal {
    const char* name;
    COLORREF bg;
    COLORREF pan;
    COLORREF pan2;
    COLORREF brd;
    COLORREF pri;
    COLORREF sec;
    COLORREF dim;
    COLORREF txt;
    COLORREF ok;
    COLORREF wrn;
    COLORREF bad;
    COLORREF grd;
};

static const Pal PALS[4] = {
    {
        "ARC CYAN",
        RGB(10, 14, 22), RGB(16, 23, 35), RGB(21, 30, 46), RGB(34, 62, 88),
        RGB(68, 212, 255), RGB(120, 232, 255), RGB(106, 132, 158), RGB(220, 234, 246),
        RGB(86, 232, 156), RGB(248, 198, 72), RGB(255, 96, 108), RGB(20, 32, 48)
    },
    {
        "MARK GOLD",
        RGB(18, 14, 10), RGB(28, 22, 16), RGB(38, 30, 20), RGB(84, 64, 34),
        RGB(252, 192, 68), RGB(255, 222, 128), RGB(154, 134, 102), RGB(244, 236, 218),
        RGB(122, 228, 146), RGB(255, 168, 56), RGB(255, 94, 84), RGB(34, 28, 18)
    },
    {
        "STEALTH GREEN",
        RGB(8, 16, 12), RGB(14, 26, 20), RGB(18, 34, 26), RGB(32, 76, 52),
        RGB(76, 242, 154), RGB(146, 255, 196), RGB(98, 144, 118), RGB(214, 244, 226),
        RGB(86, 244, 162), RGB(242, 210, 74), RGB(255, 92, 92), RGB(16, 36, 24)
    },
    {
        "TACTICAL RED",
        RGB(18, 10, 12), RGB(28, 16, 20), RGB(38, 22, 26), RGB(88, 38, 48),
        RGB(255, 86, 104), RGB(255, 146, 156), RGB(156, 110, 118), RGB(246, 224, 228),
        RGB(96, 228, 154), RGB(252, 188, 72), RGB(255, 68, 78), RGB(36, 18, 24)
    }
};

struct LogItem {
    std::string ts;
    int lvl;
    std::string tag;
    std::string msg;
};

struct LogBuf {
    std::deque<LogItem> rows;
    int scroll = 0;
    size_t cap = 120;

    void add(int lvl, const std::string& tag, const std::string& msg) {
        LogItem it;
        it.ts = U::fmtClock();
        it.lvl = lvl;
        it.tag = tag;
        it.msg = msg;
        rows.push_back(it);
        while (rows.size() > cap) rows.pop_front();
        if (scroll > 0) scroll = std::min(scroll, (int)rows.size() - 1);
    }

    void clear() {
        rows.clear();
        scroll = 0;
    }

    void move(int d) {
        int mx = (int)rows.size() > 1 ? (int)rows.size() - 1 : 0;
        scroll = U::clampi(scroll + d, 0, mx);
    }
};

struct Stat {
    static const int N = 96;
    double ramMb = 0.0;
    double peakMb = 0.0;
    double privMb = 0.0;
    double ramMin = 999.0;
    double ramMax = 0.0;
    double ramAvg = 0.0;
    double budgetMb = 25.0;
    double cpuPct = 0.0;
    double sysMemPct = 0.0;
    double sysTotGb = 0.0;
    double sysFreeGb = 0.0;
    DWORD handles = 0;
    uint64_t t0 = 0;
    uint64_t upSec = 0;
    uint64_t frames = 0;
    uint64_t fpsTick = 0;
    uint64_t fpsCnt = 0;
    double fps = 0.0;

    double ramH[N]{};
    double cpuH[N]{};
    int hPos = 0;
    int hLen = 0;

    uint64_t prevIdle = 0;
    uint64_t prevKern = 0;
    uint64_t prevUser = 0;
    bool hasCpu = false;

    static uint64_t ft64(const FILETIME& ft) {
        return ((uint64_t)ft.dwHighDateTime << 32) | (uint64_t)ft.dwLowDateTime;
    }

    void init() {
        t0 = GetTickCount64();
        fpsTick = t0;
        sample();
    }

    void onFrame() {
        frames++;
        fpsCnt++;
        uint64_t now = GetTickCount64();
        if (now - fpsTick >= 1000) {
            fps = (double)fpsCnt * 1000.0 / (double)(now - fpsTick);
            fpsCnt = 0;
            fpsTick = now;
        }
    }

    void sample() {
        uint64_t now = GetTickCount64();
        upSec = (now >= t0) ? (now - t0) / 1000 : 0;

        PROCESS_MEMORY_COUNTERS_EX pmc{};
        pmc.cb = sizeof(pmc);
        if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
            ramMb = (double)pmc.WorkingSetSize / 1048576.0;
            peakMb = (double)pmc.PeakWorkingSetSize / 1048576.0;
            privMb = (double)pmc.PrivateUsage / 1048576.0;
        } else {
            PROCESS_MEMORY_COUNTERS pm{};
            pm.cb = sizeof(pm);
            if (GetProcessMemoryInfo(GetCurrentProcess(), &pm, sizeof(pm))) {
                ramMb = (double)pm.WorkingSetSize / 1048576.0;
                peakMb = (double)pm.PeakWorkingSetSize / 1048576.0;
                privMb = (double)pm.PagefileUsage / 1048576.0;
            }
        }

        GetProcessHandleCount(GetCurrentProcess(), &handles);

        MEMORYSTATUSEX ms{};
        ms.dwLength = sizeof(ms);
        if (GlobalMemoryStatusEx(&ms)) {
            sysMemPct = (double)ms.dwMemoryLoad;
            sysTotGb = (double)ms.ullTotalPhys / 1073741824.0;
            sysFreeGb = (double)ms.ullAvailPhys / 1073741824.0;
        }

        FILETIME fi{}, fk{}, fu{};
        if (GetSystemTimes(&fi, &fk, &fu)) {
            uint64_t id = ft64(fi);
            uint64_t kn = ft64(fk);
            uint64_t us = ft64(fu);
            if (hasCpu) {
                uint64_t did = id - prevIdle;
                uint64_t dtot = (kn - prevKern) + (us - prevUser);
                if (dtot > 0) {
                    cpuPct = U::clampd((double)(dtot - did) * 100.0 / (double)dtot, 0.0, 100.0);
                }
            }
            prevIdle = id;
            prevKern = kn;
            prevUser = us;
            hasCpu = true;
        }

        ramH[hPos] = ramMb;
        cpuH[hPos] = cpuPct;
        hPos = (hPos + 1) % N;
        if (hLen < N) hLen++;

        if (ramMb > 0.0 && ramMb < ramMin) ramMin = ramMb;
        if (ramMb > ramMax) ramMax = ramMb;
        double sum = 0.0;
        for (int i = 0; i < hLen; i++) sum += ramH[i];
        ramAvg = hLen > 0 ? sum / hLen : ramMb;
    }

    
};

struct Cmd {
    std::string nm, ds;
    std::function<bool(const std::vector<std::string>&, std::string&)> fn;
};

struct App {
    HWND gw = 0;
    bool awk = true;
    std::string st = "STANDBY", hnt = "T: Theme | O: Top | Esc: Exit", hk = "None", last;
    int foot = 26;
    Cfg cfg;
    Stat stat;
    LogBuf log;
    HFONT f1 = 0, f2 = 0;
    std::vector<std::function<void(HWND)>> onIn, onEx, onTk;
    std::vector<std::function<bool(HWND, UINT, WPARAM, LPARAM, LRESULT*)>> onMs;
    std::vector<std::function<void(const std::string&, const std::string&)>> onEv;
    std::vector<std::function<void(HDC, const RECT&)>> onDr;
    std::vector<Cmd> cmds;
    std::function<void(const std::string&)> spk;
    std::function<bool(const std::string&, std::string&)> fb;

    const Pal& pal() const { return PALS[U::clampi(cfg.theme, 0, 3)]; }
    void emit(const std::string& e, const std::string& a = "") { for (auto& f : onEv) f(e, a); }
    void say(const std::string& m, int lv = 0, const std::string& tg = "SYS") { log.add(lv, tg, m); last = m; if (spk) spk(m); }
    void reg(const std::string& n, const std::string& d, std::function<bool(const std::vector<std::string>&, std::string&)> f) {
        for (auto& c : cmds) if (c.nm == n) { c.ds = d; c.fn = f; return; }
        cmds.push_back({n, d, f});
    }
    bool run(const std::string& raw, std::string& out) {
        auto tk = U::split(U::trim(raw));
        if (tk.empty()) return false;
        std::string nm = U::low(tk[0]);
        for (auto& c : cmds) if (c.nm == nm) return c.fn(tk, out);
        if (fb) return fb(U::trim(raw), out);
        out = "unknown: " + nm;
        return false;
    }
};
static App app;

static void fillR(HDC d, int x, int y, int w, int h, COLORREF c) {
    RECT r{x, y, x + w, y + h};
    HBRUSH b = CreateSolidBrush(c);
    FillRect(d, &r, b);
    DeleteObject(b);
}

static void txtR(HDC d, int x, int y, int w, int h, const std::string& s, HFONT f, COLORREF c) {
    RECT r{x, y, x + w, y + h};
    HGDIOBJ of = SelectObject(d, f);
    SetTextColor(d, c);
    DrawTextA(d, s.c_str(), (int)s.size(), &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    SelectObject(d, of);
}

static void paintW(HWND w) {
    PAINTSTRUCT ps{};
    HDC dc = BeginPaint(w, &ps);
    RECT rc{};
    GetClientRect(w, &rc);
    const Pal& p = app.pal();
    fillR(dc, 0, 0, rc.right, rc.bottom, p.bg);
    SetBkMode(dc, TRANSPARENT);
    fillR(dc, 0, 0, rc.right, 38, p.pan);
    txtR(dc, 12, 5, 160, 28, "J.A.R.V.I.S.", app.f1, p.pri);
    txtR(dc, 174, 9, 260, 20, "[" + app.st + "] " + U::fmtClock(), app.f2, app.awk ? p.ok : p.wrn);
    int rw = rc.right - 24;
    bool okM = app.stat.ramMb < app.stat.budgetMb;
    fillR(dc, 12, 46, rw, 66, p.pan);
    char b1[96], b2[96];
    std::snprintf(b1, sizeof(b1), "RAM: %.2f / %.0f MB (Peak %.2f)", app.stat.ramMb, app.stat.budgetMb, app.stat.peakMb);
    std::snprintf(b2, sizeof(b2), "CPU: %.1f%% | UP: %s | KEY: %s", app.stat.cpuPct, U::fmtUp(app.stat.upSec).c_str(), app.hk.c_str());
    txtR(dc, 20, 52, rw - 16, 20, b1, app.f2, okM ? p.ok : p.bad);
    txtR(dc, 20, 74, rw - 16, 20, b2, app.f2, p.txt);
    int bw = (int)((rw - 16) * U::clampd(app.stat.ramMb / app.stat.budgetMb, 0.0, 1.0));
    fillR(dc, 20, 96, rw - 16, 10, p.bg);
    fillR(dc, 20, 96, bw, 10, okM ? p.ok : p.bad);
    int ly = 120, lh = rc.bottom - app.foot - ly - 6;
    if (lh > 30) {
        fillR(dc, 12, ly, rw, lh, p.pan);
        int mr = std::max(1, (lh - 8) / 17), tot = (int)app.log.rows.size(), st = std::max(0, tot - mr);
        for (int i = st; i < tot; i++) {
            const auto& it = app.log.rows[(size_t)i];
            COLORREF c = it.lvl == 1 ? p.ok : (it.lvl == 3 ? p.bad : p.txt);
            txtR(dc, 18, ly + 4 + (i - st) * 17, rw - 12, 17, "[" + it.ts + "] " + it.tag + ": " + it.msg, app.f2, c);
        }
    }
    fillR(dc, 0, rc.bottom - app.foot, rc.right, app.foot, p.pan);
    txtR(dc, 12, rc.bottom - app.foot, rc.right - 24, app.foot, app.hnt, app.f2, p.dim);
    for (auto& f : app.onDr) f(dc, rc);
    EndPaint(w, &ps);
}

static LRESULT CALLBACK wp(HWND w, UINT m, WPARAM a, LPARAM b) {
    if (m == WM_CREATE) {
        app.gw = w;
        app.f1 = CreateFontA(24, 0, 0, 0, FW_BOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
        app.f2 = CreateFontA(15, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, FIXED_PITCH, "Consolas");
        app.stat.init(); app.log.add(1, "CORE", "hud online");
        SetTimer(w, 1, 1000, 0);
        for (auto& f : app.onIn) f(w);
        app.emit("boot");
        return 0;
    }
    for (auto& f : app.onMs) { LRESULT o = 0; if (f(w, m, a, b, &o)) return o; }
    if (m == WM_ERASEBKGND) return 1;
    if (m == WM_TIMER) { app.stat.sample(); for (auto& f : app.onTk) f(w); if (IsWindowVisible(w)) InvalidateRect(w, 0, 0); return 0; }
    if (m == WM_KEYDOWN) {
        if (a == VK_ESCAPE) DestroyWindow(w);
        else if (a == 'T') { app.cfg.theme = (app.cfg.theme + 1) % 4; InvalidateRect(w, 0, 0); }
        else if (a == 'O') { app.cfg.top = !app.cfg.top; SetWindowPos(w, app.cfg.top ? HWND_TOPMOST : HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE); }
        return 0;
    }
    if (m == WM_PAINT) { paintW(w); return 0; }
    if (m == WM_DESTROY) {
        app.cfg.save(); for (auto& f : app.onEx) f(w);
        KillTimer(w, 1); DeleteObject(app.f1); DeleteObject(app.f2); PostQuitMessage(0); return 0;
    }
    return DefWindowProcA(w, m, a, b);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE, LPSTR, int sh) {
    app.cfg.load();
    WNDCLASSA wc{}; wc.lpfnWndProc = wp; wc.hInstance = hi; wc.lpszClassName = "JrvHud"; wc.hCursor = LoadCursor(0, IDC_ARROW);
    if (!RegisterClassA(&wc)) return 1;
    HWND w = CreateWindowExA(0, "JrvHud", "J.A.R.V.I.S.", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, app.cfg.ww, app.cfg.wh, 0, 0, hi, 0);
    if (!w) return 1;
    ShowWindow(w, sh); UpdateWindow(w);
    MSG msg{}; while (GetMessageA(&msg, 0, 0, 0) > 0) { TranslateMessage(&msg); DispatchMessageA(&msg); }
    return (int)msg.wParam;
}



#include <shellapi.h>

using Nfn = BOOL (WINAPI*)(DWORD, PNOTIFYICONDATAA);

struct Tr {
    static const UINT WM_T = WM_USER + 11, ID_SH = 2001, ID_TH = 2002, ID_EX = 2003;
    static const int HK_W = 101;
    Nfn fn = 0;
    NOTIFYICONDATAA nid{};
    bool on = false;

    void init(HWND w) {
        HMODULE m = LoadLibraryA("shell32.dll");
        if (m) fn = (Nfn)(ULONG_PTR)GetProcAddress(m, "Shell_NotifyIconA");
        nid.cbSize = sizeof(nid); nid.hWnd = w; nid.uID = 1;
        nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
        nid.uCallbackMessage = WM_T;
        nid.hIcon = LoadIcon(0, IDI_APPLICATION);
        lstrcpynA(nid.szTip, "Jarvis", sizeof(nid.szTip));
        if (fn) { fn(NIM_ADD, &nid); on = true; }
        if (RegisterHotKey(w, HK_W, MOD_CONTROL, VK_SPACE)) app.hk = "Ctrl+Space";
        else if (RegisterHotKey(w, HK_W, MOD_CONTROL | MOD_SHIFT, VK_SPACE)) app.hk = "Ctrl+Shift+Space";
        app.log.add(1, "TRAY", "ready " + app.hk);
    }

    void tip() {
        if (!on || !fn) return;
        nid.uFlags = NIF_TIP;
        char b[64]; std::snprintf(b, sizeof(b), "Jarvis %.1f MB", app.stat.ramMb);
        lstrcpynA(nid.szTip, b, sizeof(nid.szTip));
        fn(NIM_MODIFY, &nid);
    }

    void pop(HWND w) {
        POINT p{}; GetCursorPos(&p);
        HMENU m = CreatePopupMenu();
        AppendMenuA(m, MF_STRING, ID_SH, IsWindowVisible(w) ? "Hide" : "Wake");
        AppendMenuA(m, MF_STRING, ID_TH, "Theme");
        AppendMenuA(m, MF_STRING, ID_EX, "Exit");
        SetForegroundWindow(w);
        TrackPopupMenu(m, TPM_BOTTOMALIGN | TPM_LEFTALIGN, p.x, p.y, 0, w, 0);
        PostMessageA(w, WM_NULL, 0, 0);
        DestroyMenu(m);
    }

    void end(HWND w) {
        UnregisterHotKey(w, HK_W);
        if (on && fn) { fn(NIM_DELETE, &nid); on = false; }
    }
};
static Tr tr;

static void slpW(HWND w) {
    if (!IsWindowVisible(w)) return;
    app.awk = false; app.st = "SLEEP"; ShowWindow(w, SW_HIDE); tr.tip(); app.emit("sleep");
}

static void wkW(HWND w) {
    app.awk = true; app.st = "AWAKE";
    ShowWindow(w, SW_SHOW); ShowWindow(w, SW_RESTORE); SetForegroundWindow(w);
    tr.tip(); InvalidateRect(w, 0, 0); app.emit("wake");
}

static void togW(HWND w) { if (IsWindowVisible(w)) slpW(w); else wkW(w); }

struct Bar {
    std::string buf, gh, ban = "Type 'help' + Enter";
    int blv = 0, hp = -1;
    std::vector<std::string> hi;

    void sug() {
        gh.clear();
        if (buf.empty() || buf.find(' ') != std::string::npos) return;
        std::string lb = U::low(buf);
        for (auto& c : app.cmds) if (U::starts(c.nm, lb) && c.nm.size() > lb.size()) { gh = c.nm.substr(lb.size()); return; }
    }

    void go() {
        std::string ln = U::trim(buf);
        buf.clear(); gh.clear(); hp = -1;
        if (ln.empty()) return;
        hi.push_back(ln); app.log.add(0, "CMD", "> " + ln);
        std::string o; bool ok = app.run(ln, o);
        if (o.empty()) o = ok ? "Done." : "Failed.";
        ban = o; blv = ok ? 1 : 3; app.say(o, blv, "JRV"); app.emit(ok ? "ok" : "err", ln);
    }

    void draw(HDC d, const RECT& rc) {
        const Pal& p = app.pal();
        int y = rc.bottom - 54;
        fillR(d, 0, y, rc.right, 54, p.pan);
        txtR(d, 12, y + 2, rc.right - 24, 18, ban, app.f2, blv == 1 ? p.ok : (blv == 3 ? p.bad : p.txt));
        fillR(d, 12, y + 23, rc.right - 24, 24, p.bg);
        txtR(d, 18, y + 25, rc.right - 36, 20, "> " + buf + (gh.empty() ? "" : " [" + gh + "]"), app.f2, p.pri);
    }
};
static Bar bar;

static void regC2() {
    app.reg("help", "list cmds", [](const std::vector<std::string>&, std::string& o) {
        o = "Cmds: "; for (size_t i = 0; i < app.cmds.size(); i++) { if (i) o += ", "; o += app.cmds[i].nm; } return true;
    });
    app.reg("ram", "ram check", [](const std::vector<std::string>&, std::string& o) {
        app.stat.sample(); char b[64]; std::snprintf(b, sizeof(b), "RAM %.2f / 25 MB.", app.stat.ramMb); o = b; return true;
    });
    app.reg("status", "sys info", [](const std::vector<std::string>&, std::string& o) {
        app.stat.sample(); char b[96]; std::snprintf(b, sizeof(b), "%s RAM %.2f MB CPU %.1f%%.", app.st.c_str(), app.stat.ramMb, app.stat.cpuPct); o = b; return true;
    });
    app.reg("theme", "next theme", [](const std::vector<std::string>& a, std::string& o) {
        app.cfg.theme = a.size() > 1 ? U::clampi(U::toInt(a[1], 0), 0, 3) : (app.cfg.theme + 1) % 4;
        o = std::string("Theme: ") + app.pal().name; return true;
    });
    app.reg("clear", "clear log", [](const std::vector<std::string>&, std::string& o) { app.log.clear(); o = "Cleared."; return true; });
    app.reg("sleep", "hide app", [](const std::vector<std::string>&, std::string& o) { o = "Standby."; if (app.gw) PostMessageA(app.gw, WM_USER + 12, 0, 0); return true; });
    app.reg("quit", "exit app", [](const std::vector<std::string>&, std::string& o) { o = "Goodbye."; if (app.gw) PostMessageA(app.gw, WM_USER + 13, 0, 0); return true; });
}

struct C2 {
    C2() {
        app.onIn.push_back([](HWND w) { app.foot = 56; app.st = "AWAKE"; tr.init(w); regC2(); });
        app.onEx.push_back([](HWND w) { tr.end(w); });
        app.onTk.push_back([](HWND) { tr.tip(); });
        app.onDr.push_back([](HDC d, const RECT& r) { bar.draw(d, r); });
        app.onMs.push_back([](HWND w, UINT m, WPARAM a, LPARAM b, LRESULT* o) -> bool {
            if (m == WM_USER + 12) { slpW(w); *o = 0; return true; }
            if (m == WM_USER + 13) { DestroyWindow(w); *o = 0; return true; }
            if (m == Tr::WM_T) { if (b == WM_LBUTTONUP) togW(w); else if (b == WM_RBUTTONUP) tr.pop(w); *o = 0; return true; }
            if (m == WM_HOTKEY && a == Tr::HK_W) { togW(w); *o = 0; return true; }
            if (m == WM_COMMAND) {
                UINT id = LOWORD(a);
                if (id == Tr::ID_SH) togW(w);
                else if (id == Tr::ID_TH) { app.cfg.theme = (app.cfg.theme + 1) % 4; InvalidateRect(w, 0, 0); }
                else if (id == Tr::ID_EX) DestroyWindow(w);
                *o = 0; return true;
            }
            if (m == WM_CLOSE || (m == WM_SIZE && a == SIZE_MINIMIZED)) { slpW(w); *o = 0; return true; }
            if (m == WM_CHAR && a >= 32 && a <= 126) {
                if (bar.buf.size() < 96) { bar.buf.push_back((char)a); bar.sug(); app.emit("key"); InvalidateRect(w, 0, 0); }
                *o = 0; return true;
            }
            if (m == WM_KEYDOWN) {
                bool ct = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
                if (ct && a == 'Q') { DestroyWindow(w); *o = 0; return true; }
                if (ct && a == 'T') { app.cfg.theme = (app.cfg.theme + 1) % 4; InvalidateRect(w, 0, 0); *o = 0; return true; }
                if (a == VK_RETURN) { bar.go(); InvalidateRect(w, 0, 0); *o = 0; return true; }
                if (a == VK_BACK && !bar.buf.empty()) { bar.buf.pop_back(); bar.sug(); InvalidateRect(w, 0, 0); *o = 0; return true; }
                if (a == VK_TAB && !bar.gh.empty()) { bar.buf += bar.gh; bar.gh.clear(); InvalidateRect(w, 0, 0); *o = 0; return true; }
                if (a == VK_UP && !bar.hi.empty()) {
                    bar.hp = bar.hp < 0 ? (int)bar.hi.size() - 1 : std::max(0, bar.hp - 1);
                    bar.buf = bar.hi[(size_t)bar.hp]; bar.sug(); InvalidateRect(w, 0, 0); *o = 0; return true;
                }
                if (a == VK_ESCAPE) {
                    if (!bar.buf.empty()) { bar.buf.clear(); bar.gh.clear(); InvalidateRect(w, 0, 0); }
                    else slpW(w);
                    *o = 0; return true;
                }
                *o = 0; return true;
            }
            return false;
        });
    }
};
static C2 c2;



#include <mmsystem.h>

using WoO = MMRESULT (WINAPI*)(LPHWAVEOUT, UINT, LPCWAVEFORMATEX, DWORD_PTR, DWORD_PTR, DWORD);
using WoP = MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
using WoW = MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
using WoU = MMRESULT (WINAPI*)(HWAVEOUT, LPWAVEHDR, UINT);
using WoR = MMRESULT (WINAPI*)(HWAVEOUT);
using WoC = MMRESULT (WINAPI*)(HWAVEOUT);

struct Mm {
    WoO op = 0; WoP pr = 0; WoW wr = 0; WoU un = 0; WoR rs = 0; WoC cl = 0;
    bool ok = false;
    void init() {
        if (ok) return;
        HMODULE m = LoadLibraryA("winmm.dll");
        if (!m) return;
        op = (WoO)(ULONG_PTR)GetProcAddress(m, "waveOutOpen");
        pr = (WoP)(ULONG_PTR)GetProcAddress(m, "waveOutPrepareHeader");
        wr = (WoW)(ULONG_PTR)GetProcAddress(m, "waveOutWrite");
        un = (WoU)(ULONG_PTR)GetProcAddress(m, "waveOutUnprepareHeader");
        rs = (WoR)(ULONG_PTR)GetProcAddress(m, "waveOutReset");
        cl = (WoC)(ULONG_PTR)GetProcAddress(m, "waveOutClose");
        ok = op && pr && wr && un && rs && cl;
    }
};
static Mm mm;

struct Nt { double f0, f1; int ms, off; double g; int wv; };
struct Pt { std::vector<Nt> ns; int ech = 0; double emx = 0.0; bool urg = false; };

struct Dsp {
    static const int SR = 22050;
    static double osc(int wv, double ph, uint32_t& rg) {
        double p = ph - std::floor(ph);
        if (wv == 1) return 1.0 - 4.0 * std::fabs(p - 0.5);
        if (wv == 2) return p < 0.5 ? 0.8 : -0.8;
        if (wv == 3) return 2.0 * p - 1.0;
        if (wv == 4) { rg ^= rg << 13; rg ^= rg >> 17; rg ^= rg << 5; return (double)(rg & 0xFFFF) / 32767.5 - 1.0; }
        double a = p * 2.0 * PI;
        return std::sin(a) * 0.78 + std::sin(a * 2.0) * 0.16 + std::sin(a * 3.0) * 0.06;
    }
    static std::vector<int16_t> mix(const Pt& pt, double mv) {
        int tot = 0;
        for (auto& n : pt.ns) tot = std::max(tot, n.off + n.ms);
        if (pt.ech > 0 && pt.emx > 0.01) tot += pt.ech * 2;
        if (tot <= 0) return {};
        int sz = std::min(SR * 4, SR * tot / 1000);
        std::vector<float> b((size_t)sz, 0.0f);
        uint32_t rg = 0x517CC1B7u;
        for (auto& n : pt.ns) {
            int st = SR * n.off / 1000, ln = SR * n.ms / 1000, fd = std::min(ln / 2, SR * 10 / 1000);
            double ph = 0.0;
            for (int i = 0; i < ln; i++) {
                int k = st + i;
                if (k < 0 || k >= sz) continue;
                ph += (n.f0 + (n.f1 - n.f0) * (double)i / (double)std::max(1, ln - 1)) / (double)SR;
                double e = (fd > 0 && i < fd) ? (double)i / fd : ((fd > 0 && i > ln - fd) ? (double)(ln - i) / fd : 1.0);
                b[(size_t)k] += (float)(osc(n.wv, ph, rg) * e * n.g);
            }
        }
        if (pt.ech > 0 && pt.emx > 0.01) {
            int dl = SR * pt.ech / 1000;
            for (int i = dl; i < sz; i++) b[(size_t)i] += b[(size_t)(i - dl)] * (float)pt.emx;
        }
        std::vector<int16_t> out((size_t)sz, 0);
        double gn = U::clampd(mv, 0.0, 1.0);
        for (int i = 0; i < sz; i++) {
            out[(size_t)i] = (int16_t)U::clampi((int)std::round(std::tanh((double)b[(size_t)i] * 1.1) * gn * 30000.0), -32767, 32767);
        }
        return out;
    }
};

struct Snd {
    CRITICAL_SECTION cs{}; HANDLE ev = 0, th = 0;
    std::deque<std::vector<int16_t>> q;
    volatile LONG stp = 0, cnc = 0;
    HWAVEOUT wo = 0; bool up = false;

    static DWORD WINAPI run(LPVOID p) { ((Snd*)p)->loop(); return 0; }
    void init() {
        mm.init(); InitializeCriticalSection(&cs);
        ev = CreateEventA(0, 0, 0, 0); stp = 0; cnc = 0; up = true;
        th = CreateThread(0, 0, run, this, 0, 0);
    }
    void close() {
        if (!up) return;
        InterlockedExchange(&stp, 1); InterlockedExchange(&cnc, 1);
        if (ev) SetEvent(ev);
        if (th) { WaitForSingleObject(th, 900); CloseHandle(th); th = 0; }
        if (ev) { CloseHandle(ev); ev = 0; }
        DeleteCriticalSection(&cs); up = false;
    }
    void push(const Pt& pt) {
        if (!up || !mm.ok || !app.cfg.sfx || app.cfg.vol <= 0) return;
        auto pcm = Dsp::mix(pt, (double)app.cfg.vol / 100.0);
        if (pcm.empty()) return;
        EnterCriticalSection(&cs);
        if (pt.urg) { q.clear(); InterlockedExchange(&cnc, 1); if (wo) mm.rs(wo); }
        if (q.size() >= 6) q.pop_front();
        q.push_back(std::move(pcm));
        LeaveCriticalSection(&cs);
        SetEvent(ev);
    }
    void play(const std::vector<int16_t>& pcm) {
        WAVEFORMATEX wf{}; wf.wFormatTag = WAVE_FORMAT_PCM; wf.nChannels = 1;
        wf.nSamplesPerSec = Dsp::SR; wf.wBitsPerSample = 16; wf.nBlockAlign = 2; wf.nAvgBytesPerSec = Dsp::SR * 2;
        HWAVEOUT h = 0;
        if (mm.op(&h, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) return;
        EnterCriticalSection(&cs); wo = h; InterlockedExchange(&cnc, 0); LeaveCriticalSection(&cs);
        WAVEHDR wh{}; wh.lpData = (LPSTR)pcm.data(); wh.dwBufferLength = (DWORD)(pcm.size() * 2);
        mm.pr(h, &wh, sizeof(wh)); mm.wr(h, &wh, sizeof(wh));
        while ((wh.dwFlags & WHDR_DONE) == 0 && !stp && !cnc) Sleep(12);
        if (stp || cnc) mm.rs(h);
        mm.un(h, &wh, sizeof(wh)); mm.cl(h);
        EnterCriticalSection(&cs); wo = 0; LeaveCriticalSection(&cs);
    }
    void loop() {
        while (!stp) {
            std::vector<int16_t> pcm;
            EnterCriticalSection(&cs);
            if (!q.empty()) { pcm = std::move(q.front()); q.pop_front(); }
            LeaveCriticalSection(&cs);
            if (!pcm.empty()) play(pcm); else WaitForSingleObject(ev, 250);
        }
    }
};
static Snd snd;

struct Cue {
    static bool play(const std::string& nm) {
        Pt p;
        if (nm == "boot") { p.ns = {{440,440,85,0,0.4,0},{554,554,85,70,0.42,0},{659,659,95,140,0.45,0},{880,900,170,220,0.5,0}}; p.ech = 80; p.emx = 0.25; }
        else if (nm == "wake") { p.ns = {{540,760,80,0,0.45,0},{880,1046,125,65,0.48,0}}; p.ech = 60; p.emx = 0.2; p.urg = true; }
        else if (nm == "sleep") { p.ns = {{760,580,80,0,0.38,1},{520,320,145,65,0.4,0}}; p.urg = true; }
        else if (nm == "ok") { p.ns = {{660,660,60,0,0.4,0},{990,990,100,50,0.45,0}}; }
        else if (nm == "err") { p.ns = {{230,185,105,0,0.48,3},{175,135,140,120,0.5,3}}; p.urg = true; }
        else if (nm == "alarm") { for (int k = 0; k < 3; k++) p.ns.push_back({880,1160,110,k*185,0.52,2}); p.urg = true; }
        else if (nm == "ping") { p.ns = {{1320,1300,90,0,0.38,0}}; p.ech = 95; p.emx = 0.3; }
        else if (nm == "key") { p.ns = {{1380,880,14,0,0.14,4},{940,720,15,0,0.12,0}}; }
        else if (nm == "tab") { p.ns = {{760,1060,42,0,0.28,0}}; }
        else return false;
        snd.push(p); return true;
    }
};

static void regC3() {
    app.reg("sfx", "play cue", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() < 2) { o = "Cues: boot, wake, sleep, ok, err, alarm, ping, key, tab"; return true; }
        std::string n = U::low(a[1]);
        if (Cue::play(n)) { o = "SFX: " + n; return true; }
        o = "Unknown cue: " + n; return false;
    });
    app.reg("vol", "volume 0-100", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() > 1) { app.cfg.vol = U::clampi(U::toInt(a[1], app.cfg.vol), 0, 100); app.cfg.sfx = app.cfg.vol > 0; }
        Cue::play("ping"); o = "Volume " + std::to_string(app.cfg.vol) + " percent."; return true;
    });
    app.reg("mute", "mute sfx", [](const std::vector<std::string>&, std::string& o) { app.cfg.sfx = 0; o = "SFX muted."; return true; });
    app.reg("unmute", "unmute sfx", [](const std::vector<std::string>&, std::string& o) { app.cfg.sfx = 1; Cue::play("ok"); o = "SFX on."; return true; });
    app.reg("ticks", "toggle clicks", [](const std::vector<std::string>&, std::string& o) { app.cfg.ticks = !app.cfg.ticks; o = app.cfg.ticks ? "Ticks on." : "Ticks off."; return true; });
    app.reg("tone", "tone <hz> [ms]", [](const std::vector<std::string>& a, std::string& o) {
        double hz = a.size() > 1 ? U::clampd(U::toDbl(a[1], 440), 60, 4000) : 440;
        int ms = a.size() > 2 ? U::clampi(U::toInt(a[2], 220), 30, 2500) : 220;
        Pt pt; pt.ns.push_back({hz, hz, ms, 0, 0.48, 0}); snd.push(pt);
        char b[48]; std::snprintf(b, sizeof(b), "Tone %.0f Hz %d ms.", hz, ms); o = b; return true;
    });
}

struct C3 {
    C3() {
        app.onIn.push_back([](HWND) { snd.init(); regC3(); app.log.add(1, "SFX", "dsp audio online"); });
        app.onEx.push_back([](HWND) { snd.close(); });
        app.onDr.push_back([](HDC d, const RECT& r) {
            char b[24]; std::snprintf(b, sizeof(b), "SFX:%s %d%%", app.cfg.sfx ? "ON" : "OFF", app.cfg.vol);
            txtR(d, r.right - 224, 9, 102, 20, b, app.f2, app.cfg.sfx ? app.pal().pri : app.pal().dim);
        });
        app.onEv.push_back([](const std::string& e, const std::string&) {
            if (e == "key") { if (app.cfg.ticks) Cue::play("key"); return; }
            Cue::play(e);
        });
    }
};
static C3 c3;



#include <oaidl.h>

using CoInFn = HRESULT (WINAPI*)(LPVOID, DWORD);
using CoUnFn = void (WINAPI*)();
using CoCrFn = HRESULT (WINAPI*)(REFCLSID, LPUNKNOWN, DWORD, REFIID, LPVOID*);
using SysAlFn = BSTR (WINAPI*)(const OLECHAR*);
using VarInFn = void (WINAPI*)(VARIANT*);
using VarClFn = HRESULT (WINAPI*)(VARIANT*);

static const GUID kSpv = {0x96749377, 0x3391, 0x11D2, {0x9E, 0xE3, 0x00, 0xC0, 0x4F, 0x79, 0x73, 0x96}};
static const GUID kDisp = {0x00020400, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}};
static const GUID kNull = {0, 0, 0, {0, 0, 0, 0, 0, 0, 0, 0}};

struct Ole {
    CoInFn coIn = 0; CoUnFn coUn = 0; CoCrFn coCr = 0;
    SysAlFn sAl = 0; VarInFn vIn = 0; VarClFn vCl = 0;
    bool ok = false;

    void load() {
        if (ok) return;
        HMODULE m1 = LoadLibraryA("ole32.dll"), m2 = LoadLibraryA("oleaut32.dll");
        if (!m1 || !m2) return;
        coIn = (CoInFn)(ULONG_PTR)GetProcAddress(m1, "CoInitializeEx");
        coUn = (CoUnFn)(ULONG_PTR)GetProcAddress(m1, "CoUninitialize");
        coCr = (CoCrFn)(ULONG_PTR)GetProcAddress(m1, "CoCreateInstance");
        sAl = (SysAlFn)(ULONG_PTR)GetProcAddress(m2, "SysAllocString");
        vIn = (VarInFn)(ULONG_PTR)GetProcAddress(m2, "VariantInit");
        vCl = (VarClFn)(ULONG_PTR)GetProcAddress(m2, "VariantClear");
        ok = coIn && coUn && coCr && sAl && vIn && vCl;
    }

    static std::wstring toW(const std::string& s) {
        int n = s.empty() ? 0 : MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), 0, 0);
        std::wstring w((size_t)std::max(0, n), 0);
        if (n > 0) MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
        return w;
    }

    static std::string toA(const wchar_t* s) {
        int n = (s && *s) ? WideCharToMultiByte(CP_UTF8, 0, s, -1, 0, 0, 0, 0) : 0;
        if (n <= 1) return "";
        std::string r((size_t)(n - 1), 0);
        WideCharToMultiByte(CP_UTF8, 0, s, -1, &r[0], n, 0, 0);
        return r;
    }

    static bool idOf(IDispatch* d, const wchar_t* nm, DISPID& id) {
        LPOLESTR p = const_cast<LPOLESTR>(nm);
        return d && SUCCEEDED(d->GetIDsOfNames(kNull, &p, 1, 0x0400, &id));
    }

    bool putI4(IDispatch* d, const wchar_t* nm, long val) {
        DISPID id = 0, pid = -3;
        if (!idOf(d, nm, id)) return false;
        VARIANT v; vIn(&v); v.vt = VT_I4; v.lVal = val;
        DISPPARAMS dp{&v, &pid, 1, 1};
        return SUCCEEDED(d->Invoke(id, kNull, 0x0400, DISPATCH_PROPERTYPUT, &dp, 0, 0, 0));
    }

    bool putRef(IDispatch* d, const wchar_t* nm, IDispatch* val) {
        DISPID id = 0, pid = -3;
        if (!idOf(d, nm, id)) return false;
        VARIANT v; vIn(&v); v.vt = VT_DISPATCH; v.pdispVal = val;
        DISPPARAMS dp{&v, &pid, 1, 1};
        return SUCCEEDED(d->Invoke(id, kNull, 0x0400, DISPATCH_PROPERTYPUTREF, &dp, 0, 0, 0));
    }

    bool call(IDispatch* d, const wchar_t* nm, WORD fl, VARIANT* a, UINT n, VARIANT* res) {
        DISPID id = 0;
        if (!idOf(d, nm, id)) return false;
        DISPPARAMS dp{a, 0, n, 0};
        return SUCCEEDED(d->Invoke(id, kNull, 0x0400, fl, &dp, res, 0, 0));
    }
};
static Ole ole;

struct Vox {
    IDispatch* sp = 0;
    bool com = false, on = true, skip = false;
    std::vector<std::string> nms;
    std::string lastTxt;

    void scan() {
        nms.clear();
        VARIANT vs; ole.vIn(&vs);
        if (sp && ole.call(sp, L"GetVoices", DISPATCH_METHOD, 0, 0, &vs) && vs.vt == VT_DISPATCH && vs.pdispVal) {
            VARIANT cnt; ole.vIn(&cnt);
            if (ole.call(vs.pdispVal, L"Count", DISPATCH_PROPERTYGET, 0, 0, &cnt) && cnt.vt == VT_I4) {
                for (long i = 0; i < cnt.lVal; i++) {
                    VARIANT ix, tk, ds; ole.vIn(&ix); ole.vIn(&tk); ole.vIn(&ds);
                    ix.vt = VT_I4; ix.lVal = i;
                    if (ole.call(vs.pdispVal, L"Item", DISPATCH_METHOD, &ix, 1, &tk) && tk.vt == VT_DISPATCH && tk.pdispVal) {
                        if (ole.call(tk.pdispVal, L"GetDescription", DISPATCH_METHOD, 0, 0, &ds) && ds.vt == VT_BSTR) nms.push_back(Ole::toA(ds.bstrVal));
                    }
                    ole.vCl(&ds); ole.vCl(&tk);
                }
            }
            ole.vCl(&cnt);
        }
        ole.vCl(&vs);
    }

    bool pick(int idx) {
        if (!sp || idx < 0 || idx >= (int)nms.size()) return false;
        VARIANT vs, ix, tk; ole.vIn(&vs); ole.vIn(&ix); ole.vIn(&tk);
        bool ok = false;
        if (ole.call(sp, L"GetVoices", DISPATCH_METHOD, 0, 0, &vs) && vs.vt == VT_DISPATCH && vs.pdispVal) {
            ix.vt = VT_I4; ix.lVal = idx;
            if (ole.call(vs.pdispVal, L"Item", DISPATCH_METHOD, &ix, 1, &tk) && tk.vt == VT_DISPATCH && tk.pdispVal) {
                ok = ole.putRef(sp, L"Voice", tk.pdispVal);
            }
        }
        ole.vCl(&tk); ole.vCl(&vs);
        return ok;
    }

    void sync() {
        if (!sp) return;
        ole.putI4(sp, L"Rate", U::clampi(app.cfg.rate, -10, 10));
        ole.putI4(sp, L"Volume", U::clampi(app.cfg.vol, 0, 100));
    }

    void init() {
        ole.load();
        if (!ole.ok) return;
        com = SUCCEEDED(ole.coIn(0, 2));
        void* p = 0;
        if (SUCCEEDED(ole.coCr(kSpv, 0, 23, kDisp, &p)) && p) {
            sp = (IDispatch*)p; sync(); scan();
            app.log.add(1, "VOX", "sapi ready (" + std::to_string(nms.size()) + " voices)");
        }
    }

    void stop() {
        if (!sp) return;
        VARIANT a[2]; ole.vIn(&a[0]); ole.vIn(&a[1]);
        a[0].vt = VT_I4; a[0].lVal = 3;
        a[1].vt = VT_BSTR; a[1].bstrVal = ole.sAl(L"");
        ole.call(sp, L"Speak", DISPATCH_METHOD, a, 2, 0);
        ole.vCl(&a[1]);
    }

    void speak(const std::string& txt, bool pg = true) {
        if (skip) { skip = false; return; }
        if (!sp || !on || txt.empty()) return;
        lastTxt = txt; sync();
        std::wstring ws = Ole::toW(txt);
        VARIANT a[2]; ole.vIn(&a[0]); ole.vIn(&a[1]);
        a[0].vt = VT_I4; a[0].lVal = pg ? 3 : 1;
        a[1].vt = VT_BSTR; a[1].bstrVal = ole.sAl(ws.c_str());
        ole.call(sp, L"Speak", DISPATCH_METHOD, a, 2, 0);
        ole.vCl(&a[1]);
    }

    void close() {
        if (sp) { stop(); sp->Release(); sp = 0; }
        if (com && ole.coUn) { ole.coUn(); com = false; }
    }
};
static Vox vox;

static void regC4() {
    app.reg("say", "speak text", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() < 2) { o = "Usage: say <text>"; return false; }
        for (size_t i = 1; i < a.size(); i++) { if (i > 1) o += " "; o += a[i]; }
        return true;
    });
    app.reg("rate", "speed -5..5", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() > 1) { app.cfg.rate = U::clampi(U::toInt(a[1], app.cfg.rate), -5, 5); vox.sync(); }
        o = "Speech rate " + std::to_string(app.cfg.rate) + "."; return true;
    });
    app.reg("voice", "list/pick voice", [](const std::vector<std::string>& a, std::string& o) {
        if (vox.nms.empty()) { o = "No voices."; return false; }
        if (a.size() < 2) {
            o = "Voices: ";
            for (size_t i = 0; i < vox.nms.size(); i++) { if (i) o += " | "; o += std::to_string(i) + ":" + vox.nms[i]; }
            return true;
        }
        int i = U::toInt(a[1], -1);
        if (vox.pick(i)) { o = "Voice: " + vox.nms[(size_t)i]; return true; }
        o = "Bad voice index."; return false;
    });
    app.reg("quiet", "stop speech", [](const std::vector<std::string>&, std::string& o) { vox.stop(); vox.skip = true; o = "Silenced."; return true; });
    app.reg("repeat", "repeat last", [](const std::vector<std::string>&, std::string& o) { o = vox.lastTxt.empty() ? "Nothing to repeat." : vox.lastTxt; return true; });
    app.reg("speech", "toggle voice", [](const std::vector<std::string>& a, std::string& o) {
        vox.on = a.size() > 1 ? (U::low(a[1]) != "off" && a[1] != "0") : !vox.on;
        if (!vox.on) vox.stop();
        o = vox.on ? "Voice enabled." : "Voice disabled."; return true;
    });
}

struct C4 {
    C4() {
        app.onIn.push_back([](HWND) { vox.init(); app.spk = [](const std::string& m) { vox.speak(m, true); }; regC4(); });
        app.onEx.push_back([](HWND) { app.spk = 0; vox.close(); });
        app.onDr.push_back([](HDC d, const RECT& r) {
            char b[24]; std::snprintf(b, sizeof(b), "VOX:%s R%d", vox.on ? "ON" : "OFF", app.cfg.rate);
            txtR(d, r.right - 114, 9, 102, 20, b, app.f2, vox.on ? app.pal().ok : app.pal().dim);
        });
        app.onEv.push_back([](const std::string& e, const std::string&) {
            if (e == "boot") vox.speak("Jarvis online. Ready for commands.", true);
            else if (e == "wake") vox.speak("At your service.", true);
            else if (e == "sleep") vox.speak("Standing by.", true);
        });
        app.onMs.insert(app.onMs.begin(), [](HWND w, UINT m, WPARAM a, LPARAM, LRESULT* o) -> bool {
            if (m == WM_KEYDOWN) {
                if (a == VK_F4 || ((GetKeyState(VK_CONTROL) & 0x8000) && a == 'X')) {
                    vox.stop(); app.log.add(0, "VOX", "silenced"); InvalidateRect(w, 0, 0); *o = 0; return true;
                }
                if (a == VK_F5 && !vox.lastTxt.empty()) { vox.speak(vox.lastTxt, true); *o = 0; return true; }
            }
            return false;
        });
    }
};
static C4 c4;



struct Blnd {
    bool menu = false;
    int idx = 0, ech = 1;
    std::vector<std::string> it;

    void init() {
        it = {
            "System Status", "Memory Budget Check", "Current Time",
            "Repeat Last Line", "Volume Up", "Volume Down",
            "Speech Faster", "Speech Slower", "Toggle Key Echo",
            "Audio Guide", "Sleep to Tray", "Exit Jarvis"
        };
        ech = app.cfg.audioOnly ? 1 : 0;
    }

    static std::string nowTxt() {
        static const char* dn[7] = {"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
        static const char* mn[12] = {"January","February","March","April","May","June","July","August","September","October","November","December"};
        SYSTEMTIME t{}; GetLocalTime(&t);
        int h = t.wHour % 12; if (h == 0) h = 12;
        char b[112];
        std::snprintf(b, sizeof(b), "It is %d:%02u %s, %s, %s %u.",
            h, t.wMinute, t.wHour >= 12 ? "PM" : "AM", dn[t.wDayOfWeek % 7], mn[(t.wMonth + 11) % 12], t.wDay);
        return b;
    }

    static std::string guide() {
        return "F1 toggles audio menu. Up and Down browse, Enter selects. F2 cycles key echo. F3 reads input. F4 stops speech. F5 repeats. F6 gives status. Control Space wakes Jarvis. Control Q quits.";
    }

    void navTone(int d) {
        Pt p; double f = 460.0 + (double)idx * 28.0;
        p.ns.push_back({f, f + (d > 0 ? 45.0 : -45.0), 40, 0, 0.28, 0});
        snd.push(p);
    }

    void sayIt() {
        std::string s = "Item " + std::to_string(idx + 1) + " of " + std::to_string(it.size()) + ". " + it[(size_t)idx];
        bar.ban = "[MENU " + std::to_string(idx + 1) + "/" + std::to_string(it.size()) + "] " + it[(size_t)idx];
        bar.blv = 0; vox.speak(s, true);
    }

    void tog(HWND w) {
        menu = !menu;
        if (menu) {
            Cue::play("ping");
            bar.ban = "[MENU] " + it[(size_t)idx]; bar.blv = 1;
            vox.speak("Audio menu. Arrows browse, Enter selects. Item " + std::to_string(idx + 1) + ". " + it[(size_t)idx], true);
        } else {
            Cue::play("tab");
            bar.ban = "Command prompt."; bar.blv = 0;
            vox.speak("Command prompt.", true);
        }
        InvalidateRect(w, 0, 0);
    }

    void step(HWND w, int d) {
        int n = (int)it.size();
        idx = (idx + d + n) % n;
        navTone(d); sayIt(); InvalidateRect(w, 0, 0);
    }

    void exec(HWND w) {
        std::string o;
        if (idx == 0) { app.run("status", o); app.say(o, 1, "AO"); }
        else if (idx == 1) { app.run("ram", o); app.say(o, 1, "AO"); }
        else if (idx == 2) { o = nowTxt(); app.say(o, 1, "AO"); }
        else if (idx == 3) { o = vox.lastTxt.empty() ? "Nothing yet." : vox.lastTxt; vox.speak(o, true); }
        else if (idx == 4 || idx == 5) {
            app.cfg.vol = U::clampi(app.cfg.vol + (idx == 4 ? 10 : -10), 0, 100);
            app.cfg.sfx = app.cfg.vol > 0; vox.sync(); Cue::play("ping");
            o = "Volume " + std::to_string(app.cfg.vol) + " percent."; app.say(o, 1, "AO");
        } else if (idx == 6 || idx == 7) {
            app.cfg.rate = U::clampi(app.cfg.rate + (idx == 6 ? 1 : -1), -5, 5);
            vox.sync(); o = "Speech rate " + std::to_string(app.cfg.rate) + "."; app.say(o, 1, "AO");
        } else if (idx == 8) {
            ech = (ech + 1) % 3;
            const char* lb[3] = {"Key echo off.", "Word echo on.", "Char echo on."};
            o = lb[ech]; app.say(o, 1, "AO");
        } else if (idx == 9) { o = guide(); app.say(o, 0, "AO"); }
        else if (idx == 10) { menu = false; slpW(w); return; }
        else if (idx == 11) { menu = false; vox.speak("Goodbye.", true); PostMessageA(w, WM_USER + 13, 0, 0); return; }
        if (!o.empty()) { bar.ban = o; bar.blv = 1; }
        Cue::play("ok"); InvalidateRect(w, 0, 0);
    }

    void orient() {
        app.stat.sample(); char b[160];
        std::snprintf(b, sizeof(b), "Jarvis %s. RAM %.1f of 25 MB. %s Press F1 for audio menu.",
            app.st.c_str(), app.stat.ramMb, menu ? "Menu open." : "Prompt ready.");
        bar.ban = b; bar.blv = 1; app.say(b, 0, "AO");
    }

    void echoCh(char c) {
        if (ech == 0) return;
        if (ech == 2 && c > 32 && c <= 126) { vox.speak(std::string(1, c), true); return; }
        if (c == ' ' && !bar.buf.empty()) {
            size_t e = bar.buf.size();
            while (e > 0 && bar.buf[e - 1] == ' ') e--;
            size_t s = e;
            while (s > 0 && bar.buf[s - 1] != ' ') s--;
            if (e > s) vox.speak(bar.buf.substr(s, e - s), true);
        }
    }
};
static Blnd blnd;

static void regC5() {
    app.reg("menu", "audio menu", [](const std::vector<std::string>&, std::string& o) {
        if (app.gw) blnd.tog(app.gw);
        o = blnd.menu ? "Audio menu open." : "Audio menu closed."; return true;
    });
    app.reg("guide", "audio shortcuts", [](const std::vector<std::string>&, std::string& o) { o = Blnd::guide(); return true; });
    app.reg("time", "time and date", [](const std::vector<std::string>&, std::string& o) { o = Blnd::nowTxt(); return true; });
    app.reg("echo", "off|word|char", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() > 1) {
            std::string v = U::low(a[1]);
            blnd.ech = (v == "off" || v == "0") ? 0 : ((v == "char" || v == "2") ? 2 : 1);
        } else blnd.ech = (blnd.ech + 1) % 3;
        const char* lb[3] = {"Key echo off.", "Word echo on.", "Char echo on."};
        o = lb[blnd.ech]; return true;
    });
    app.reg("read", "read buf or log", [](const std::vector<std::string>& a, std::string& o) {
        if (a.size() > 1 && U::low(a[1]) == "log") {
            if (app.log.rows.empty()) { o = "Log empty."; return true; }
            int n = (int)app.log.rows.size(), st = std::max(0, n - 3);
            for (int i = st; i < n; i++) { if (i > st) o += " "; o += app.log.rows[(size_t)i].tag + ": " + app.log.rows[(size_t)i].msg + "."; }
            return true;
        }
        o = bar.buf.empty() ? "Input empty." : ("Input: " + bar.buf); return true;
    });
}

struct C5 {
    C5() {
        app.onIn.push_back([](HWND) {
            blnd.init(); regC5();
            app.hnt = "F1:Menu F2:Echo F3:Read F4:Stop F5:Repeat F6:Status";
            app.log.add(1, "AO", "audio-only mode ready");
        });
        app.onDr.push_back([](HDC d, const RECT& r) {
            if (!blnd.menu) return;
            const Pal& p = app.pal();
            int y = r.bottom - 78;
            fillR(d, 12, y, r.right - 24, 20, p.pan2);
            std::string t = "MENU [" + std::to_string(blnd.idx + 1) + "/" + std::to_string(blnd.it.size()) + "] " + blnd.it[(size_t)blnd.idx];
            txtR(d, 18, y, r.right - 36, 20, t, app.f2, p.pri);
        });
        app.onMs.insert(app.onMs.begin(), [](HWND w, UINT m, WPARAM a, LPARAM, LRESULT* o) -> bool {
            if (m == WM_CHAR && a >= 32 && a <= 126) {
                if (blnd.menu) { *o = 0; return true; }
                blnd.echoCh((char)a); return false;
            }
            if (m == WM_KEYDOWN) {
                if (a == VK_F1) { blnd.tog(w); *o = 0; return true; }
                if (a == VK_F2) {
                    blnd.ech = (blnd.ech + 1) % 3;
                    const char* lb[3] = {"Key echo off.", "Word echo on.", "Char echo on."};
                    bar.ban = lb[blnd.ech]; bar.blv = 1; app.say(lb[blnd.ech], 0, "AO");
                    InvalidateRect(w, 0, 0); *o = 0; return true;
                }
                if (a == VK_F3) { vox.speak(bar.buf.empty() ? "Input empty." : ("Input: " + bar.buf), true); *o = 0; return true; }
                if (a == VK_F6) { blnd.orient(); InvalidateRect(w, 0, 0); *o = 0; return true; }
                if (blnd.menu) {
                    if (a == VK_UP) { blnd.step(w, -1); *o = 0; return true; }
                    if (a == VK_DOWN) { blnd.step(w, 1); *o = 0; return true; }
                    if (a == VK_RETURN || a == VK_SPACE) { blnd.exec(w); *o = 0; return true; }
                    if (a == VK_ESCAPE) { blnd.tog(w); *o = 0; return true; }
                    *o = 0; return true;
                }
                if (blnd.ech > 0) {
                    if (a == VK_BACK) {
                        if (!bar.buf.empty()) vox.speak(bar.buf.back() == ' ' ? "space" : std::string(1, bar.buf.back()), true);
                        else Cue::play("err");
                    } else if (a == VK_TAB && !bar.gh.empty()) vox.speak(bar.buf + bar.gh, true);
                }
            }
            return false;
        });
    }
};
static C5 c5;


