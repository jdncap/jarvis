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


