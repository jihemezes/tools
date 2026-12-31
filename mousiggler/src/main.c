/*
 * Mousiggler
 * Copyright (C) 2026 Jean-Michel EZES
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Ce programme est un logiciel libre : vous pouvez le redistribuer et/ou le modifier
 * selon les termes de la GNU General Public License publiée par la Free Software
 * Foundation, version 3 de la licence ou (à votre choix) toute version ultérieure.
 * Il est distribué SANS AUCUNE GARANTIE. Voir le fichier LICENSE.
 */
/*
 * Mousiggler - simule l'utilisation de la souris pour empêcher la mise en veille
 * et le verrouillage de l'écran.
 *
 * Win32 pur, sans dépendance. Exe portable, aucun droit administrateur requis.
 */
#define WIN32_LEAN_AND_MEAN
#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#include <windows.h>
#include <windowsx.h>
#include <shellapi.h>
#include <commctrl.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include "resource.h"
#include "lang.h"

#define APP_NAME        L"Mousiggler"
#define WM_TRAY         (WM_APP + 1)
#define TIMER_TICK      1
#define TICK_MS         15
#define TRAY_UID        1

/* Crédits et lien Ko-fi */
#define APP_AUTHOR      L"Jean-Michel EZES"
#define KOFI_URL        L"https://ko-fi.com/jihemezes"

static int g_lang = LANG_EN;                 /* langue par défaut : anglais */
#define T(id) (STRINGS[(id)][g_lang])

/* ------------------------------------------------------------------ */
/* Réglages                                                            */
/* ------------------------------------------------------------------ */

enum { MOVE_SQUARE = 0, MOVE_HORIZONTAL, MOVE_VERTICAL, MOVE_RANDOM, MOVE_COUNT };
static const int MOVE_TEXT[MOVE_COUNT] = { S_MOVE_HV, S_MOVE_H, S_MOVE_V, S_MOVE_RANDOM };
static const wchar_t *MOVE_KEYS[MOVE_COUNT] = { L"hv", L"h", L"v", L"random" };

/* Vitesse 1..10 -> pixels par seconde */
static const int SPEED_PPS[11] = { 0, 4, 8, 12, 18, 25, 35, 50, 70, 100, 150 };

#define IDLE_MIN 5
#define IDLE_MAX 86400
#define AMP_MIN  2
#define AMP_MAX  500

typedef struct {
    int idleSec;     /* inactivité avant démarrage */
    int amplitude;   /* côté du carré, en pixels */
    int speed;       /* 1..10 */
    int moveType;    /* MOVE_* */
    int keepAwake;   /* SetThreadExecutionState */
    int keyboard;    /* le clavier compte comme activité */
} Settings;

/* Configuration par défaut intégrée. */
static Settings g_set = { 10, 20, 5, MOVE_RANDOM, 1, 1 };

/*
 * Deux éditions sont compilées à partir de ce fichier :
 *  - portable (défaut) : rien n'est lu ni écrit sur le disque ou dans le registre ;
 *  - Store (MOUSIGGLER_STORE) : comme l'édition installée, mais le démarrage avec Windows
 *    passe par la tâche de démarrage du paquet MSIX (Paramètres > Applications > Démarrage) ;
 *  - installée (MOUSIGGLER_INSTALLED) : réglages mémorisés dans %APPDATA%\Mousiggler,
 *    démarrage avec Windows possible, fenêtre d'accueil facultative.
 */
#ifdef MOUSIGGLER_STORE              /* édition Microsoft Store (paquet MSIX) */
#ifndef MOUSIGGLER_INSTALLED
#define MOUSIGGLER_INSTALLED             /* elle reprend le comportement de l'édition installée */
#endif
#endif

#if defined(MOUSIGGLER_STORE)
#define EDITION_TEXT S_EDITION_STORE
#elif defined(MOUSIGGLER_INSTALLED)
#define EDITION_TEXT S_EDITION_INSTALLED
#else
#define EDITION_TEXT S_EDITION_PORTABLE
#endif

/* ------------------------------------------------------------------ */
/* État                                                                */
/* ------------------------------------------------------------------ */

static HINSTANCE g_inst;
static HWND      g_wnd;
static UINT      g_msgTaskbarCreated;
static HHOOK     g_hookMouse, g_hookKbd;
static HICON     g_icoTray, g_icoPaused;

static volatile ULONGLONG g_lastUserTick;  /* dernière entrée réelle de l'utilisateur */
static BOOL      g_paused;
static BOOL      g_active;                 /* mouvements en cours */
static POINT     g_lastSeen;               /* position vue au tick précédent (attente) */
static POINT     g_origin;                 /* centre du mouvement */
static POINT     g_expected;               /* position où nous avons mis le curseur */
static int       g_offX, g_offY;           /* position virtuelle relative à l'origine */
static int       g_tgtX, g_tgtY, g_tgtIdx;
static double    g_accum;
static ULONGLONG g_activeSince;
static ULONGLONG g_lastTick;
static BOOL      g_optionsOpen;
static wchar_t   g_tip[128];
static int       g_iconState = -1;

static int clampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }

#ifdef MOUSIGGLER_INSTALLED
/* ------------------------------------------------------------------ */
/* Édition installée : réglages et démarrage avec Windows              */
/* ------------------------------------------------------------------ */

static wchar_t g_iniPath[MAX_PATH];
static wchar_t g_exePath[MAX_PATH];
static int     g_showWelcome;   /* afficher la fenêtre d'accueil à chaque lancement */
static int     g_firstRunDone;  /* la fenêtre a déjà été vue une fois */

#define INI_SECTION L"Mousiggler"
#define RUN_KEY     L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"

static void initPaths(void)
{
    GetModuleFileNameW(NULL, g_exePath, MAX_PATH);
    wchar_t appdata[MAX_PATH], dir[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_APPDATA | CSIDL_FLAG_CREATE, NULL, 0, appdata))) {
        _snwprintf(dir, MAX_PATH, L"%s\\Mousiggler", appdata);
        CreateDirectoryW(dir, NULL);
        _snwprintf(g_iniPath, MAX_PATH, L"%s\\Mousiggler.ini", dir);
    }
}

static int iniInt(const wchar_t *key, int def)
{
    return (int)GetPrivateProfileIntW(INI_SECTION, key, def, g_iniPath);
}

static void iniPutInt(const wchar_t *key, int v)
{
    wchar_t buf[32];
    _snwprintf(buf, 32, L"%d", v);
    WritePrivateProfileStringW(INI_SECTION, key, buf, g_iniPath);
}

static void loadSettings(void)
{
    if (!g_iniPath[0]) return;
    g_set.idleSec   = clampi(iniInt(L"IdleSeconds", g_set.idleSec), IDLE_MIN, IDLE_MAX);
    g_set.amplitude = clampi(iniInt(L"Amplitude", g_set.amplitude), AMP_MIN, AMP_MAX);
    g_set.speed     = clampi(iniInt(L"Speed", g_set.speed), 1, 10);
    g_set.keepAwake = iniInt(L"KeepAwake", g_set.keepAwake) ? 1 : 0;
    g_set.keyboard  = iniInt(L"KeyboardIsActivity", g_set.keyboard) ? 1 : 0;
    g_showWelcome   = iniInt(L"ShowWelcome", 0) ? 1 : 0;
    g_firstRunDone  = iniInt(L"FirstRunDone", 0) ? 1 : 0;
    wchar_t buf[32];
    GetPrivateProfileStringW(INI_SECTION, L"MoveType", MOVE_KEYS[g_set.moveType], buf, 32, g_iniPath);
    for (int i = 0; i < MOVE_COUNT; i++) if (!_wcsicmp(buf, MOVE_KEYS[i])) g_set.moveType = i;
    GetPrivateProfileStringW(INI_SECTION, L"Language", LANG_CODES[g_lang], buf, 32, g_iniPath);
    for (int l = 0; l < LANG_COUNT; l++) if (!_wcsicmp(buf, LANG_CODES[l])) g_lang = l;
}

static void saveSettings(void)
{
    if (!g_iniPath[0]) return;
    iniPutInt(L"IdleSeconds", g_set.idleSec);
    iniPutInt(L"Amplitude", g_set.amplitude);
    iniPutInt(L"Speed", g_set.speed);
    WritePrivateProfileStringW(INI_SECTION, L"MoveType", MOVE_KEYS[g_set.moveType], g_iniPath);
    iniPutInt(L"KeepAwake", g_set.keepAwake);
    iniPutInt(L"KeyboardIsActivity", g_set.keyboard);
    iniPutInt(L"ShowWelcome", g_showWelcome);
    iniPutInt(L"FirstRunDone", g_firstRunDone);
    WritePrivateProfileStringW(INI_SECTION, L"Language", LANG_CODES[g_lang], g_iniPath);
}

#ifdef MOUSIGGLER_STORE
/* Dans un paquet MSIX, la clé Run n'est pas utilisée : la tâche de démarrage est déclarée
   dans le manifeste et l'utilisateur l'active dans Paramètres > Applications > Démarrage. */
static BOOL startupEnabled(void) { return FALSE; }
static void setStartup(BOOL on) { (void)on; }
#else
static BOOL startupEnabled(void)
{
    wchar_t val[MAX_PATH + 8];
    DWORD sz = sizeof(val);
    if (RegGetValueW(HKEY_CURRENT_USER, RUN_KEY, APP_NAME, RRF_RT_REG_SZ, NULL, val, &sz) != ERROR_SUCCESS)
        return FALSE;
    return wcsstr(val, g_exePath) != NULL;
}

static void setStartup(BOOL on)
{
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return;
    if (on) {
        wchar_t val[MAX_PATH + 8];
        _snwprintf(val, MAX_PATH + 8, L"\"%s\"", g_exePath);
        RegSetValueExW(k, APP_NAME, 0, REG_SZ, (const BYTE *)val, (DWORD)((wcslen(val) + 1) * sizeof(wchar_t)));
    } else {
        RegDeleteValueW(k, APP_NAME);
    }
    RegCloseKey(k);
}
#endif /* !MOUSIGGLER_STORE */
#endif /* MOUSIGGLER_INSTALLED */

/* ------------------------------------------------------------------ */
/* Ligne de commande                                                   */
/* ------------------------------------------------------------------ */


/* Retourne FALSE si l'application doit s'arrêter (aide affichée). */
static BOOL parseCommandLine(void)
{
    int argc;
    wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return TRUE;
    BOOL ok = TRUE;
    for (int i = 1; i < argc; i++) {
        wchar_t *a = argv[i];
        if (*a == L'/' || *a == L'-') { a++; if (*a == L'-') a++; }
        const wchar_t *next = (i + 1 < argc) ? argv[i + 1] : NULL;
        if (!_wcsicmp(a, L"idle") && next)       { g_set.idleSec   = clampi(_wtoi(next), IDLE_MIN, IDLE_MAX); i++; }
        else if (!_wcsicmp(a, L"amp") && next)   { g_set.amplitude = clampi(_wtoi(next), AMP_MIN, AMP_MAX); i++; }
        else if (!_wcsicmp(a, L"speed") && next) { g_set.speed     = clampi(_wtoi(next), 1, 10); i++; }
        else if (!_wcsicmp(a, L"type") && next) {
            for (int t = 0; t < MOVE_COUNT; t++) if (!_wcsicmp(next, MOVE_KEYS[t])) g_set.moveType = t;
            i++;
        }
        else if (!_wcsicmp(a, L"lang") && next) {
            for (int l = 0; l < LANG_COUNT; l++) if (!_wcsicmp(next, LANG_CODES[l])) g_lang = l;
            i++;
        }
        else if (!_wcsicmp(a, L"pause")) g_paused = TRUE;
        else {
            MessageBoxW(NULL, T(S_HELP), APP_NAME, MB_ICONINFORMATION);
            ok = FALSE;
            break;
        }
    }
    LocalFree(argv);
    return ok;
}

/* ------------------------------------------------------------------ */
/* Détection de l'activité réelle (hooks bas niveau)                   */
/* ------------------------------------------------------------------ */

static LRESULT CALLBACK mouseHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION) {
        const MSLLHOOKSTRUCT *m = (const MSLLHOOKSTRUCT *)lp;
        if (!(m->flags & (LLMHF_INJECTED | LLMHF_LOWER_IL_INJECTED)))
            g_lastUserTick = GetTickCount64();
    }
    return CallNextHookEx(NULL, code, wp, lp);
}

static LRESULT CALLBACK kbdHook(int code, WPARAM wp, LPARAM lp)
{
    if (code == HC_ACTION && g_set.keyboard) {
        const KBDLLHOOKSTRUCT *k = (const KBDLLHOOKSTRUCT *)lp;
        if (!(k->flags & (LLKHF_INJECTED | LLKHF_LOWER_IL_INJECTED)))
            g_lastUserTick = GetTickCount64();
    }
    return CallNextHookEx(NULL, code, wp, lp);
}

/* ------------------------------------------------------------------ */
/* Mouvement                                                           */
/* ------------------------------------------------------------------ */

static void ampRange(int *lo, int *hi)
{
    *lo = -(g_set.amplitude - 1) / 2;
    *hi = *lo + g_set.amplitude - 1;
}

static void nextTarget(void)
{
    int lo, hi;
    ampRange(&lo, &hi);
    switch (g_set.moveType) {
    case MOVE_HORIZONTAL:
        g_tgtIdx = (g_tgtIdx + 1) % 2;
        g_tgtX = g_tgtIdx ? hi : lo; g_tgtY = 0;
        break;
    case MOVE_VERTICAL:
        g_tgtIdx = (g_tgtIdx + 1) % 2;
        g_tgtX = 0; g_tgtY = g_tgtIdx ? hi : lo;
        break;
    case MOVE_RANDOM:
        do {
            g_tgtX = lo + rand() % (hi - lo + 1);
            g_tgtY = lo + rand() % (hi - lo + 1);
        } while (g_tgtX == g_offX && g_tgtY == g_offY);
        break;
    default: { /* contour du carré : haut-gauche, haut-droit, bas-droit, bas-gauche */
        static const int cx[4] = { 0, 1, 1, 0 }, cy[4] = { 0, 0, 1, 1 };
        g_tgtIdx = (g_tgtIdx + 1) % 4;
        g_tgtX = cx[g_tgtIdx] ? hi : lo;
        g_tgtY = cy[g_tgtIdx] ? hi : lo;
        break;
    }
    }
}

static BOOL moveCursorTo(int x, int y)
{
    int vx = GetSystemMetrics(SM_XVIRTUALSCREEN), vy = GetSystemMetrics(SM_YVIRTUALSCREEN);
    int vw = GetSystemMetrics(SM_CXVIRTUALSCREEN), vh = GetSystemMetrics(SM_CYVIRTUALSCREEN);
    if (vw <= 0 || vh <= 0) return FALSE;
    INPUT in = { 0 };
    in.type = INPUT_MOUSE;
    in.mi.dx = (LONG)((((LONGLONG)(x - vx)) * 65536 + vw - 1) / vw);
    in.mi.dy = (LONG)((((LONGLONG)(y - vy)) * 65536 + vh - 1) / vh);
    in.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE | MOUSEEVENTF_VIRTUALDESK;
    return SendInput(1, &in, sizeof(in)) == 1;
}

static void startMoving(POINT at)
{
    g_active = TRUE;
    g_activeSince = GetTickCount64();
    g_origin = at;
    g_expected = at;
    g_offX = g_offY = 0;
    g_tgtIdx = -1;
    g_accum = 0;
    nextTarget();
}

static void stopMoving(BOOL returnToOrigin)
{
    if (!g_active) return;
    g_active = FALSE;
    if (returnToOrigin) {
        POINT p;
        if (GetCursorPos(&p) && p.x == g_expected.x && p.y == g_expected.y)
            moveCursorTo(g_origin.x, g_origin.y);
    }
}

static void stepMovement(double dtMs)
{
    g_accum += SPEED_PPS[g_set.speed] * dtMs / 1000.0;
    int steps = 0;
    while (g_accum >= 1.0 && steps < 64) {
        g_accum -= 1.0;
        steps++;
        if (g_offX == g_tgtX && g_offY == g_tgtY) nextTarget();
        g_offX += (g_tgtX > g_offX) - (g_tgtX < g_offX);
        g_offY += (g_tgtY > g_offY) - (g_tgtY < g_offY);
    }
    if (!steps) return;
    int x = g_origin.x + g_offX, y = g_origin.y + g_offY;
    if (x == g_expected.x && y == g_expected.y) return;
    moveCursorTo(x, y);
    POINT p;
    if (GetCursorPos(&p)) g_expected = p; /* position réelle (arrondis, bords d'écran) */
}

/* ------------------------------------------------------------------ */
/* Icône de notification                                               */
/* ------------------------------------------------------------------ */

static void trayUpdate(BOOL add)
{
    NOTIFYICONDATAW nid = { 0 };
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_wnd;
    nid.uID = TRAY_UID;
    nid.uFlags = NIF_ICON | NIF_TIP | NIF_MESSAGE | NIF_SHOWTIP;
    nid.uCallbackMessage = WM_TRAY;
    nid.hIcon = g_paused ? g_icoPaused : g_icoTray;
    wcsncpy(nid.szTip, g_tip, ARRAYSIZE(nid.szTip) - 1);
    if (add) {
        Shell_NotifyIconW(NIM_ADD, &nid);
        nid.uVersion = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nid);
    } else {
        Shell_NotifyIconW(NIM_MODIFY, &nid);
    }
}

static void trayRemove(void)
{
    NOTIFYICONDATAW nid = { 0 };
    nid.cbSize = sizeof(nid);
    nid.hWnd = g_wnd;
    nid.uID = TRAY_UID;
    Shell_NotifyIconW(NIM_DELETE, &nid);
}

static void refreshStatus(ULONGLONG idleMs)
{
    wchar_t tip[128];
    int state;
    if (g_paused) {
        state = 2;
        wcsncpy(tip, T(S_TIP_PAUSED), 127); tip[127] = 0;
    } else if (g_active) {
        state = 1;
        wcsncpy(tip, T(S_TIP_MOVING), 127); tip[127] = 0;
    } else {
        state = 0;
        ULONGLONG total = (ULONGLONG)g_set.idleSec * 1000;
        int left = (int)((total > idleMs ? total - idleMs : 0) / 1000);
        _snwprintf(tip, 128, T(S_TIP_WAITING), left);
    }
    if (state != g_iconState || wcscmp(tip, g_tip) != 0) {
        g_iconState = state;
        wcscpy(g_tip, tip);
        trayUpdate(FALSE);
    }
}

static void applyKeepAwake(void)
{
    if (g_set.keepAwake && !g_paused)
        SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);
    else
        SetThreadExecutionState(ES_CONTINUOUS);
}

static void setPaused(BOOL paused)
{
    g_paused = paused;
    if (paused) stopMoving(TRUE);
    g_lastUserTick = GetTickCount64();
    GetCursorPos(&g_lastSeen);
    applyKeepAwake();
    refreshStatus(0);
}

/* ------------------------------------------------------------------ */
/* Boucle principale (minuterie)                                       */
/* ------------------------------------------------------------------ */

static void onTick(void)
{
    ULONGLONG now = GetTickCount64();
    double dt = g_lastTick ? (double)(now - g_lastTick) : TICK_MS;
    if (dt > 250) dt = 250;
    g_lastTick = now;

    POINT p;
    BOOL havePos = GetCursorPos(&p);

    if (g_paused) { refreshStatus(0); return; }

    if (g_active) {
        /* L'utilisateur a repris la main ? */
        BOOL userMoved = havePos && (p.x != g_expected.x || p.y != g_expected.y);
        BOOL userInput = g_lastUserTick > g_activeSince;
        if (userMoved || userInput) {
            stopMoving(FALSE);
            g_lastUserTick = now;
            if (havePos) g_lastSeen = p;
        } else {
            stepMovement(dt);
        }
        refreshStatus(0);
        return;
    }

    /* En attente : un déplacement du curseur compte comme activité,
       même s'il échappe au hook (fenêtre administrateur, bureau à distance...). */
    if (havePos && (p.x != g_lastSeen.x || p.y != g_lastSeen.y)) {
        g_lastUserTick = now;
        g_lastSeen = p;
    }
    ULONGLONG idleMs = now - g_lastUserTick;
    if (g_set.keyboard) {
        LASTINPUTINFO li = { sizeof(li) };
        if (GetLastInputInfo(&li)) {
            ULONGLONG sysIdle = (ULONGLONG)(DWORD)(GetTickCount() - li.dwTime);
            if (sysIdle < idleMs) idleMs = sysIdle;
        }
    }
    if (idleMs >= (ULONGLONG)g_set.idleSec * 1000 && havePos) {
        startMoving(p);
        refreshStatus(0);
    } else {
        refreshStatus(idleMs);
    }
}

/* ------------------------------------------------------------------ */
/* Fenêtre Configuration                                                     */
/* ------------------------------------------------------------------ */

static void speedLabel(HWND dlg)
{
    int v = (int)SendDlgItemMessageW(dlg, IDC_SPEED, TBM_GETPOS, 0, 0);
    const wchar_t *w = T(v <= 3 ? S_SPEED_SLOW : (v <= 7 ? S_SPEED_MEDIUM : S_SPEED_FAST));
    wchar_t buf[32];
    _snwprintf(buf, 32, L"%d (%s)", v, w);
    SetDlgItemTextW(dlg, IDC_SPEED_LABEL, buf);
}

static HWND g_cfgDlg;
static int  g_langBefore;

/* Pose tous les textes de la fenêtre dans la langue courante. */
static void configTexts(HWND dlg)
{
    SetWindowTextW(dlg, T(S_CFG_TITLE));
    SetDlgItemTextW(dlg, IDC_LBL_LANG, T(S_CFG_LANG));
    SetDlgItemTextW(dlg, IDC_LBL_IDLE, T(S_CFG_IDLE));
    SetDlgItemTextW(dlg, IDC_LBL_SECONDS, T(S_CFG_SECONDS));
    SetDlgItemTextW(dlg, IDC_LBL_ZONE, T(S_CFG_ZONE));
    SetDlgItemTextW(dlg, IDC_LBL_PIXELS, T(S_CFG_PIXELS));
    SetDlgItemTextW(dlg, IDC_LBL_SPEED, T(S_CFG_SPEED));
    SetDlgItemTextW(dlg, IDC_LBL_TYPE, T(S_CFG_TYPE));
    SetDlgItemTextW(dlg, IDC_KEEPAWAKE, T(S_CFG_KEEPAWAKE));
    SetDlgItemTextW(dlg, IDC_KEYBOARD, T(S_CFG_KEYBOARD));
#ifdef MOUSIGGLER_INSTALLED
#ifdef MOUSIGGLER_STORE
    {
        wchar_t note[512];
        _snwprintf(note, 512, L"%s\n%s", T(S_CFG_NOTE_SAVED), T(S_CFG_STARTUP_STORE));
        SetDlgItemTextW(dlg, IDC_NOTE, note);
        ShowWindow(GetDlgItem(dlg, IDC_STARTUP), SW_HIDE);
    }
#else
    SetDlgItemTextW(dlg, IDC_NOTE, T(S_CFG_NOTE_SAVED));
#endif
    SetDlgItemTextW(dlg, IDC_STARTUP, T(S_CFG_STARTUP));
    SetDlgItemTextW(dlg, IDC_SHOWWELCOME, T(S_CFG_SHOWWELCOME));
#else
    SetDlgItemTextW(dlg, IDC_NOTE, T(S_CFG_NOTE));
#endif
    SetDlgItemTextW(dlg, IDOK, T(S_BTN_OK));
    SetDlgItemTextW(dlg, IDCANCEL, T(S_BTN_CANCEL));
    speedLabel(dlg);
    HWND cb = GetDlgItem(dlg, IDC_TYPE);
    int sel = (int)SendMessageW(cb, CB_GETCURSEL, 0, 0);
    SendMessageW(cb, CB_RESETCONTENT, 0, 0);
    for (int i = 0; i < MOVE_COUNT; i++)
        SendMessageW(cb, CB_ADDSTRING, 0, (LPARAM)T(MOVE_TEXT[i]));
    SendMessageW(cb, CB_SETCURSEL, sel >= 0 ? sel : g_set.moveType, 0);
}

static INT_PTR CALLBACK optionsProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (msg) {
    case WM_INITDIALOG: {
        SendMessageW(dlg, WM_SETICON, ICON_SMALL, (LPARAM)g_icoTray);
        SendDlgItemMessageW(dlg, IDC_IDLE_SPIN, UDM_SETRANGE32, IDLE_MIN, IDLE_MAX);
        SendDlgItemMessageW(dlg, IDC_IDLE_SPIN, UDM_SETPOS32, 0, g_set.idleSec);
        SendDlgItemMessageW(dlg, IDC_AMP_SPIN, UDM_SETRANGE32, AMP_MIN, AMP_MAX);
        SendDlgItemMessageW(dlg, IDC_AMP_SPIN, UDM_SETPOS32, 0, g_set.amplitude);
        SendDlgItemMessageW(dlg, IDC_SPEED, TBM_SETRANGE, TRUE, MAKELPARAM(1, 10));
        SendDlgItemMessageW(dlg, IDC_SPEED, TBM_SETPOS, TRUE, g_set.speed);
        g_cfgDlg = dlg;
        g_langBefore = g_lang;
        for (int l = 0; l < LANG_COUNT; l++)
            SendDlgItemMessageW(dlg, IDC_LANG, CB_ADDSTRING, 0, (LPARAM)LANG_NAMES[l]);
        SendDlgItemMessageW(dlg, IDC_LANG, CB_SETCURSEL, g_lang, 0);
        configTexts(dlg);
        CheckDlgButton(dlg, IDC_KEEPAWAKE, g_set.keepAwake ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(dlg, IDC_KEYBOARD, g_set.keyboard ? BST_CHECKED : BST_UNCHECKED);
#ifdef MOUSIGGLER_INSTALLED
        CheckDlgButton(dlg, IDC_STARTUP, startupEnabled() ? BST_CHECKED : BST_UNCHECKED);
        CheckDlgButton(dlg, IDC_SHOWWELCOME, g_showWelcome ? BST_CHECKED : BST_UNCHECKED);
#endif
        SetForegroundWindow(dlg);
        return TRUE;
    }
    case WM_HSCROLL:
        if ((HWND)lp == GetDlgItem(dlg, IDC_SPEED)) speedLabel(dlg);
        break;
    case WM_COMMAND:
        if (LOWORD(wp) == IDC_LANG && HIWORD(wp) == CBN_SELCHANGE) {
            /* aperçu immédiat de la langue choisie */
            g_lang = clampi((int)SendDlgItemMessageW(dlg, IDC_LANG, CB_GETCURSEL, 0, 0), 0, LANG_COUNT - 1);
            configTexts(dlg);
            return TRUE;
        }
        if (LOWORD(wp) == IDOK) {
            BOOL ok;
            int idle = (int)GetDlgItemInt(dlg, IDC_IDLE_EDIT, &ok, FALSE);
            if (!ok || idle < IDLE_MIN || idle > IDLE_MAX) {
                MessageBoxW(dlg, T(S_ERR_IDLE), APP_NAME, MB_ICONWARNING);
                SetFocus(GetDlgItem(dlg, IDC_IDLE_EDIT));
                return TRUE;
            }
            int amp = (int)GetDlgItemInt(dlg, IDC_AMP_EDIT, &ok, FALSE);
            if (!ok || amp < AMP_MIN || amp > AMP_MAX) {
                MessageBoxW(dlg, T(S_ERR_AMP), APP_NAME, MB_ICONWARNING);
                SetFocus(GetDlgItem(dlg, IDC_AMP_EDIT));
                return TRUE;
            }
            stopMoving(TRUE);
            g_set.idleSec = idle;
            g_set.amplitude = amp;
            g_set.speed = clampi((int)SendDlgItemMessageW(dlg, IDC_SPEED, TBM_GETPOS, 0, 0), 1, 10);
            g_set.moveType = clampi((int)SendDlgItemMessageW(dlg, IDC_TYPE, CB_GETCURSEL, 0, 0), 0, MOVE_COUNT - 1);
            g_set.keepAwake = IsDlgButtonChecked(dlg, IDC_KEEPAWAKE) == BST_CHECKED;
            g_set.keyboard = IsDlgButtonChecked(dlg, IDC_KEYBOARD) == BST_CHECKED;
#ifdef MOUSIGGLER_INSTALLED
            BOOL st = IsDlgButtonChecked(dlg, IDC_STARTUP) == BST_CHECKED;
            if (st != startupEnabled()) setStartup(st);
            g_showWelcome = IsDlgButtonChecked(dlg, IDC_SHOWWELCOME) == BST_CHECKED;
            saveSettings();
#endif
            applyKeepAwake();
            g_lastUserTick = GetTickCount64();
            EndDialog(dlg, IDOK);
            return TRUE;
        }
        if (LOWORD(wp) == IDCANCEL) {
            g_lang = g_langBefore;   /* on annule aussi le changement de langue */
            EndDialog(dlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static void showConfig(void)
{
    if (g_optionsOpen) {
        if (g_cfgDlg) SetForegroundWindow(g_cfgDlg);
        return;
    }
    g_optionsOpen = TRUE;
    DialogBoxParamW(g_inst, MAKEINTRESOURCEW(IDD_OPTIONS), g_wnd, optionsProc, 0);
    g_cfgDlg = NULL;
    g_optionsOpen = FALSE;
    g_iconState = -1;          /* infobulle à retraduire */
    refreshStatus(0);
}

static void showAbout(void)
{
    static BOOL open;
    if (open) return;
    open = TRUE;
    wchar_t buf[2048], tail[MAX_PATH + 256];
    _snwprintf(buf, 2048, T(S_ABOUT), APP_VERSION_W, T(EDITION_TEXT), APP_AUTHOR);
#ifdef MOUSIGGLER_INSTALLED
    _snwprintf(tail, MAX_PATH + 256, T(S_ABOUT_INSTALLED), g_iniPath);
#else
    _snwprintf(tail, MAX_PATH + 256, L"%s", T(S_ABOUT_PORTABLE));
#endif
    wcsncat(buf, tail, 2047 - wcslen(buf));
    wcsncat(buf, T(S_ABOUT_LICENSE), 2047 - wcslen(buf));
    MSGBOXPARAMSW mb = { sizeof(mb) };
    mb.hwndOwner = g_wnd;
    mb.hInstance = g_inst;
    mb.lpszText = buf;
    mb.lpszCaption = T(S_ABOUT_TITLE);
    mb.dwStyle = MB_OK | MB_USERICON | MB_TOPMOST;
    mb.lpszIcon = MAKEINTRESOURCEW(IDI_APP);
    MessageBoxIndirectW(&mb);
    open = FALSE;
}

/* ------------------------------------------------------------------ */
/* Fenêtre de lancement                                                */
/* ------------------------------------------------------------------ */

static HFONT g_titleFont;

static INT_PTR CALLBACK welcomeProc(HWND dlg, UINT msg, WPARAM wp, LPARAM lp)
{
    (void)lp;
    switch (msg) {
    case WM_INITDIALOG: {
        HICON big = (HICON)LoadImageW(g_inst, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON,
                                      GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), 0);
        SendMessageW(dlg, WM_SETICON, ICON_BIG, (LPARAM)big);
        SendMessageW(dlg, WM_SETICON, ICON_SMALL, (LPARAM)g_icoTray);
        LOGFONTW lf = { 0 };
        HFONT base = (HFONT)SendMessageW(dlg, WM_GETFONT, 0, 0);
        GetObjectW(base, sizeof(lf), &lf);
        lf.lfHeight = lf.lfHeight * 2;
        lf.lfWeight = FW_BOLD;
        g_titleFont = CreateFontIndirectW(&lf);
        SendDlgItemMessageW(dlg, IDC_WELCOME_TITLE, WM_SETFONT, (WPARAM)g_titleFont, TRUE);

        wchar_t buf[1024];
        _snwprintf(buf, 1024, T(S_WELCOME), g_set.idleSec);
        SetDlgItemTextW(dlg, IDOK, T(S_BTN_OK));
        SetDlgItemTextW(dlg, IDCANCEL, T(S_BTN_CANCEL));
        SetDlgItemTextW(dlg, IDC_WELCOME_TEXT, buf);
        SetForegroundWindow(dlg);
        return TRUE;
    }
    case WM_COMMAND:
        if (LOWORD(wp) == IDOK || LOWORD(wp) == IDCANCEL) {
            EndDialog(dlg, LOWORD(wp));
            return TRUE;
        }
        break;
    case WM_DESTROY:
        if (g_titleFont) { DeleteObject(g_titleFont); g_titleFont = NULL; }
        break;
    }
    return FALSE;
}

/* ------------------------------------------------------------------ */
/* Menu                                                                */
/* ------------------------------------------------------------------ */

static void showMenu(void)
{
    HMENU m = CreatePopupMenu();
    AppendMenuW(m, MF_STRING | (g_paused ? MF_CHECKED : 0), IDM_PAUSE, T(g_paused ? S_MENU_RESUME : S_MENU_PAUSE));
    AppendMenuW(m, MF_STRING, IDM_OPTIONS, T(S_MENU_CONFIG));
    AppendMenuW(m, MF_STRING, IDM_ABOUT, T(S_MENU_ABOUT));
#ifndef MOUSIGGLER_STORE
    AppendMenuW(m, MF_STRING, IDM_KOFI, T(S_MENU_KOFI));
#endif
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, IDM_STOP, T(S_MENU_STOP));

    POINT pt;
    GetCursorPos(&pt);
    SetForegroundWindow(g_wnd);
    UINT cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, pt.x, pt.y, 0, g_wnd, NULL);
    PostMessageW(g_wnd, WM_NULL, 0, 0);
    DestroyMenu(m);
    if (cmd) PostMessageW(g_wnd, WM_COMMAND, cmd, 0);
}

/* ------------------------------------------------------------------ */
/* Fenêtre cachée                                                      */
/* ------------------------------------------------------------------ */

static LRESULT CALLBACK wndProc(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    if (msg == g_msgTaskbarCreated && msg != 0) { /* explorer redémarré */
        trayUpdate(TRUE);
        return 0;
    }
    switch (msg) {
    case WM_TIMER:
        if (wp == TIMER_TICK) onTick();
        return 0;
    case WM_TRAY:
        switch (LOWORD(lp)) {
        case NIN_SELECT:
        case NIN_KEYSELECT:
        case WM_CONTEXTMENU:
            showMenu();
            break;
        }
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDM_PAUSE:   setPaused(!g_paused); break;
        case IDM_OPTIONS: showConfig(); break;
        case IDM_ABOUT:   showAbout(); break;
        case IDM_KOFI:    ShellExecuteW(NULL, L"open", KOFI_URL, NULL, NULL, SW_SHOWNORMAL); break;
        case IDM_STOP:    DestroyWindow(w); break;
        }
        return 0;
    case WM_POWERBROADCAST:
        if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) {
            stopMoving(FALSE);
            g_lastUserTick = GetTickCount64();
            applyKeepAwake();
        }
        return TRUE;
    case WM_ENDSESSION:
        if (wp) { trayRemove(); }
        return 0;
    case WM_DESTROY:
        KillTimer(w, TIMER_TICK);
        stopMoving(TRUE);
        trayRemove();
        SetThreadExecutionState(ES_CONTINUOUS);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

static HICON loadTrayIcon(int id)
{
    HICON h = NULL;
    if (FAILED(LoadIconMetric(g_inst, MAKEINTRESOURCEW(id), LIM_SMALL, &h)) || !h)
        h = (HICON)LoadImageW(g_inst, MAKEINTRESOURCEW(id), IMAGE_ICON,
                              GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), 0);
    return h;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, PWSTR cmd, int show)
{
    (void)prev; (void)cmd; (void)show;
    g_inst = inst;
#ifdef MOUSIGGLER_INSTALLED
    initPaths();
    loadSettings();
#endif

    HANDLE mutex = CreateMutexW(NULL, TRUE, L"Local\\Mousiggler.SingleInstance");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        MessageBoxW(NULL, T(S_ALREADY), APP_NAME, MB_ICONINFORMATION);
        return 0;
    }

    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_UPDOWN_CLASS | ICC_BAR_CLASSES | ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);

    if (!parseCommandLine()) { CloseHandle(mutex); return 0; }

    srand((unsigned)GetTickCount64());
    g_icoTray = loadTrayIcon(IDI_TRAY);
    g_icoPaused = loadTrayIcon(IDI_PAUSED);

    BOOL showWelcome = TRUE;
#ifdef MOUSIGGLER_INSTALLED
    /* Édition installée : fenêtre d'accueil au premier lancement, ensuite seulement si demandé. */
    showWelcome = g_showWelcome || !g_firstRunDone;
#endif
    if (showWelcome &&
        DialogBoxParamW(inst, MAKEINTRESOURCEW(IDD_WELCOME), NULL, welcomeProc, 0) != IDOK) {
        CloseHandle(mutex);
        return 0;
    }
#ifdef MOUSIGGLER_INSTALLED
    if (!g_firstRunDone) { g_firstRunDone = 1; saveSettings(); }
#endif

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = wndProc;
    wc.hInstance = inst;
    wc.lpszClassName = L"MousigglerHidden";
    RegisterClassW(&wc);
    /* Fenêtre de premier niveau invisible (et non message-only) pour recevoir TaskbarCreated. */
    g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, APP_NAME, WS_POPUP,
                            0, 0, 0, 0, NULL, NULL, inst, NULL);
    if (!g_wnd) return 1;

    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");
    ChangeWindowMessageFilterEx(g_wnd, g_msgTaskbarCreated, MSGFLT_ALLOW, NULL);

    g_lastUserTick = GetTickCount64();
    GetCursorPos(&g_lastSeen);
    _snwprintf(g_tip, 128, L"Mousiggler");
    trayUpdate(TRUE);
    applyKeepAwake();

    g_hookMouse = SetWindowsHookExW(WH_MOUSE_LL, mouseHook, inst, 0);
    g_hookKbd = SetWindowsHookExW(WH_KEYBOARD_LL, kbdHook, inst, 0);

    SetTimer(g_wnd, TIMER_TICK, TICK_MS, NULL);
    refreshStatus(0);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    if (g_hookMouse) UnhookWindowsHookEx(g_hookMouse);
    if (g_hookKbd) UnhookWindowsHookEx(g_hookKbd);
    CloseHandle(mutex);
    return 0;
}
