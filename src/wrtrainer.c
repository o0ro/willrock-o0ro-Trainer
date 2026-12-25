/*
 * Will Rock Speedrun Trainer - ddraw.dll proxy
 * v2.25: radar (enemies red, items yellow, secrets light blue, triangle = higher / lower), arrow to the nearest enemy,
 *        enemy counter, ESP for secrets (page "ESP"); level statistics in the small HUD: time, run speed, kills, secrets,
 *        gold; difficulty can be changed while playing (page "Combat & aimbot"); arena waves: growing waves of enemies
 *        around the player, with supplies (page "Spawning", single player only); 9 saved positions per level, kept in
 *        wrt_positions.cfg. Settings of all this are saved in wrt_settings.cfg, the ESP for secrets in the profiles, the
 *        difficulty not at all. The trainer rests while the photo mode of the graphics mod runs; fly mode does not move
 *        the player while the game is paused.
 * v2.24: mouse buttons 3-5 (wheel click, side buttons) really work as keys: the game takes the mouse exclusively, so Windows
 *        reports no buttons; they are now read from the game's DirectInput mouse (asked for 8 instead of 4 buttons).
 * v2.23: menu rebuilt: fixed-size panel with a category list on the left (no main page any more), columns name / value /
 *        key, section headings, status line. Sorted anew: "Combat & aimbot" (damage, freeze, kill all, aimbot), one page
 *        for all spawning, "Settings" (language, menu size, small HUD, keys); the debug page is gone.
 *        Keyboard: arrows + Enter, Page Up/Down = previous/next category, Backspace = back, Esc = close (the last three
 *        groups are hidden from the game while the menu is open; category and back keys can be changed).
 *        Menu size selectable (auto = by screen size, saved as "menusize N"); the menu is drawn above the ESP boxes.
 * v2.22: menu pages "Keys": every trainer function can get its own key (click, press the key; Shift/Ctrl + key works;
 *        right click = no key), saved in wrt_keys.cfg. Warns if the game (controls.ini) or the graphics mod uses the
 *        key; the game gets no keyboard input while a key is being chosen.
 * v2.21: teleport = F7, game speed = F8 (F1/F2 are quick save/load in many setups, see bin\controls.ini)
 * v2.20: game speed slider 0.1x-3x (F2 = on/off, stub at 0x510ADC on top of the game's own factor [0x6354E8]);
 *        teleport to the crosshair (F1)
 * v2.19: load menu no longer crashes on savegames without a preview picture (the game passes a null picture on).
 * v2.18: DirectDraw hooks are renewed after every DirectDrawCreateEx (Windows' apphelp.dll resets the vtable
 *        slots each time; without this the overlay and all keys were dead).
 * v2.17: real line of sight (the game's ray test 0x4DEFD0): aimbot only takes targets that are not behind
 *        walls and aims at the visible part; ESP draws hidden enemies/items grey. Old z-buffer test removed.
 * v2.16: dark background behind the compact HUD; difficulty shown (game options [0x64FF5C]+0xAC);
 *        slider "damage to enemies" x1..x10 (patch of the NPC damage handler 0x54BD10, in profiles)
 * v2.15: compact HUD position selectable (6 places, saved in wrt_settings.cfg as "hudpos N");
 *        diskobolus moved to "large enemies & bosses"
 * v2.14: mouse menu (F5) opens centred on screen with a bigger font (+15 %, own 20 px atlas cells, row 19 px);
 *        compact HUD stays bottom right in the normal font. Font atlas now 512x256.
 * v2.13: item spawning (health, armour, gold/treasures, weapons, ammo, power-ups, misc), same path as
 *        enemies with entity class "item" (as in the levels), own count slider, Shift+F11 = again
 * v2.12: all trainer files in their own folder bin\\wrtrainer\\ (profiles, boxes, language, log, dumps);
 *        configs missing there are read once from the old place in bin\\
 * v2.11: ESP projection chosen by the main camera's vertical FOV ([0x98E828]+0x150, the value the game
 *        builds P[5] from) out of all projections of the frame -> no more flicker; F4 also logs the
 *        transform sequence of 4 frames to wrt_log.txt
 * v2.10: ESP projection fix: the game sets VIEW first and PROJECTION afterwards (0x4BF7BB/0x4BF7D7),
 *        so each VIEW now gets the PROJECTION that follows it (with the graphics mod Hor+ the
 *        previous projection belonged to another camera -> shifted boxes); item ESP works on its own
 * v2.9: FPS limit and FOV slider removed (moved to the graphics mod wrgfx / dsound.dll, F6 menu);
 *       title without FPS (was a binary patch of v2.8); old fps=/fov= profile keys are ignored
 * v2.8: aimbot option "only targets within ESP range" (also stored in profiles)
 * v2.7.5: alt-tab crash fixed: g_devFrame still held the destroyed device of the last unpresented
 *         frame; cleared on every new device, only the newest device is used
 * v2.7.4: font texture is a plain video-memory surface (no D3D texture management, which is tied
 *         to the Direct3D object the game destroys on alt-tab); lost texture is released + rebuilt
 * v2.7.3: font texture dropped and rebuilt on every new D3D device (game rebuilds video on alt-tab);
 *         step-by-step log of the first frames after a rebuild
 * v2.7.2: alt-tab safety: overlay paused while surfaces are lost, own surfaces/texture dropped (not
 *         released) when the game creates a new DirectDraw object; event log wrt_log.txt
 * v2.7.1: fix endless recursion in spawnLabel (froze the game on the spawn page)
 * v2.7: item ESP like enemy ESP (template name, size from the box editor), ESP range sliders,
 *       F11 = spawn last enemy again, language menu (Deutsch / English)
 * v2.6: harpy offset moved into the box editor and saved in wrt_boxes.cfg (no longer in profiles)
 * v2.5: menu rebuilt into sub-pages (Spieler, Bewegung, Anzeige, Aimbot, Spawnen, Level, Profile, Debug);
 *       sliders (speed, jump height, FPS limit, FOV, aimbot radius/speed, harpy offset, box editor);
 *       FOV via the game camera (0x569FF0); box editor with save file wrt_boxes.cfg; profiles
 *       (wrt_profiles.cfg) loaded per level / at game start; spawn sub-menu with count;
 *       head/chest aim option removed
 * v2.4: crocodile box -30 % and 1 m lower (per-type vertical box offset)
 * v2.3: satyr box 2.5 m
 * v2.2: proportional widths for big enemies, satyr 1.7 m, diskobolus wider, harpy box/aim
 *       point shifted forward along its facing (menu: 0..4 m, default 1 m)
 * v2.1: ESP box sizes from the user's list (table, prefix match), harpy (bird) added
 * v2.0: spawn list: height offset per type (crocodile +2 m), Zeus 30 m, boss names,
 *       satyr sniper / flexible skeleton variants
 * v1.9: spawn list with explicit entity classes (gladiator variants, skeleton variants),
 *       class fallback tpl+0x44 -> template name (no more inert "dynamic"), bosses spawn
 *       further away, crashing types (mino_small, bird) removed
 * v1.8: MP spawn points: all naming variants (start_pos, start_pos_N, start_posN, start_pos0N),
 *       switch moved into the MP map list; enemy spawning 3 m in front of the player
 *       (template -> 0x4E6620 instance -> 0x507EA0 entity, like the level loader 0x536EF0)
 * v1.7: MP maps: teleport to start_pos_N (SP code only knows "start_pos"); automatic on
 *       entering an mpdm map + menu entry to cycle spawn points 1..20
 * v1.6: all overlay text drawn on the GPU from a font texture (no per-frame GDI / uploads),
 *       separate NPC / item caches (items were crowded out), MP maps in the level selector,
 *       minotaur box halved
 * v1.5: performance: no more GetDC on the game's back buffer (forced a full-frame GPU
 *       read-back every frame). Boxes / FOV circle are drawn with the game's D3D device
 *       (pre-transformed line lists), text goes through a small system-memory surface that
 *       is colour-key blitted. FPS counter. Z-buffer LOS removed (readback is not real
 *       depth under the Windows DirectDraw emulation). Perseus box doubled.
 * v1.4: D3D hooks re-installed when the game rebuilds Direct3D (level selector restart unloads
 *       d3dim700 -> fresh vtables); no stale camera; W-buffer aware LOS (SetRenderState ZENABLE);
 *       box size per NPC template (node+0x20 -> template name), template name shown at the box
 * v1.3: camera pick uses node eye (+1.6) and only corrects offsets > 2 m; LOS default off
 *       with z-buffer debug readout; aimbot "beim Schiessen" uses the DInput left button;
 *       ESP target list cached (rebuilt every 10 frames), items limited to 60 m;
 *       "Inventar behalten" removed from the UI; dump follows NPC node pointers
 * v1.2: ESP picks the VIEW whose camera is nearest the player's eye (reflection cameras
 *       were picked before) + residual offset correction; item boxes; line-of-sight via
 *       z-buffer; aimbot (FOV radius, smoothing, visible-only); compact HUD;
 *       inventory carry-over default off + load-hitch detection; dump includes nearest NPCs
 * v1.1: ESP (red boxes around $NPC entities; D3D7 SetTransform hook for view/projection),
 *       inventory carry-over waits for the player to be rebuilt and applies twice
 * v1.0.1: start mode = current game mode ([[0x98E850]+0x28], 1 = singleplayer) instead of -1
 *         (-1 caused "Waiting for Server")
 * v1.0: level selector now starts levels like the main menu (msg 0x3EA -> StartGame
 *       0x534360, correct spawn point); optional inventory carry-over (snapshot/restore)
 * v0.9: level selector sub-menu (posts GS_MSG_LOAD_LEVEL 0x3EC like the game does),
 *       fly strafe A/D fixed
 * v0.8: rewrite around one menu model (HUD + hotkeys + mouse):
 *       - mouse menu (F5) with own cursor; game mouse blocked via DirectInput hook
 *       - debug commands (Alt+1/5/6/8) injected as key presses via DirectInput
 *       - power-ups split: give (Num5) / infinite (Num6); gold moved to Num*
 *       - more speed steps, super-jump levels, low FPS-limit steps
 *       - saved position cleared on level change (level string @0x98E718)
 *       - fly / noclip mode (Num-)
 * v0.7: HUD bottom-right, infinite power-ups, speed, super jump, FPS cap
 * v0.6: armor, power-ups, gold
 * v0.5: pos save/load via scene-node matrix, infinite magazine, all weapons
 * v0.4: infinite ammo, save/load position, live HP/pos, weapon dump
 * v0.3: keys moved off game binds (controls.ini uses F1/F2)
 * v0.2: all ddraw exports forwarded (fix AcquireDDThreadLock error)
 * v0.1: overlay, god mode toggle, player-data dump for analysis
 *
 * Built freestanding (no CRT, no Windows SDK) with clang + lld-link.
 * Place as InstallDir\bin\ddraw.dll. Delete the file to uninstall.
 */
typedef unsigned int   u32;
typedef unsigned char  u8;
typedef int            BOOL;
typedef long           HRESULT;
typedef void*          HANDLE;
#define WINAPI __stdcall
#define IMP __declspec(dllimport)
#define NULL ((void*)0)
#define TITLE "WILL ROCK TRAINER v2.25 - NOT FOR RUNS"

/* ---- kernel32 ---- */
IMP void*  WINAPI LoadLibraryA(const char*);
IMP void*  WINAPI GetModuleHandleA(const char*);
IMP u32    WINAPI GetModuleFileNameA(void*, char*, u32);
IMP void*  WINAPI GetProcAddress(void*, const char*);
IMP u32    WINAPI GetSystemDirectoryA(char*, u32);
IMP BOOL   WINAPI VirtualProtect(void*, u32, u32, u32*);
IMP BOOL   WINAPI IsBadReadPtr(const void*, u32);
IMP HANDLE WINAPI CreateFileA(const char*, u32, u32, void*, u32, u32, HANDLE);
IMP BOOL   WINAPI WriteFile(HANDLE, const void*, u32, u32*, void*);
IMP BOOL   WINAPI ReadFile(HANDLE, void*, u32, u32*, void*);
IMP BOOL   WINAPI CloseHandle(HANDLE);
IMP BOOL   WINAPI CreateDirectoryA(const char*, void*);
IMP u32    WINAPI GetCurrentProcessId(void);
IMP BOOL   WINAPI DisableThreadLibraryCalls(void*);
IMP BOOL   WINAPI QueryPerformanceCounter(void*);
IMP BOOL   WINAPI QueryPerformanceFrequency(void*);
IMP u32    WINAPI GetTickCount(void);
/* ---- user32 ---- */
IMP short  WINAPI GetAsyncKeyState(int);
IMP u32    WINAPI MapVirtualKeyA(u32, u32);
IMP void*  WINAPI GetForegroundWindow(void);
IMP u32    WINAPI GetWindowThreadProcessId(void*, u32*);
/* ---- gdi32 ---- */
IMP int    WINAPI SetBkMode(void*, int);
IMP u32    WINAPI SetTextColor(void*, u32);
IMP BOOL   WINAPI TextOutA(void*, int, int, const char*, int);
IMP void*  WINAPI CreateFontA(int,int,int,int,int,u32,u32,u32,u32,u32,u32,u32,u32,const char*);
IMP void*  WINAPI SelectObject(void*, void*);
IMP BOOL   WINAPI DeleteObject(void*);
IMP BOOL   WINAPI GetTextExtentPoint32A(void*, const char*, int, int*);
IMP void*  WINAPI CreateSolidBrush(u32);
IMP void*  WINAPI CreatePen(int, int, u32);
IMP BOOL   WINAPI Rectangle(void*, int, int, int, int);
IMP BOOL   WINAPI Polygon(void*, const int*, int);
IMP void*  WINAPI GetStockObject(int);
IMP BOOL   WINAPI Ellipse(void*, int, int, int, int);

static int g_lang;                        /* 0 Deutsch, 1 English */
static int g_hudPos;                      /* compact HUD: 0 bottom right, 1 bottom left, 2 top right, 3 top left, 4 middle right, 5 middle left */
#define NHUDPOS 6
static const char* g_hudPosDe[NHUDPOS] = { "unten rechts", "unten links", "oben rechts", "oben links", "Mitte rechts", "Mitte links" };
static const char* g_hudPosEn[NHUDPOS] = { "bottom right", "bottom left", "top right", "top left", "middle right", "middle left" };
#define WRT_DIR "wrtrainer"               /* own folder below bin (game working directory) */
#define TR(de, en) (g_lang ? (en) : (de))

/* compiler may emit these */
void* memset(void* d, int c, u32 n) { u8* p = d; while (n--) *p++ = (u8)c; return d; }
void* memcpy(void* d, const void* s, u32 n) { u8* p = d; const u8* q = s; while (n--) *p++ = *q++; return d; }
int _fltused = 0;

/* ================================================================ */
/* Game addresses (WillRock.exe, build 2003-07-30, ImageBase 0x400000) */
#define ADDR_PLAYER_PTR   0x00641BF8u   /* -> player object */
#define ADDR_LEVEL_NAME   0x0098E718u   /* char[]: current level path (game does strstr "lev_") */
#define ADDR_FRAME_DT     0x0098E9F4u   /* float: frame delta time */
#define ADDR_IAT_DINPUT   0x009B14B4u   /* IAT slot DINPUT!DirectInputCreateW */
#define ADDR_MSGSYS       0x008FA960u   /* game message system object */
#define ADDR_GAMESTATE_P  0x0098E84Cu   /* -> game state object (receiver of GS_MSG_*) */
#define FN_POST_MESSAGE   0x004D04C0u   /* thiscall(msgsys, target, msgId, data, flags), ret 0x10 */
#define GS_MSG_LOAD_LEVEL 0x3ECu
#define ADDR_GAME_P       0x009A01DCu   /* -> game object (main menu posts START_GAME here) */
#define GM_MSG_START_GAME 0x3EAu        /* handler 0x534926 -> StartGame 0x534360 */
#define ADDR_NETGAME_P    0x0098E850u   /* -> object, +0x28 = game mode 1..4 (0x50D8B0) */
#define FN_NEXT_ENTITY    0x005086A0u   /* ecx = current (0 = first) -> next '$ENT' object */
#define ADDR_WORLD_P      0x0098E81Cu   /* -> scene world (instance list) */
#define FN_FIND_INSTANCE  0x004E6D90u   /* thiscall(world, name) -> instance ('AINS'), name at +0x18, ret 4 */
#define FN_CREATE_INST    0x004E6620u   /* thiscall(world, tpl, transformRec, -1) -> instance, ret 0xC */
#define FN_CREATE_ENTITY  0x00507EA0u   /* fastcall(ecx=className, edx=instance, 0, 0) -> entity, 0 = failed, ret 8 */
#define FN_DELETE_INST    0x004E6CD0u   /* thiscall(world, instance), ret 4 */
#define ADDR_CAMERA_P     0x0098E828u   /* -> main camera (read only): +0x30 position, +0x150 vertical FOV in degrees */
#define FN_LINE_OF_SIGHT  0x004DEFD0u   /* thiscall(world, from, to, flags, filter, hit) -> 1 = free, ret 0x14 */
#define LOS_FILTER_VT     0x005FA0E0u   /* vtable of the game's object filter for ray tests */
#define ADDR_STATS_P      0x006500D0u   /* -> level statistics (read only, see levelStat), 0 while the game shuts down */
#define ADDR_SECRETS_P    0x0064FFBCu   /* -> list of the secret zones (read only, see secretsCollect), may be 0 */
#define SECRET_VT         0x006064ECu   /* vtable of the volume in a secret zone */
#define ENT_TAG_NPC       0x244E5043u   /* '$NPC' at +0x14 */
#define NPC_HEALTH_OFS    0xD0          /* float, same base class as player */
#define ENT_TAG_ITEM      0x2449544Du   /* '$ITM' */
#define PLR_PITCH_OFS     0x1BB         /* float: 90 - pitch (degrees) */
#define PLR_CURWPN_OFS    0x1B3         /* int: current weapon slot */
#define WPN_EYE_OFS       0xD8          /* float[3]: eye position (player + 1.6) */

#define PLR_TAG_OFS       0x14
#define PLR_TAG           0x504C5952u   /* 'PLYR' */
#define PLR_FLAGS_OFS     0x1F3
#define PLR_FLAG_GOD      0x4u
#define PLR_HEALTH_OFS    0xD0          /* float */
#define PLR_POS_OFS       0xD8          /* float[3]: copy of node translation */
#define PLR_POS2_OFS      0x24F         /* float[3]: copy */
#define PLR_NODE_OFS      0xC0          /* -> scene node, matrix at +0x60 */
#define NODE_MATRIX_OFS   0x60          /* float[16]: rows right/up/forward/translation */
#define PLR_NETFLAGS_OFS  0x108         /* dirty bits */
#define PLR_WEAPONS_OFS   0x1AF         /* -> Weapon*[11] */
#define PLR_ARMOR_OFS     0x203         /* float */
#define PLR_GOLD_OFS      0x207         /* float */
#define PLR_STATIDX_OFS   0x21F         /* int: number of the player in the level statistics */
#define PLR_POWERUP_OFS   0x223         /* 3 x {int state, float timer} */
#define PLR_VEL_OFS       0x277         /* float[3] velocity */
#define PLR_FALL_OFS      0x28F         /* float: fall accumulator */
#define NUM_WEAPONS       11
#define WPN_FLAGS_OFS     0x16B
#define WPN_FLAG_OWNED    0x1u
#define WPN_MAXAMMO_OFS   0x173
#define WPN_AMMO_OFS      0x19B
#define WPN_CLIPMAX_OFS   0x1A7
#define WPN_CLIP_OFS      0x1AB
#define POWERUP_TIME      30.0f

/* code immediates: mov dword [esi+0x267/0x26B], imm32 (walk/run max speed + accel) */
#define CODE_WALK_SPEED   0x0041F79Eu   /* 5.0  */
#define CODE_WALK_ACCEL   0x0041F7A8u   /* 30.0 */
#define CODE_RUN_SPEED    0x0041F844u   /* 10.0 */
#define CODE_RUN_ACCEL    0x0041F84Eu   /* 90.0 */

/* DirectInput scancodes for injected debug keys */
#define DIK_LALT 0x38

/* Virtual keys (free in controls.ini / willrock.ini) */
#define VK_F3 0x72
#define VK_F4 0x73
#define VK_F5 0x74
#define VK_NUM0 0x60
#define VK_NUM1 0x61
#define VK_NUM2 0x62
#define VK_NUM3 0x63
#define VK_NUM4 0x64
#define VK_NUM5 0x65
#define VK_NUM6 0x66
#define VK_NUM7 0x67
#define VK_NUM8 0x68
#define VK_NUM9 0x69
#define VK_MUL  0x6A
#define VK_SUB  0x6D

/* ================================================================ */
typedef HRESULT (WINAPI *PFN_DDCreateEx)(void*, void**, void*, void*);
typedef HRESULT (WINAPI *PFN_DDEnumA)(void*, void*);
typedef HRESULT (WINAPI *PFN_CreateSurface)(void*, void*, void**, void*);
typedef HRESULT (WINAPI *PFN_Blt)(void*, void*, void*, void*, u32, void*);
typedef HRESULT (WINAPI *PFN_BltFast)(void*, u32, u32, void*, void*, u32);
typedef HRESULT (WINAPI *PFN_Flip)(void*, void*, u32);
typedef HRESULT (WINAPI *PFN_GetAttached)(void*, void*, void**);
typedef HRESULT (WINAPI *PFN_GetDC)(void*, void**);
typedef HRESULT (WINAPI *PFN_ReleaseDC)(void*, void*);
typedef HRESULT (WINAPI *PFN_GetSurfDesc)(void*, void*);
typedef u32     (WINAPI *PFN_Release)(void*);
typedef HRESULT (WINAPI *PFN_DICreateW)(void*, u32, void**, void*);
typedef HRESULT (WINAPI *PFN_DICreateDevice)(void*, const void*, void**, void*);
typedef HRESULT (WINAPI *PFN_DIGetState)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_DIGetData)(void*, u32, void*, u32*, u32);
typedef HRESULT (WINAPI *PFN_DIGetCaps)(void*, void*);
typedef HRESULT (WINAPI *PFN_DISetFormat)(void*, const u32*);

static void*             g_realDD;
static PFN_DDCreateEx    o_DDCreateEx;
static PFN_DDEnumA       o_DDEnumA;
static PFN_CreateSurface o_CreateSurface;
static PFN_Blt           o_Blt;
static PFN_BltFast       o_BltFast;
static PFN_Flip          o_Flip;
static void*             g_primary;
static void*             g_dd;                 /* game's IDirectDraw7 */
static int               g_surfHooked;

/* ---------------- state ---------------- */
static int   g_showHud = 1;
static int   g_mouseMenu;                 /* F5: interactive mode, game mouse blocked */
static int   g_curX = 320, g_curY = 240;  /* own cursor (surface coords) */
static int   g_clickL, g_clickR;          /* pending clicks (set by DInput hook) */
static int   g_surfW = 640, g_surfH = 480;
static u32   g_frame;

static int   g_infAmmo, g_infPowerups, g_fly;
static int   g_mpSpawn = 1, g_mpAutoPending;
static int   g_spawnIdx, g_spawnCount;
/* template, entity class (NULL = template default / template name), label, distance in m */
typedef struct { const char* tpl; const char* cls; const char* label; float dist; float yoff; } SpawnType;
static const SpawnType g_spawnTypes[] = {
    { "ai_skel",       NULL,                          "Skelett (Speer)",         3, 0 },
    { "ai_skel",       "ai_skel_sword_noappearsfx",   "Skelett (Schwert)",       3, 0 },
    { "ai_skel",       "ai_skel_kamik",               "Skelett (Kamikaze)",      3, 0 },
    { "ai_skel",       "ai_skel_flexible",            "Skelett (flexibel)",      3, 0 },
    { "ai_satyr",      NULL,                          "Satyr",                   3, 0 },
    { "ai_satyr",      "ai_satyr_sniper_noappearsfx", "Satyr (Scharfschuetze)",  4, 0 },
    { "ai_glad",       "ai_glad_knife",               "Gladiator (Messer)",      3, 0 },
    { "ai_glad",       "ai_glad_mace",                "Gladiator (Keule)",       3, 0 },
    { "ai_glad",       "ai_glad_knife_fat",           "Gladiator dick (Messer)", 3, 0 },
    { "ai_glad",       "ai_glad_mace_fat",            "Gladiator dick (Keule)",  3, 0 },
    { "ai_mino",       NULL,                          "Minotaurus",              4, 0 },
    { "ai_tiger",      NULL,                          "Tiger",                   4, 0 },
    { "ai_lion",       NULL,                          "Loewe",                   4, 0 },
    { "ai_cerber",     NULL,                          "Zerberus",                4, 0 },
    { "ai_croc",       NULL,                          "Krokodil",                4, 2 },
    { "ai_rat",        NULL,                          "Ratte",                   3, 0 },
    { "ai_amur",       NULL,                          "Amor",                    4, 0 },
    { "ai_cent",       NULL,                          "Kentaur",                 5, 0 },
    { "ai_skeletavr",  NULL,                          "Skelett-Reiter",          5, 0 },
    { "ai_sketavr",    NULL,                          "Skelett-Kentaur",         5, 0 },
    { "ai_diskobolus", NULL,                          "Diskobolos",              8, 0 },
    { "ai_atlas",      NULL,                          "Atlas",                  10, 0 },
    { "ai_perseus",    NULL,                          "Perseus-Statue",          8, 0 },
    { "ai_sphinx",     NULL,                          "Sphinx",                  8, 0 },
    { "ai_medusa",     NULL,                          "Medusa (Boss)",           6, 0 },
    { "ai_gefest",     "ai_gefest",                   "Hephaistos (Boss)",      10, 0 },
    { "ai_cyclop",     NULL,                          "Zyklop (Boss)",          12, 0 },
    { "ai_zevs",       NULL,                          "Zeus (Boss)",            30, 0 },
};
#define NSPAWN ((int)(sizeof(g_spawnTypes) / sizeof(g_spawnTypes[0])))
static const char* g_spawnEn[] = {
    "Skeleton (spear)", "Skeleton (sword)", "Skeleton (kamikaze)", "Skeleton (flexible)", "Satyr", "Satyr (sniper)",
    "Gladiator (knife)", "Gladiator (mace)", "Fat gladiator (knife)", "Fat gladiator (mace)", "Minotaur", "Tiger", "Lion",
    "Cerberus", "Crocodile", "Rat", "Cupid", "Centaur", "Skeleton rider", "Skeleton centaur", "Discobolus",
    "Atlas", "Perseus statue", "Sphinx", "Medusa (boss)", "Hephaestus (boss)", "Cyclops (boss)", "Zeus (boss)" };
static const char* spawnLabel(int i) { return g_lang ? g_spawnEn[i] : g_spawnTypes[i].label; }
#define SPAWN_BIG_FIRST 20          /* index of "ai_diskobolus": large enemies and bosses from here on */
/* items: level instances use entity class "item" with these templates (WillRock_GPF.log instance list) */
enum { IC_HP, IC_GOLD, IC_WPN, IC_AMMO, IC_MISC, IC_COUNT };
typedef struct { const char* tpl; const char* de; const char* en; int cat; } ItemType;
static const ItemType g_itemTypes[] = {
    { "item_medkit1",          "Leben klein",               "Health small",           IC_HP },
    { "item_medkit2",          "Leben mittel",              "Health medium",          IC_HP },
    { "item_medkit",           "Leben mittel (2)",          "Health medium (2)",      IC_HP },
    { "item_medkit3",          "Leben gross",               "Health large",           IC_HP },
    { "item_medkit4",          "Leben sehr gross",          "Health huge",            IC_HP },
    { "item_armor1",           "Ruestung klein",            "Armor small",            IC_HP },
    { "item_armor2",           "Ruestung mittel",           "Armor medium",           IC_HP },
    { "item_armor3",           "Ruestung gross",            "Armor large",            IC_HP },
    { "item_armor4",           "Ruestung sehr gross",       "Armor huge",             IC_HP },
    { "item_helmet",           "Helm",                      "Helmet",                 IC_HP },
    { "item_money",            "Geld",                      "Money",                  IC_GOLD },
    { "item_gold",             "Gold",                      "Gold",                   IC_GOLD },
    { "item_treasure_small",   "Schatz klein",              "Treasure small",         IC_GOLD },
    { "item_treasure_helmet",  "Schatz Helm",               "Treasure helmet",        IC_GOLD },
    { "item_treasure_helmet1", "Schatz Helm (2)",           "Treasure helmet (2)",    IC_GOLD },
    { "item_treasure_shield",  "Schatz Schild",             "Treasure shield",        IC_GOLD },
    { "item_treasure_sword",   "Schatz Schwert",            "Treasure sword",         IC_GOLD },
    { "item_treasure_armor",   "Schatz Ruestung",           "Treasure armor",         IC_GOLD },
    { "pwp_svl_item",          "Schaufel",                  "Shovel",                 IC_WPN },
    { "pwp_clt_item",          "Pistole",                   "Pistol",                 IC_WPN },
    { "pwp_stg_item",          "Schrotgewehr",              "Shotgun",                IC_WPN },
    { "pwp_mcg_item",          "Maschinengewehr",           "Machine gun",            IC_WPN },
    { "pwp_crb_item",          "Armbrust",                  "Crossbow",               IC_WPN },
    { "pwp_acd_item",          "Saeuregewehr",              "Acid gun",               IC_WPN },
    { "pwp_bsk_item",          "Feuerball-Werfer",          "Fireball launcher",      IC_WPN },
    { "pwp_mdg_item",          "Medusa-Gewehr",             "Medusa gun",             IC_WPN },
    { "pwp_mng_item",          "Minigewehr",                "Minigun",                IC_WPN },
    { "pwp_bmb_item",          "Granaten",                  "Grenades",               IC_WPN },
    { "pwp_amg_item",          "Atomgewehr",                "Atomic gun",             IC_WPN },
    { "pwp_nuke_item",         "Nuke (unbenutzt?)",         "Nuke (unused?)",         IC_WPN },
    { "pwp_stg_ammo",          "Munition Schrotgewehr",     "Ammo shotgun",           IC_AMMO },
    { "pwp_mcg_ammo",          "Munition Maschinengewehr",  "Ammo machine gun",       IC_AMMO },
    { "pwp_crb_ammo",          "Munition Armbrust",         "Ammo crossbow",          IC_AMMO },
    { "pwp_acd_ammo",          "Munition Saeuregewehr",     "Ammo acid gun",          IC_AMMO },
    { "pwp_bsk_ammo",          "Munition Feuerball",        "Ammo fireball",          IC_AMMO },
    { "pwp_mdg_ammo",          "Munition Medusa",           "Ammo Medusa gun",        IC_AMMO },
    { "pwp_mng_ammo",          "Munition Minigewehr",       "Ammo minigun",           IC_AMMO },
    { "pwp_bmb_ammo",          "Munition Granaten",         "Ammo grenades",          IC_AMMO },
    { "pwp_amg_ammo",          "Munition Atomgewehr",       "Ammo atomic gun",        IC_AMMO },
    { "pwp_nuke_ammo",         "Munition Nuke",             "Ammo nuke",              IC_AMMO },
    { "item_quad_damage",      "Power-up Titan-Schaden",    "Power-up quad damage",   IC_MISC },
    { "item_unholy_armor",     "Power-up Unh. Ruestung",    "Power-up unholy armor",  IC_MISC },
    { "item_key",              "Schluessel",                "Key",                    IC_MISC },
    { "item_mpth_helmet",      "MP: Helm",                  "MP: helmet",             IC_MISC },
    { "item_mpth_shield",      "MP: Schild",                "MP: shield",             IC_MISC },
    { "item_mpth_sword",       "MP: Schwert",               "MP: sword",              IC_MISC },
};
#define NITEMT ((int)(sizeof(g_itemTypes) / sizeof(g_itemTypes[0])))
static const char* itemTypeLabel(int i) { return g_lang ? g_itemTypes[i].en : g_itemTypes[i].de; }      /* index of "ai_atlas": statues and bosses from here on */
static u32   g_mpAutoFrame;
static int   g_esp, g_espDead, g_espItems;
static u32   g_cacheFrame;        /* ESP entity cache */
static float g_birdFwd = 1.0f;          /* harpy: box/aim point moved forward along its facing (m) */
static int   g_aimMode;
static float g_aimRadius = 150.0f, g_aimSpeed = 0.5f;
static int   g_aimInRange;          /* aimbot ignores enemies beyond the ESP enemy range */
static const char* g_aimModeTxt[] = { "AUS", "beim Schiessen", "immer" };
static const char* g_aimModeEn[]  = { "OFF", "while firing", "always" };
static float g_spawnN = 1.0f, g_itemN = 1.0f;
static float g_rangeNpc = 1000.0f, g_rangeItem = 60.0f;   /* ESP draw distance (m), 1000 = unlimited */
static int   g_radar, g_radarItems, g_arrow, g_enemyCnt;  /* overview: radar, its items, arrow to the nearest enemy, enemies in the compact HUD */
static float g_radarRange = 50.0f, g_radarSize = 22.0f;   /* m; diameter in % of the screen height */
static int   g_radarPos;                /* 0 top right, 1 top left, 2 bottom right, 3 bottom left */
#define NRADARPOS 4
static const char* g_radarPosDe[NRADARPOS] = { "oben rechts", "oben links", "unten rechts", "unten links" };
static const char* g_radarPosEn[NRADARPOS] = { "top right", "top left", "bottom right", "bottom left" };
static int   g_waveOn, g_waveBig = 1, g_waveSup = 1;      /* arena waves: running, large enemies, supplies */
static float g_waveN = 4.0f, g_waveAdd = 2.0f, g_waveGap = 8.0f;   /* enemies in wave 1, more per wave, pause (s) */
static int   g_hudStats;                /* level statistics in the compact HUD */
static int   g_secrets, g_secFound;     /* ESP: secrets; also the ones already found */
static int   g_photo;                   /* photo mode of the graphics mod runs (photoTick): the trainer rests */
static int   g_posJump;                 /* the trainer has just put the player somewhere else (speedTick) */
static u32   g_setDirty;                /* time of the last slider change that is not in wrt_settings.cfg yet, 0 = none */
static char  g_curLevel[128];
static float g_flyPos[3];
static int   g_flyInit;

static float g_speed = 1.0f;            /* 1..10 */
static float g_jumpH = 1.0f;            /* jump height multiplier, 1 = off */
static float g_lastVy;
static float f_sqrt(float x);
static double g_qpcFreq;
static int    g_fpsShown;

static int   g_dumpCount;
static char  g_msg[96] = "Trainer geladen";
static void* g_font;
static void* g_brBg; static void* g_brCur; static void* g_penCur;
static u8    g_keyPrev[256];

/* key injection into the game's DirectInput keyboard */
static u8    g_injKey;                    /* scancode, 0 = none */
static u32   g_injStart;                  /* frame when injection started */
static int   g_injDownSent, g_injUpSent;
#define INJ_FRAMES 3

/* ---------------- level list (willrock.ini [Level], singleplayer) ---------------- */
typedef struct { int chapter; const char* name; const char* path; } Level;
static const Level g_levels[] = {
    { 1, "1-1 Outdoor",      "..\\scenes\\lev_1_1_outdoor.lg" },
    { 1, "1-2 Vase Temple",  "..\\scenes\\lev_1_2_vase_temple.lg" },
    { 1, "1-3 Rotunda",      "..\\scenes\\lev_1_3_rotunda.lg" },
    { 1, "1-4 Corridors",    "..\\scenes\\lev_1_4_corridors.lg" },
    { 1, "1-5 Atrium",       "..\\scenes\\lev_1_5_atrium.lg" },
    { 2, "2-1 Amphitheater", "..\\scenes\\lev_2_1_amph.lg" },
    { 2, "2-2 City",         "..\\scenes\\lev_2_2_city.lg" },
    { 2, "2-3 Gallery",      "..\\scenes\\lev_2_3_gallery.lg" },
    { 2, "2-4 Cages",        "..\\scenes\\lev_2_4_cages.lg" },
    { 2, "2-5 Coliseum",     "..\\scenes\\lev_2_5_coliseum.lg" },
    { 3, "3-1 Plateau",      "..\\scenes\\lev_3_1_plateau.lg" },
    { 3, "3-2 Altar",        "..\\scenes\\lev_3_2_altar.lg" },
    { 3, "3-3 Courtyard",    "..\\scenes\\lev_3_3_courtyard.lg" },
    { 4, "4-1 Stone Mine",   "..\\scenes\\lev_4_1_stonemine.lg" },
    { 4, "4-2 Plateau",      "..\\scenes\\lev_4_2_plateau.lg" },
    { 4, "4-3 Hephaestus",   "..\\scenes\\lev_4_3_hephaestus.lg" },
    { 5, "5-1 Plateau",      "..\\scenes\\lev_5_1_plateau.lg" },
    { 5, "5-2 Citadel",      "..\\scenes\\lev_5_2_citadel.lg" },
    { 5, "5-3 Underground",  "..\\scenes\\lev_5_3_undeground.lg" },
    { 6, "6-1 Cave",         "..\\scenes\\lev_6_1_cave.lg" },
    { 6, "6-2 Courtyard",    "..\\scenes\\lev_6_2_courtyard.lg" },
    { 6, "6-3 Temple",       "..\\scenes\\lev_6_3_temple.lg" },
    { 6, "6-4 Rat Room",     "..\\scenes\\lev_6_4_rat_room.lg" },
    { 7, "7-1 Swings",       "..\\scenes\\lev_7_1_swings.lg" },
    { 7, "7-2 Forest",       "..\\scenes\\lev_7_2_forest.lg" },
    { 7, "7-3 River",        "..\\scenes\\lev_7_3_river.lg" },
    { 7, "7-4 City",         "..\\scenes\\lev_7_4_city.lg" },
    { 7, "7-5 Medusa",       "..\\scenes\\lev_7_5_medusa.lg" },
    { 8, "8-1 Altar",        "..\\scenes\\lev_8_1_altar.lg" },
    { 8, "8-2 Cages",        "..\\scenes\\lev_8_2_cages.lg" },
    { 8, "8-3 Lift",         "..\\scenes\\lev_8_3_lift.lg" },
    { 8, "8-4 Amphitheater", "..\\scenes\\lev_8_4_amph.lg" },
    { 8, "8-5 Press",        "..\\scenes\\lev_8_5_press.lg" },
    { 8, "8-6 Cylinder",     "..\\scenes\\lev_8_6_cyl.lg" },
    { 9, "9-1 Plateau",      "..\\scenes\\lev_9_1_plateau.lg" },
    { 9, "9-2 Ruins",        "..\\scenes\\lev_9_2_ruins.lg" },
    { 9, "9-3 Underwater",   "..\\scenes\\lev_9_3_underwater.lg" },
    { 9, "9-4 Courtyard",    "..\\scenes\\lev_9_4_courtyard.lg" },
    { 10, "10-1 Lava",       "..\\scenes\\lev_10_1_lava.lg" },
    { 10, "10-2 Battle",     "..\\scenes\\lev_10_2_battle.lg" },
    { 10, "10-3 Stairs",     "..\\scenes\\lev_10_3_stairs.lg" },
    { 10, "10-4 Zeus",       "..\\scenes\\lev_10_4_zeus.lg" },
    { 11, "MP 1 Rotunda",    "..\\scenes\\lev_mpdm_1_rotunda.lg" },
    { 11, "MP 2 City",       "..\\scenes\\lev_mpdm_2_city.lg" },
    { 11, "MP 3 Quarry",     "..\\scenes\\lev_mpdm_3_quarry.lg" },
    { 11, "MP 4 Cave",       "..\\scenes\\lev_mpdm_4_cave.lg" },
    { 11, "MP 5 Lom",        "..\\scenes\\lev_mpdm_5_lom.lg" },
    { 11, "MP 6 Towers",     "..\\scenes\\lev_mpdm_6_towers.lg" },
};
#define NLEVELS ((int)(sizeof(g_levels) / sizeof(g_levels[0])))
#define NCHAPTERS 11
static int g_menuPage;       /* PG_* */
static int g_menuChapter;
static int g_pendingLevel = -1;
static int g_pendingSpawn, g_pendingItem, g_itemIdx;
static int g_keepInv = 0;

/* inventory snapshot for carry-over across a fresh level start */
typedef struct {
    float hp, armor, gold;
    u32   wflags[11];
    float wammo[11];
    int   wclip[11];
    int   pu[3];
} InvSnap;
static InvSnap g_snap;
static int  g_restorePending;          /* 0 none, 1 wait for rebuild, 2 counting in new level */
static int  g_restoreCount;
static int  g_restoreSawGap;           /* player vanished or object changed since the start */
static u8*  g_restoreOldPlayer;
static char g_restoreTarget[64];
static u32  g_restoreStart;

/* ---------------- tiny string helpers ---------------- */
static int s_len(const char* s) { int n = 0; while (s[n]) n++; return n; }
static char* s_cat(char* d, const char* s) { while (*d) d++; while ((*d++ = *s++)) {} return d - 1; }
static void s_cpy(char* d, const char* s) { while ((*d++ = *s++)) {} }
static int s_eq(const char* a, const char* b) { while (*a && *a == *b) { a++; b++; } return *a == *b; }
static void s_dec(char* d, u32 v) {
    char t[12]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *d++ = t[--n];
    *d = 0;
}
static void s_flt(char* d, float f) {      /* one decimal */
    int neg = f < 0; u32 i, frac;
    if (neg) f = -f;
    if (f > 999999.0f) f = 999999.0f;
    i = (u32)f; frac = (u32)((f - (float)i) * 10.0f + 0.5f);
    if (frac >= 10) { i++; frac = 0; }
    if (neg) *d++ = '-';
    s_dec(d, i); while (*d) d++;
    *d++ = '.'; *d++ = (char)('0' + frac); *d = 0;
}

/* ---------------- event log (wrt_log.txt in bin) ---------------- */
static char g_log[6144];
static void logEv(const char* what, u32 val) {
    char t[16];
    u32 w;
    HANDLE f;
    int n = s_len(g_log);
    if (n > (int)sizeof(g_log) - 200) {                /* keep the newest half */
        int k = n / 2, j = 0;
        while (g_log[k] && g_log[k] != '\n') k++;
        if (g_log[k]) k++;
        while ((g_log[j] = g_log[k + j])) j++;
    }
    s_dec(t, GetTickCount()); s_cat(g_log, t); s_cat(g_log, "  ");
    s_cat(g_log, what);
    if (val != 0xFFFFFFFFu) {
        int i; char h[12];
        h[0] = ' '; h[1] = '0'; h[2] = 'x';
        for (i = 0; i < 8; i++) { u32 d = (val >> (28 - 4 * i)) & 0xF; h[3 + i] = (char)(d < 10 ? '0' + d : 'A' + d - 10); }
        h[11] = 0; s_cat(g_log, h);
    }
    s_cat(g_log, "\r\n");
    f = CreateFileA(WRT_DIR "\\wrt_log.txt", 0x40000000, 1, NULL, 2, 0x80, NULL);
    if (f != (HANDLE)-1) { WriteFile(f, g_log, (u32)s_len(g_log), &w, NULL); CloseHandle(f); }
}
#define NOVAL 0xFFFFFFFFu

/* ---------------- game access ---------------- */
#define F(p, ofs) (*(float*)((p) + (ofs)))

static u8* player(void) {
    u8* p;
    if (IsBadReadPtr((void*)ADDR_PLAYER_PTR, 4)) return NULL;
    p = *(u8**)ADDR_PLAYER_PTR;
    if (!p || IsBadReadPtr(p, 0x400)) return NULL;
    if (*(u32*)(p + PLR_TAG_OFS) != PLR_TAG) return NULL;
    return p;
}

static u8* weapon(u8* p, int i) {
    u8** arr;
    u8* w;
    if (IsBadReadPtr(p + PLR_WEAPONS_OFS, 4)) return NULL;
    arr = *(u8***)(p + PLR_WEAPONS_OFS);
    if (!arr || IsBadReadPtr(arr, NUM_WEAPONS * 4)) return NULL;
    w = arr[i];
    if (!w || IsBadReadPtr(w, 0x200)) return NULL;
    return w;
}

static float* nodeMatrix(u8* p) {
    u8* n;
    if (IsBadReadPtr(p + PLR_NODE_OFS, 4)) return NULL;
    n = *(u8**)(p + PLR_NODE_OFS);
    if (!n || IsBadReadPtr(n + NODE_MATRIX_OFS, 64)) return NULL;
    return (float*)(n + NODE_MATRIX_OFS);
}

static void readLevel(char* out) {
    const char* s = (const char*)ADDR_LEVEL_NAME;
    int i;
    out[0] = 0;
    if (IsBadReadPtr(s, 128)) return;
    for (i = 0; i < 127 && s[i]; i++) out[i] = s[i];
    out[i] = 0;
}

static int s_has(const char* s, const char* sub) {
    int i, j;
    for (i = 0; s[i]; i++) { for (j = 0; sub[j] && s[i + j] == sub[j]; j++) {} if (!sub[j]) return 1; }
    return 0;
}

static const char* levelShort(const char* s) {
    const char* b = s;
    while (*s) { if (*s == '\\' || *s == '/') b = s + 1; s++; }
    return b;
}

static void setPlayerPos(u8* p, const float* pos) {
    int k;
    float* m = nodeMatrix(p);
    if (m) { m[12] = pos[0]; m[13] = pos[1]; m[14] = pos[2]; }
    for (k = 0; k < 3; k++) {
        F(p, PLR_POS_OFS + 4 * k)  = pos[k];
        F(p, PLR_POS2_OFS + 4 * k) = pos[k];
    }
}

/* teleport the player to a named level instance (position + yaw, pitch level) */
typedef u8* (__thiscall *PFN_FindInst)(void* world, const char* name);
static int teleportToInstance(const char* name) {
    void* world;
    u8* inst;
    u8* p = player();
    float* m; float* pm;
    float pos[3], fx, fz, len, sy, cy;
    int k;
    if (!p || IsBadReadPtr((void*)ADDR_WORLD_P, 4) || !(world = *(void**)ADDR_WORLD_P)) return 0;
    inst = ((PFN_FindInst)FN_FIND_INSTANCE)(world, name);
    if (!inst || IsBadReadPtr(inst + 0x60, 64)) return 0;
    m = (float*)(inst + 0x60);
    pos[0] = m[12]; pos[1] = m[13] + 0.1f; pos[2] = m[14];
    setPlayerPos(p, pos);
    for (k = 0; k < 3; k++) { F(p, PLR_VEL_OFS + 4 * k) = 0.0f; g_flyPos[k] = pos[k]; }
    g_posJump = 1;
    pm = nodeMatrix(p);
    fx = m[8]; fz = m[10]; len = fx * fx + fz * fz;
    if (pm && len > 0.0001f) {
        { float r; __asm__("fsqrt" : "=t"(r) : "0"(len)); len = 1.0f / r; }
        sy = fx * len; cy = fz * len;                    /* yaw from the spawn's forward vector */
        pm[0] = cy;  pm[1] = 0; pm[2] = -sy;
        pm[4] = 0;   pm[5] = 1; pm[6] = 0;
        pm[8] = sy;  pm[9] = 0; pm[10] = cy;
        F(p, PLR_PITCH_OFS) = 90.0f;
    }
    return 1;
}

static int isMpLevel(void) {
    const char* l = levelShort(g_curLevel);
    return l[0] && s_has(l, "mpdm");
}

/* MP maps name their spawn points differently: start_pos, start_pos_N, start_posN, start_pos0N */
#define MAXMP 40
static char g_mpNames[MAXMP][16];
static int  g_mpCount;
static char g_mpScanLevel[128];

static void mpScan(void) {
    void* world;
    int i, f;
    char name[24], t[8];
    g_mpCount = 0;
    s_cpy(g_mpScanLevel, g_curLevel);
    if (IsBadReadPtr((void*)ADDR_WORLD_P, 4) || !(world = *(void**)ADDR_WORLD_P)) return;
    if (((PFN_FindInst)FN_FIND_INSTANCE)(world, "start_pos")) s_cpy(g_mpNames[g_mpCount++], "start_pos");
    for (i = 1; i <= 30 && g_mpCount < MAXMP; i++) {
        for (f = 0; f < 3; f++) {
            s_cpy(name, f == 0 ? "start_pos_" : "start_pos");
            if (f == 2) { if (i >= 10) continue; s_cat(name, "0"); }
            s_dec(t, (u32)i); s_cat(name, t);
            if (((PFN_FindInst)FN_FIND_INSTANCE)(world, name)) { s_cpy(g_mpNames[g_mpCount++], name); break; }
        }
    }
}

static void mpTeleport(int idx) {
    if (!s_eq(g_mpScanLevel, g_curLevel) || !g_mpCount) mpScan();
    if (!g_mpCount) { s_cpy(g_msg, TR("Keine Spawnpunkte gefunden", "No spawn points found")); return; }
    if (idx < 1) idx = g_mpCount;
    if (idx > g_mpCount) idx = 1;
    g_mpSpawn = idx;
    if (teleportToInstance(g_mpNames[idx - 1])) { s_cpy(g_msg, TR("Teleport zu ", "Teleport to ")); s_cat(g_msg, g_mpNames[idx - 1]); }
    else { s_cpy(g_msg, g_mpNames[idx - 1]); s_cat(g_msg, TR(" nicht gefunden", " not found")); }
}

/* ---- enemy spawning (same path as the level loader 0x536EF0..0x5371F4) ---- */
typedef void* (__thiscall *PFN_LoadTpl)(void* gs, const char* name);
typedef void* (__thiscall *PFN_CreateInst)(void* world, void* tpl, void* rec, int flag);
typedef int   (__fastcall *PFN_CreateEnt)(const char* cls, void* inst, int a, int b);
typedef void  (__thiscall *PFN_DeleteInst)(void* world, void* inst);
static u8 g_spawnRec[0x96];

/* template -> instance "wrt_spawn_<g_spawnCount>" -> entity at pos, looking along the unit vector (gx, gz).
   Returns the entity and the class that worked, NULL = failed (reason in g_msg). */
static u8* spawnAt(const char* tplName, const char* forced, const float* pos, float gx, float gz, const char** used) {
    void* gs; void* world; void* tpl; void* inst;
    const char* cls;
    float m[16];
    char nm[32], t[12];
    int i, ent = 0;
    if (IsBadReadPtr((void*)ADDR_GAMESTATE_P, 4) || !(gs = *(void**)ADDR_GAMESTATE_P)) { s_cpy(g_msg, TR("Spawn: Spielzustand fehlt", "Spawn: game state missing")); return NULL; }
    if (IsBadReadPtr((void*)ADDR_WORLD_P, 4) || !(world = *(void**)ADDR_WORLD_P)) { s_cpy(g_msg, TR("Spawn: World fehlt", "Spawn: world missing")); return NULL; }
    tpl = ((PFN_LoadTpl)(*(void***)gs)[9])(gs, tplName);            /* GS vtable+0x24 */
    if (!tpl || IsBadReadPtr(tpl, 0x84)) { s_cpy(g_msg, TR("Vorlage nicht ladbar: ", "Cannot load template: ")); s_cat(g_msg, tplName); return NULL; }
    for (i = 0; i < 16; i++) m[i] = 0;
    m[0] = gz; m[2] = -gx;                   /* right = (cos y, 0, -sin y) for forward (sin y, 0, cos y) */
    m[5] = 1;
    m[8] = gx; m[10] = gz;
    m[12] = pos[0]; m[13] = pos[1]; m[14] = pos[2]; m[15] = 1;
    memset(g_spawnRec, 0, sizeof(g_spawnRec));
    *(float*)(g_spawnRec + 0) = 1.0f; *(float*)(g_spawnRec + 4) = 1.0f; *(float*)(g_spawnRec + 8) = 1.0f;
    *(unsigned short*)(g_spawnRec + 0x0C) = 0xFFFF;
    memcpy(g_spawnRec + 0x12, m, 64);
    s_cpy(nm, "wrt_spawn_"); s_dec(t, (u32)++g_spawnCount); s_cat(nm, t);
    memcpy(g_spawnRec + 0x52, nm, s_len(nm) + 1);
    inst = ((PFN_CreateInst)FN_CREATE_INST)(world, tpl, g_spawnRec, -1);
    if (!inst) { s_cpy(g_msg, TR("Spawn: Instanz fehlgeschlagen (Pool voll?)", "Spawn: instance failed (pool full?)")); return NULL; }
    {   /* class candidates: forced -> template default (+0x44) -> template name; never the inert "dynamic" */
        const char* cand[3];
        int nc = 0;
        const char* def = (const char*)tpl + 0x44;
        if (forced) cand[nc++] = forced;
        if (!IsBadReadPtr(def, 4) && def[0]) cand[nc++] = def;
        cand[nc++] = tplName;
        for (i = 0; i < nc && !ent; i++) { cls = cand[i]; ent = ((PFN_CreateEnt)FN_CREATE_ENTITY)(cls, inst, 0, 0); }
        if (!ent) {
            ((PFN_DeleteInst)FN_DELETE_INST)(world, inst);
            s_cpy(g_msg, TR("Spawn: Entity fehlgeschlagen (", "Spawn: entity failed (")); s_cat(g_msg, cand[0]); s_cat(g_msg, ")");
            return NULL;
        }
    }
    g_cacheFrame = 0;                        /* refresh ESP list */
    if (used) *used = cls;
    return (u8*)ent;
}
/* place for a new object: dist m in front of the player (horizontal), "side" m beside that line, facing the player */
static int spawnFront(const SpawnType* st, float side, float* pos, float* gx, float* gz) {
    u8* p = player();
    float* pm;
    float fx, fz, len;
    if (!p || !(pm = nodeMatrix(p))) return 0;
    fx = pm[8]; fz = pm[10]; len = fx * fx + fz * fz;
    if (len < 0.0001f) { fx = 0; fz = 1; } else { float r; __asm__("fsqrt" : "=t"(r) : "0"(len)); fx /= r; fz /= r; }
    pos[0] = pm[12] + fx * st->dist + fz * side; pos[1] = pm[13] + 0.2f + st->yoff; pos[2] = pm[14] + fz * st->dist - fx * side;
    *gx = -fx; *gz = -fz;
    return 1;
}
static void spawnObj(const SpawnType* st, float side, const char* label) {
    const char* cls;
    float pos[3], gx, gz;
    if (!spawnFront(st, side, pos, &gx, &gz)) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
    if (!spawnAt(st->tpl, st->cls, pos, gx, gz, &cls)) return;
    s_cpy(g_msg, TR("Gespawnt: ", "Spawned: ")); s_cat(g_msg, label); s_cat(g_msg, " ("); s_cat(g_msg, cls); s_cat(g_msg, ")");
}

static void spawnEnemy(const void* stv, float side) {
    spawnObj(stv, side, spawnLabel((int)((const SpawnType*)stv - g_spawnTypes)));
}
static const char* itemClass(const char* tpl) { return s_eq(tpl, "item_gold") ? NULL : "item"; }      /* item_gold has its own default class */
static void spawnItem(int idx, float side) {
    SpawnType st;
    st.tpl = g_itemTypes[idx].tpl;
    st.cls = itemClass(st.tpl); st.label = g_itemTypes[idx].de; st.dist = 2.5f; st.yoff = 0.3f;
    spawnObj(&st, side, itemTypeLabel(idx));
}

/* patch the imm32 float of "mov dword [esi+disp32], imm32" (C7 86 xx xx 00 00 imm32) */
static int patchImm(u32 insn, float orig, float mul) {
    u8* a = (u8*)insn;
    u32 old;
    if (IsBadReadPtr(a, 10) || a[0] != 0xC7 || a[1] != 0x86) return 0;
    VirtualProtect(a + 6, 4, 0x40, &old);
    *(float*)(a + 6) = orig * mul;
    VirtualProtect(a + 6, 4, old, &old);
    return 1;
}

static void applySpeed(void) {
    /* while flying the game's own movement is (almost) disabled; never 0 (game divides by it) */
    float m = g_fly ? 0.001f : g_speed;
    patchImm(CODE_WALK_SPEED, 5.0f, m);
    patchImm(CODE_WALK_ACCEL, 30.0f, m);
    patchImm(CODE_RUN_SPEED, 10.0f, m);
    patchImm(CODE_RUN_ACCEL, 90.0f, m);
}

/* ---- damage multiplier (player -> enemies) ----
   0x54BD10 = NPC damage handler (vtable 0x608878 slot 0x150; overrides such as 0x4533D4 call it):
   hp -= msg->amount(+6) * k, k = 1.0 [0x5F942C] or 0.3 [0x5F9B18] for message type 4.
   Both "fld k" (6 bytes each) are redirected to small stubs that also multiply by g_dmgMul. */
static float g_dmgMul = 1.0f;
static u8    g_dmgStub[40];
static int   g_dmgPatched;           /* 1 ok, -1 bytes did not match */
#define CODE_DMG_K1   0x0054BD10u    /* D9 05 2C 94 5F 00  fld [0x5F942C] */
#define CODE_DMG_K2   0x0054BD47u    /* D9 05 18 9B 5F 00  fld [0x5F9B18] */
static void putRel(u8* at, u8 op, u32 target) { at[0] = op; *(u32*)(at + 1) = target - ((u32)at + 5); }
static void patchDamage(void) {
    static const u8 k1[6] = { 0xD9, 0x05, 0x2C, 0x94, 0x5F, 0x00 }, k2[6] = { 0xD9, 0x05, 0x18, 0x9B, 0x5F, 0x00 };
    u8* a = (u8*)CODE_DMG_K1; u8* b = (u8*)CODE_DMG_K2; u8* st = g_dmgStub;
    u32 old; int i;
    if (g_dmgPatched) return;
    if (IsBadReadPtr(a, 6) || IsBadReadPtr(b, 6)) { g_dmgPatched = -1; return; }
    for (i = 0; i < 6; i++) if (a[i] != k1[i] || b[i] != k2[i]) { g_dmgPatched = -1; logEv("Schaden-Patch: Bytes passen nicht", NOVAL); return; }
    VirtualProtect(st, sizeof(g_dmgStub), 0x40, &old);
    /* stub 1 (+0): fld [g_dmgMul]; jmp 0x54BD16 */
    st[0] = 0xD9; st[1] = 0x05; *(u32*)(st + 2) = (u32)&g_dmgMul; putRel(st + 6, 0xE9, CODE_DMG_K1 + 6);
    /* stub 2 (+16): fld [0x5F9B18]; fmul [g_dmgMul]; jmp 0x54BD4D */
    for (i = 0; i < 6; i++) st[16 + i] = k2[i];
    st[22] = 0xD8; st[23] = 0x0D; *(u32*)(st + 24) = (u32)&g_dmgMul; putRel(st + 28, 0xE9, CODE_DMG_K2 + 6);
    VirtualProtect(a, 6, 0x40, &old); putRel(a, 0xE9, (u32)st); a[5] = 0x90; VirtualProtect(a, 6, old, &old);
    VirtualProtect(b, 6, 0x40, &old); putRel(b, 0xE9, (u32)(st + 16)); b[5] = 0x90; VirtualProtect(b, 6, old, &old);
    g_dmgPatched = 1;
    logEv("Schaden-Patch installiert", NOVAL);
}

/* ---- load menu: savegames without a preview picture ----
   0x49A3E0 reads the picture of the selected savegame and passes it on unchecked; autosaves made before the
   HUD is up have none -> null pointer crash at 0x4B2078. Null now takes the game's own "no picture" branch. */
#define CODE_SAVEPIC      0x0049A4D5u    /* 8B 8E 0C 43 00 00  mov ecx,[esi+430Ch]; picture in [esp+10Ch] */
#define CODE_SAVEPIC_NONE 0x0049A50Eu    /* hides the picture control and returns */
static u8 g_picStub[28];
static void patchSavePicture(void) {
    static const u8 k[6] = { 0x8B, 0x8E, 0x0C, 0x43, 0x00, 0x00 }, n[6] = { 0x8B, 0xB6, 0x10, 0x43, 0x00, 0x00 };
    static const u8 c[10] = { 0x83, 0xBC, 0x24, 0x0C, 0x01, 0x00, 0x00, 0x00, 0x0F, 0x84 };
    u8* a = (u8*)CODE_SAVEPIC; u8* st = g_picStub;
    u32 old; int i;
    if (IsBadReadPtr(a, 6) || IsBadReadPtr((void*)CODE_SAVEPIC_NONE, 6)) return;
    for (i = 0; i < 6; i++) if (a[i] != k[i] || ((u8*)CODE_SAVEPIC_NONE)[i] != n[i]) { logEv("Lademenue-Patch: Bytes passen nicht", NOVAL); return; }
    VirtualProtect(st, sizeof(g_picStub), 0x40, &old);
    /* cmp dword [esp+10Ch],0; je 0x49A50E; mov ecx,[esi+430Ch]; jmp 0x49A4DB */
    for (i = 0; i < 10; i++) st[i] = c[i];
    *(u32*)(st + 10) = CODE_SAVEPIC_NONE - ((u32)st + 14);
    for (i = 0; i < 6; i++) st[14 + i] = k[i];
    putRel(st + 20, 0xE9, CODE_SAVEPIC + 6);
    VirtualProtect(a, 6, 0x40, &old); putRel(a, 0xE9, (u32)st); a[5] = 0x90; VirtualProtect(a, 6, old, &old);
    logEv("Lademenue-Patch installiert", NOVAL);
}

/* ---- game speed (slow motion / fast forward) ----
   0x5109A0: frame dt [0x98E9F4] = real time * [0x6354E8] (game's own factor, max. 0.1 s). The slow motion
   power-up sets that factor to 0.25, so it is left alone: the "fld" at 0x510ADC goes through a stub that also
   multiplies by g_timeMul (= slider value, 1 while a game menu is open). */
#define CODE_TIME_FLD     0x00510ADCu    /* D9 05 E8 54 63 00  fld [0x6354E8] */
#define ADDR_GAME_STATE   0x0098E824u    /* flags: 0x1000 = in menu, 0x4000 = paused (single player) */
static float g_timeScale = 1.0f, g_timeLast = 0.3f, g_timeMul = 1.0f;
static u8    g_timeStub[20];
static int   g_timePatched;              /* 1 ok, -1 bytes did not match */
static void patchTime(void) {
    static const u8 k[6] = { 0xD9, 0x05, 0xE8, 0x54, 0x63, 0x00 };
    u8* a = (u8*)CODE_TIME_FLD; u8* st = g_timeStub;
    u32 old; int i;
    if (g_timePatched) return;
    g_timePatched = -1;
    if (IsBadReadPtr(a, 6)) return;
    for (i = 0; i < 6; i++) if (a[i] != k[i]) { logEv("Spieltempo-Patch: Bytes passen nicht", NOVAL); return; }
    VirtualProtect(st, sizeof(g_timeStub), 0x40, &old);
    /* fld [0x6354E8]; fmul [g_timeMul]; jmp 0x510AE2 */
    for (i = 0; i < 6; i++) st[i] = k[i];
    st[6] = 0xD8; st[7] = 0x0D; *(u32*)(st + 8) = (u32)&g_timeMul; putRel(st + 12, 0xE9, CODE_TIME_FLD + 6);
    VirtualProtect(a, 6, 0x40, &old); putRel(a, 0xE9, (u32)st); a[5] = 0x90; VirtualProtect(a, 6, old, &old);
    g_timePatched = 1;
    logEv("Spieltempo-Patch installiert", NOVAL);
}
static int inGameMenu(void) { return !IsBadReadPtr((void*)ADDR_GAME_STATE, 4) && (*(u32*)ADDR_GAME_STATE & 0x1000); }
static int gamePaused(void) { return !IsBadReadPtr((void*)ADDR_GAME_STATE, 4) && (*(u32*)ADDR_GAME_STATE & 0x4000); }      /* the frame time runs on */
static int singlePlayer(void) {
    u8* ng;
    return !IsBadReadPtr((void*)ADDR_NETGAME_P, 4) && (ng = *(u8**)ADDR_NETGAME_P) && !IsBadReadPtr(ng + 0x28, 4) && *(int*)(ng + 0x28) == 1;
}
static void timeTick(void) { g_timeMul = inGameMenu() ? 1.0f : g_timeScale; }             /* every frame */

/* ---- difficulty: new game writes [Multiplayer] Difficulty 0/1/2 (0x49F2AA, codes EASY/NORM/HARD),
   the game options object [0x64FF5C] keeps it at +0xAC (read 0x4A6E28) ---- */
#define ADDR_GAMEOPT_P 0x0064FF5Cu
static int difficulty(void) {
    u8* o;
    if (IsBadReadPtr((void*)ADDR_GAMEOPT_P, 4) || !(o = *(u8**)ADDR_GAMEOPT_P) || IsBadReadPtr(o + 0xAC, 4)) return -1;
    return *(int*)(o + 0xAC);
}
static const char* diffName(int d) {
    switch (d) {
    case 0: return TR("Will Win (leicht)", "Will Win (easy)");
    case 1: return TR("Will Play (normal)", "Will Play (normal)");
    case 2: return TR("Will Die (schwer)", "Will Die (hard)");
    }
    return "?";
}
static const char* difficultyName(void) { return diffName(difficulty()); }

/* own choice (single player only, not saved): written to the same three places as in 0x4A6CE0. The game runs that function for a
   new game and for a loaded savegame, then the choice is written again (diffStart, diffTick). Spawners read the share of enemies when they are loaded. */
#define ADDR_DIFF_SHARE   0x0063721Cu    /* float: 0.6 = easy, otherwise 1; the game itself never puts the 1 back */
#define ADDR_AIMGR_P      0x009A8C78u    /* -> manager of the enemies, +0x34C bit 2 = hard (0x552050) */
static int g_diffWish = -1;              /* 0..2, -1 = as the game */
static int g_diffGame;                   /* value of the game that ours has replaced */
static int diffWrite(int d) {            /* 0 = not possible now, nothing changed */
    u8* a;
    if (d < 0 || d > 2 || difficulty() < 0 || IsBadReadPtr((void*)ADDR_DIFF_SHARE, 4)) return 0;
    if (IsBadReadPtr((void*)ADDR_AIMGR_P, 4) || !(a = *(u8**)ADDR_AIMGR_P) || IsBadReadPtr(a + 0x34C, 4)) return 0;
    *(int*)(*(u8**)ADDR_GAMEOPT_P + 0xAC) = d;
    *(float*)ADDR_DIFF_SHARE = d ? 1.0f : 0.6f;
    if (d == 2) *(u32*)(a + 0x34C) |= 2; else *(u32*)(a + 0x34C) &= ~2u;
    return 1;
}
/* The game sets the difficulty in 0x4A6CE0 (called once, at 0x4A6097) for every level start. The call goes through diffStart: the
   value of the game is known even if it equals our choice, and ours is there before the level loads its spawners. Installed with
   the first choice, only passes through without one. */
#define CODE_DIFF_CALL    0x004A6097u
#define FN_DIFF_START     0x004A6CE0u
static void __fastcall diffStart(void* o) {
    int d;
    ((void (__fastcall*)(void*))FN_DIFF_START)(o);
    if (g_diffWish < 0 || !singlePlayer() || (d = difficulty()) < 0 || d > 2) return;
    g_diffGame = d;
    diffWrite(g_diffWish);               /* no manager of the enemies yet: diffTick writes it later */
}
static void patchDiff(void) {
    static const u8 k[5] = { 0xE8, 0x44, 0x0C, 0x00, 0x00 };
    static int done;
    u8* a = (u8*)CODE_DIFF_CALL;
    u32 old; int i;
    if (done) return;
    done = 1;
    if (IsBadReadPtr(a, 5)) return;
    for (i = 0; i < 5; i++) if (a[i] != k[i]) { logEv("Schwierigkeit-Patch: Bytes passen nicht", NOVAL); return; }
    VirtualProtect(a, 5, 0x40, &old); putRel(a, 0xE8, (u32)diffStart); VirtualProtect(a, 5, old, &old);
    logEv("Schwierigkeit-Patch installiert", NOVAL);
}
static void diffTick(void) {             /* every frame while there is a choice */
    int d = difficulty();
    if (d == g_diffWish || d < 0 || d > 2 || !singlePlayer()) return;
    if (diffWrite(g_diffWish)) g_diffGame = d;
}
static void diffCycle(int dir) {
    int d = difficulty(), to = (g_diffWish + 1 + dir + 4) % 4 - 1;         /* as the game, easy, normal, hard */
    if (d < 0 || d > 2 || !singlePlayer()) { s_cpy(g_msg, TR("Schwierigkeit: nur in einem Einzelspieler-Spiel", "Difficulty: only in a single player game")); return; }
    if (g_diffWish < 0) g_diffGame = d;
    if (!diffWrite(to < 0 ? g_diffGame : to)) { s_cpy(g_msg, TR("Schwierigkeit: hier nicht moeglich", "Difficulty: not possible here")); return; }
    g_diffWish = to;
    if (to >= 0) patchDiff();
    s_cpy(g_msg, TR("Schwierigkeit: ", "Difficulty: "));
    if (to < 0) s_cat(g_msg, TR("wie Spiel, ", "as the game, "));
    s_cat(g_msg, difficultyName());
}

/* ---- level statistics ----
   [0x6500D0] -> object with the totals; +0x120 / +0x124 = number of players / table with 0x204 bytes per player. Each value has two
   parts, this section of the level and the ones before (kills 0x4AEB70, secrets 0x4AEC20, gold 0x4AECD0). The trainer reads them
   itself, those functions may send messages. */
typedef struct { int kill[2], secret[2]; float gold[2]; } LevelStat;       /* [0] reached, [1] there are in the level */
static u8* statsObj(void) {
    u8* st;
    return !IsBadReadPtr((void*)ADDR_STATS_P, 4) && (st = *(u8**)ADDR_STATS_P) && !IsBadReadPtr(st, 0x128) ? st : NULL;
}
static int levelTime(const u8* st, float* t) {                 /* seconds played in this level, 0 = no sensible value */
    *t = F(st, 0xAC) + F(st, 0xF0);
    return *t >= 0.0f && *t < 360000.0f;
}
static int levelStat(const u8* st, const u8* p, LevelStat* q) {
    int i = *(int*)(p + PLR_STATIDX_OFS), n = *(int*)(st + 0x120), k;
    const u8* s = *(const u8**)(st + 0x124);
    if (i < 0 || i >= n || n > 256 || !s || IsBadReadPtr(s + i * 0x204, 0x204)) return 0;
    s += i * 0x204;
    q->kill[0]   = *(int*)(s + 0x12C) + *(int*)(s + 0x5C); q->kill[1]   = *(int*)(st + 0xDC) + *(int*)(st + 0x98);
    q->secret[0] = *(int*)(s + 0x148) + *(int*)(s + 0x78); q->secret[1] = *(int*)(st + 0xE0) + *(int*)(st + 0x9C);
    q->gold[0]   = F(s, 0x144) + F(s, 0x74);               q->gold[1]   = F(st, 0xEC) + F(st, 0xA8);
    for (k = 0; k < 2; k++) {
        if (q->kill[k] < 0 || q->kill[k] > 999999 || q->secret[k] < 0 || q->secret[k] > 999999) return 0;
        if (!(q->gold[k] >= 0.0f && q->gold[k] < 10000000.0f)) return 0;
    }
    return 1;
}

/* run speed: horizontal way per game time, a new value every quarter of a second. Teleports do not count: the trainer marks its own
   ones, those of the game are longer than any real step. */
static float g_runSpeed;
static void speedTick(void) {                /* every frame while the compact HUD shows it */
    static u8* lastP; static u32 lastF;
    static float x, z, way, time;
    u8* p = player();
    float* m = p ? nodeMatrix(p) : NULL;
    float dt, d;
    int jump = g_posJump || p != lastP || g_frame - lastF != 1;
    if (!m || inGameMenu() || gamePaused() || g_photo || IsBadReadPtr((void*)ADDR_FRAME_DT, 4)) return;
    dt = *(float*)ADDR_FRAME_DT;
    d = f_sqrt((m[12] - x) * (m[12] - x) + (m[14] - z) * (m[14] - z));
    x = m[12]; z = m[14]; lastP = p; lastF = g_frame; g_posJump = 0;
    if (jump || !(dt > 0.0f && dt < 1.0f) || !(d < (g_fly ? 1000.0f : 1.0f + 200.0f * dt))) return;
    way += d; time += dt;
    if (time < 0.25f) return;
    g_runSpeed = way / time;
    way = time = 0;
}

/* ---------------- timer ---------------- */
static double qpcNow(void) {
    u32 li[2];
    QueryPerformanceCounter(li);
    return (double)li[1] * 4294967296.0 + (double)li[0];
}

/* ---------------- keys ---------------- */
/* Mouse buttons 3-5 (VK 4-6): with HideMouse=Yes the game takes the mouse exclusively, then Windows does not report any
   button. They come from the game's own DirectInput mouse (h_GetState / h_GetData). */
static u8  g_msBtn[3], g_msHit[3], g_msNow[3];   /* state; pressed since the last frame; value for this frame */
static int g_msSeen;                             /* how many of them DirectInput delivers: 0 (no data yet), 2 or 3 */
static void mouseKeysTick(void) { int i; for (i = 0; i < 3; i++) { g_msNow[i] = g_msBtn[i] | g_msHit[i]; g_msHit[i] = 0; } }
static int keyDown(int vk) {
    if (vk >= 4 && vk < 4 + g_msSeen) return g_msNow[vk - 4];
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

static int keyPressed(int vk) {
    int down = keyDown(vk);
    int hit = down && !g_keyPrev[vk];
    g_keyPrev[vk] = (u8)down;
    return hit;
}

static int gameHasFocus(void) {
    u32 pid = 0;
    void* w = GetForegroundWindow();
    if (!w) return 0;
    GetWindowThreadProcessId(w, &pid);
    return pid == GetCurrentProcessId();
}

static void injectDebugKey(u8 sc) {
    g_injKey = sc;
    g_injStart = g_frame;
    g_injDownSent = g_injUpSent = 0;
}

/* ---------------- dump ---------------- */
static void wrRec(HANDLE f, u32 addr, u32 size) {
    u32 w, hdr[2], i;
    static u8 zero[0x1000];
    hdr[0] = addr; hdr[1] = size;
    WriteFile(f, hdr, 8, &w, NULL);
    for (i = 0; i < size; i += 0x100) {
        u32 n = size - i < 0x100 ? size - i : 0x100;
        if (IsBadReadPtr((void*)(addr + i), n)) WriteFile(f, zero, n, &w, NULL);
        else WriteFile(f, (void*)(addr + i), n, &w, NULL);
    }
}

static void doDump(void) {
    char name[48], num[12];
    u8* p = player();
    HANDLE f;
    u32 w, i, nptr = 0;
    static u32 seen[512];

    if (!p) { s_cpy(g_msg, TR("Dump: kein Spieler gefunden", "Dump: no player found")); return; }
    g_dumpCount++;
    s_cpy(name, WRT_DIR "\\wrt_dump_"); s_dec(num, g_dumpCount); s_cat(name, num); s_cat(name, ".bin");
    f = CreateFileA(name, 0x40000000 /*GENERIC_WRITE*/, 0, NULL, 2 /*CREATE_ALWAYS*/, 0x80, NULL);
    if (f == (HANDLE)-1) { s_cpy(g_msg, TR("Dump: Datei-Fehler", "Dump: file error")); return; }

    WriteFile(f, "WRTD0001", 8, &w, NULL);
    wrRec(f, 0x00641000, 0x2000);
    wrRec(f, (u32)p, 0x1000);
    for (i = 0; i < NUM_WEAPONS; i++) {
        u8* wp = weapon(p, i);
        if (wp) { wrRec(f, (u32)wp, 0x400); seen[nptr++] = (u32)wp; }
    }
    for (i = 0; i < 0x1000; i += 1) {
        u32 v, k, dup = 0;
        if (IsBadReadPtr(p + i, 4)) break;
        v = *(u32*)(p + i);
        if (v < 0x00100000 || v >= 0x7FFE0000) continue;
        if (v >= 0x00400000 && v < 0x00A00000) continue;
        if (IsBadReadPtr((void*)v, 0x100)) continue;
        for (k = 0; k < nptr; k++) if (seen[k] == v) { dup = 1; break; }
        if (dup || nptr >= 512) continue;
        seen[nptr++] = v;
        wrRec(f, v, 0x400);
    }
    {   /* nearest NPCs (entity 0x600 + scene node 0x100) for size/state analysis */
        typedef u8* (__fastcall *PFN_NE)(u8*);
        u8* e = NULL;
        u8* best[6] = { 0 };
        float bd[6] = { 1e30f, 1e30f, 1e30f, 1e30f, 1e30f, 1e30f };
        float* pm = nodeMatrix(p);
        int guard = 0, k, j;
        while (pm && guard++ < 20000) {
            float* m; float dx, dy, dz, dd;
            e = ((PFN_NE)FN_NEXT_ENTITY)(e);
            if (!e) break;
            if (IsBadReadPtr(e, 0x100) || *(u32*)(e + 0x14) != ENT_TAG_NPC || !(m = nodeMatrix(e))) continue;
            dx = m[12] - pm[12]; dy = m[13] - pm[13]; dz = m[14] - pm[14]; dd = dx * dx + dy * dy + dz * dz;
            for (k = 0; k < 6; k++) if (dd < bd[k]) {
                for (j = 5; j > k; j--) { bd[j] = bd[j - 1]; best[j] = best[j - 1]; }
                bd[k] = dd; best[k] = e; break;
            }
        }
        for (k = 0; k < 6; k++) if (best[k]) {
            u32 node = *(u32*)(best[k] + 0xC0);
            static const int nofs[] = { 0x10, 0x1C, 0x20, 0x2C, 0x58, 0x5C, 0xE8, 0xF8, 0xFC };
            int q;
            wrRec(f, (u32)best[k], 0x600);
            wrRec(f, node, 0x100);
            for (q = 0; q < 9; q++) {
                u32 ptr;
                if (IsBadReadPtr((void*)(node + nofs[q]), 4)) continue;
                ptr = *(u32*)(node + nofs[q]);
                if (ptr > 0x10000 && ptr < 0x7FFE0000 && !IsBadReadPtr((void*)ptr, 0x40)) wrRec(f, ptr, 0x200);
            }
        }
    }
    CloseHandle(f);
    s_cpy(g_msg, TR("Dump gespeichert: ", "Dump saved: ")); s_cat(g_msg, name);
}

/* ================================================================ */
/* Menu model (v2.5, rebuilt in v2.23): pages + items; one list drives HUD, hotkeys and mouse  */
enum { PG_PLAYER, PG_MOVE, PG_FIGHT, PG_VIEW, PG_SPAWN, PG_CHAPTERS, PG_PROFILES, PG_SETUP,     /* categories (left side) */
       PG_BOXES, PG_SPAWN_N, PG_SPAWN_B, PG_LEVELS,
       PG_ITEM_HP, PG_ITEM_GOLD, PG_ITEM_WPN, PG_ITEM_AMMO, PG_ITEM_MISC,
       PG_KEYS, PG_KEYS_A, PG_KEYS_B, PG_COUNT, PG_NONE /* shown by code only */ };
#define NCAT 8
static const u8 g_pageParent[PG_COUNT] = { PG_PLAYER, PG_MOVE, PG_FIGHT, PG_VIEW, PG_SPAWN, PG_CHAPTERS, PG_PROFILES, PG_SETUP,
                                           PG_VIEW, PG_SPAWN, PG_SPAWN, PG_CHAPTERS,
                                           PG_SPAWN, PG_SPAWN, PG_SPAWN, PG_SPAWN, PG_SPAWN,
                                           PG_SETUP, PG_KEYS, PG_KEYS };
static const char* g_pageTitle[PG_COUNT] = { "Spieler", "Bewegung", "Kampf & Aimbot", "ESP", "Spawnen", "Level", "Profile", "Einstellungen",
                                             "Box-Editor", "Normale Gegner", "Grosse Gegner & Bosse", "Kapitel",
                                             "Leben & Ruestung", "Gold & Schaetze", "Waffen", "Munition", "Power-ups & Sonstiges",
                                             "Tasten", "Spieler & Bewegung", "Kampf, ESP, Spawnen, Profile" };
static const char* g_pageTitleEn[PG_COUNT] = { "Player", "Movement", "Combat & aimbot", "ESP", "Spawning", "Levels", "Profiles", "Settings",
                                             "Box editor", "Normal enemies", "Large enemies & bosses", "Chapter",
                                             "Health & armor", "Gold & treasures", "Weapons", "Ammo", "Power-ups & misc",
                                             "Keys", "Player & movement", "Combat, ESP, spawning, profiles" };
static const char* pageTitle(int pg) { return (g_lang ? g_pageTitleEn : g_pageTitle)[pg]; }
static int pageCat(int pg) { while (g_pageParent[pg] != pg) pg = g_pageParent[pg]; return pg; }

enum { T_TOGGLE, T_ACTION, T_CYCLE, T_SLIDER, T_PAGE, T_HEADER, T_HIDDEN };
enum {
    M_H_ON, M_GOD, M_AMMO, M_PU_INF, M_H_NOW, M_WEAPONS, M_ARMOR, M_PU_GIVE, M_GOLD, M_H_MISC, M_SKIN, M_SUICIDE,
    M_H_SPEED, M_SPEED, M_JUMP, M_TIME, M_FLY, M_H_POS, M_TELE, M_POSSLOT, M_SAVEPOS, M_LOADPOS,
    M_H_ENEMY, M_DAMAGE, M_FREEZE, M_KILLALL, M_DIFF, M_H_AIM, M_AIM, M_AIMFOV, M_AIMSMOOTH, M_AIMRANGE,
    M_H_ESPN, M_ESP, M_ESPDEAD, M_RANGENPC, M_P_BOXES, M_H_ESPI, M_ESPITEMS, M_RANGEITEM,
    M_H_SECRET, M_SECRETS, M_SECFOUND,
    M_H_RADAR, M_RADAR, M_RADARRANGE, M_RADARSIZE, M_RADARPOS, M_RADARITEMS, M_ARROW, M_ENEMYCNT, M_STATS,
    M_BOX_TYPE, M_BOX_PICK, M_BOX_H, M_BOX_W, M_BOX_Y, M_BIRDFWD, M_BOX_SAVE, M_BOX_RESET,
    M_H_SPN, M_P_SPAWN_N, M_P_SPAWN_B, M_SPAWNAGAIN,
    M_H_SPI, M_P_ITEM_HP, M_P_ITEM_GOLD, M_P_ITEM_WPN, M_P_ITEM_AMMO, M_P_ITEM_MISC, M_ITEMAGAIN,
    M_H_WAVE, M_WAVES, M_WAVEN, M_WAVEADD, M_WAVEGAP, M_WAVEBIG, M_WAVESUP,
    M_SPAWNCNT, M_ITEMCNT,
    M_PROF_SLOT, M_PROF_LOAD, M_PROF_SAVE, M_PROF_DEL, M_H_AUTO, M_PROF_LEVEL, M_PROF_START,
    M_LANG, M_MENUSIZE, M_HUD, M_HUDPOS, M_P_KEYS,
    M_P_KEYS_A, M_P_KEYS_B, M_KEYRESET,
    M_MPSPAWN,
    M_COUNT
};
/* vk = default key (see g_bind), key = fixed key of the game itself */
typedef struct { u8 page, type; int vk; const char* key; const char* label; const char* en; int arg; } Item;
static const Item g_items[M_COUNT] = {
    [M_H_ON]       = { PG_PLAYER,  T_HEADER, 0,       "", "Dauerhaft", "Always on", 0 },
    [M_GOD]        = { PG_PLAYER,  T_TOGGLE, VK_NUM1, "", "God-Mode", "God mode", 0 },
    [M_AMMO]       = { PG_PLAYER,  T_TOGGLE, VK_NUM2, "", "Unendlich Munition", "Infinite ammo", 0 },
    [M_PU_INF]     = { PG_PLAYER,  T_TOGGLE, VK_NUM6, "", "Power-ups unendlich", "Infinite power-ups", 0 },
    [M_H_NOW]      = { PG_PLAYER,  T_HEADER, 0,       "", "Sofort geben", "Give now", 0 },
    [M_WEAPONS]    = { PG_PLAYER,  T_ACTION, VK_NUM3, "", "Alle Waffen", "All weapons", 0 },
    [M_ARMOR]      = { PG_PLAYER,  T_ACTION, VK_NUM4, "", "Ruestung 100", "Armor 100", 0 },
    [M_PU_GIVE]    = { PG_PLAYER,  T_ACTION, VK_NUM5, "", "Power-ups geben", "Give power-ups", 0 },
    [M_GOLD]       = { PG_PLAYER,  T_ACTION, VK_MUL,  "", "+500 Gold", "+500 gold", 0 },
    [M_H_MISC]     = { PG_PLAYER,  T_HEADER, 0,       "", "Sonstiges", "Misc", 0 },
    [M_SKIN]       = { PG_PLAYER,  T_ACTION, 0,       "Alt+5", "Skin wechseln", "Change skin", 0 },
    [M_SUICIDE]    = { PG_PLAYER,  T_ACTION, 0,       "Alt+8", "Selbstmord", "Suicide", 0 },

    [M_H_SPEED]    = { PG_MOVE,    T_HEADER, 0,       "", "Tempo", "Speed", 0 },
    [M_SPEED]      = { PG_MOVE,    T_SLIDER, VK_NUM8, "", "Geschwindigkeit", "Run speed", 0 },
    [M_JUMP]       = { PG_MOVE,    T_SLIDER, VK_NUM0, "", "Sprunghoehe", "Jump height", 0 },
    [M_TIME]       = { PG_MOVE,    T_SLIDER, 0x77,    "", "Spieltempo (Zeitlupe)", "Game speed (slow motion)", 0 },
    [M_FLY]        = { PG_MOVE,    T_TOGGLE, VK_SUB,  "", "Fly / Noclip (WASD Space C)", "Fly / noclip (WASD Space C)", 0 },
    [M_H_POS]      = { PG_MOVE,    T_HEADER, 0,       "", "Position", "Position", 0 },
    [M_TELE]       = { PG_MOVE,    T_ACTION, 0x76,    "", "Teleport zum Fadenkreuz", "Teleport to crosshair", 0 },
    [M_POSSLOT]    = { PG_MOVE,    T_CYCLE,  0,       "", "Positions-Platz", "Position slot", 0 },
    [M_SAVEPOS]    = { PG_MOVE,    T_ACTION, VK_NUM7, "", "Position speichern", "Save position", 0 },
    [M_LOADPOS]    = { PG_MOVE,    T_ACTION, VK_NUM9, "", "Position laden", "Load position", 0 },

    [M_H_ENEMY]    = { PG_FIGHT,   T_HEADER, 0,       "", "Gegner", "Enemies", 0 },
    [M_DAMAGE]     = { PG_FIGHT,   T_SLIDER, 0,       "", "Schaden an Gegnern", "Damage to enemies", 0 },
    [M_FREEZE]     = { PG_FIGHT,   T_ACTION, 0,       "Alt+1", "Gegner einfrieren an/aus", "Freeze enemies on/off", 0 },
    [M_KILLALL]    = { PG_FIGHT,   T_ACTION, 0,       "Alt+6", "Alle Gegner toeten", "Kill all enemies", 0 },
    [M_DIFF]       = { PG_FIGHT,   T_CYCLE,  0,       "", "Schwierigkeit", "Difficulty", 0 },
    [M_H_AIM]      = { PG_FIGHT,   T_HEADER, 0,       "", "Aimbot", "Aimbot", 0 },
    [M_AIM]        = { PG_FIGHT,   T_CYCLE,  0x6E,    "", "Aimbot", "Aimbot", 0 },
    [M_AIMFOV]     = { PG_FIGHT,   T_SLIDER, 0,       "", "Radius", "Radius", 0 },
    [M_AIMSMOOTH]  = { PG_FIGHT,   T_SLIDER, 0,       "", "Zielgeschwindigkeit", "Aim speed", 0 },
    [M_AIMRANGE]   = { PG_FIGHT,   T_TOGGLE, 0,       "", "Nur Ziele in ESP-Reichweite", "Only targets within ESP range", 0 },

    [M_H_ESPN]     = { PG_VIEW,    T_HEADER, 0,       "", "Gegner", "Enemies", 0 },
    [M_ESP]        = { PG_VIEW,    T_TOGGLE, 0x6B,    "", "ESP: Gegner-Boxen", "ESP: enemy boxes", 0 },
    [M_ESPDEAD]    = { PG_VIEW,    T_TOGGLE, 0,       "", "ESP: tote Gegner zeigen", "ESP: show dead enemies", 0 },
    [M_RANGENPC]   = { PG_VIEW,    T_SLIDER, 0,       "", "ESP-Reichweite Gegner", "ESP range enemies", 0 },
    [M_P_BOXES]    = { PG_VIEW,    T_PAGE,   0,       "", "Box-Editor (Groesse, Harpyie)", "Box editor (size, harpy)", PG_BOXES },
    [M_H_ESPI]     = { PG_VIEW,    T_HEADER, 0,       "", "Items", "Items", 0 },
    [M_ESPITEMS]   = { PG_VIEW,    T_TOGGLE, 0,       "", "ESP: Items (gelb)", "ESP: items (yellow)", 0 },
    [M_RANGEITEM]  = { PG_VIEW,    T_SLIDER, 0,       "", "ESP-Reichweite Items", "ESP range items", 0 },
    [M_H_SECRET]   = { PG_VIEW,    T_HEADER, 0,       "", "Geheimnisse", "Secrets", 0 },
    [M_SECRETS]    = { PG_VIEW,    T_TOGGLE, 0,       "", "ESP: Geheimnisse", "ESP: secrets", 0 },
    [M_SECFOUND]   = { PG_VIEW,    T_TOGGLE, 0,       "", "Gefundene auch zeigen", "Show found ones too", 0 },
    [M_H_RADAR]    = { PG_VIEW,    T_HEADER, 0,       "", "Radar & Anzeige", "Radar & display", 0 },
    [M_RADAR]      = { PG_VIEW,    T_TOGGLE, 0,       "", "Radar", "Radar", 0 },
    [M_RADARRANGE] = { PG_VIEW,    T_SLIDER, 0,       "", "Radar-Reichweite", "Radar range", 0 },
    [M_RADARSIZE]  = { PG_VIEW,    T_SLIDER, 0,       "", "Radar-Groesse", "Radar size", 0 },
    [M_RADARPOS]   = { PG_VIEW,    T_CYCLE,  0,       "", "Radar-Ecke", "Radar corner", 0 },
    [M_RADARITEMS] = { PG_VIEW,    T_TOGGLE, 0,       "", "Radar: Items zeigen", "Radar: show items", 0 },
    [M_ARROW]      = { PG_VIEW,    T_TOGGLE, 0,       "", "Pfeil zum naechsten Gegner", "Arrow to the nearest enemy", 0 },
    [M_ENEMYCNT]   = { PG_VIEW,    T_TOGGLE, 0,       "", "Gegnerzaehler im HUD", "Enemy counter in the HUD", 0 },
    [M_STATS]      = { PG_VIEW,    T_TOGGLE, 0,       "", "Statistik im HUD", "Stats in HUD", 0 },

    [M_BOX_TYPE]   = { PG_BOXES,   T_CYCLE,  0,       "", "Gegner", "Enemy", 0 },
    [M_BOX_PICK]   = { PG_BOXES,   T_ACTION, 0,       "", "Gegner in der Bildmitte waehlen", "Pick the enemy at screen centre", 0 },
    [M_BOX_H]      = { PG_BOXES,   T_SLIDER, 0,       "", "Hoehe", "Height", 0 },
    [M_BOX_W]      = { PG_BOXES,   T_SLIDER, 0,       "", "Breite", "Width", 0 },
    [M_BOX_Y]      = { PG_BOXES,   T_SLIDER, 0,       "", "Verschiebung hoch/runter", "Offset up/down", 0 },
    [M_BIRDFWD]    = { PG_BOXES,   T_SLIDER, 0,       "", "Harpyie: Box nach vorne", "Harpy: box forward", 0 },
    [M_BOX_SAVE]   = { PG_BOXES,   T_ACTION, 0,       "", "Speichern (bleibt nach Neustart)", "Save (kept after restart)", 0 },
    [M_BOX_RESET]  = { PG_BOXES,   T_ACTION, 0,       "", "Diesen Gegner auf Standard zuruecksetzen", "Reset this enemy to default", 0 },

    [M_H_SPN]      = { PG_SPAWN,   T_HEADER, 0,       "", "Gegner", "Enemies", 0 },
    [M_P_SPAWN_N]  = { PG_SPAWN,   T_PAGE,   0,       "", "Normale Gegner", "Normal enemies", PG_SPAWN_N },
    [M_P_SPAWN_B]  = { PG_SPAWN,   T_PAGE,   0,       "", "Grosse Gegner & Bosse", "Large enemies & bosses", PG_SPAWN_B },
    [M_SPAWNAGAIN] = { PG_SPAWN,   T_ACTION, 0x7A /*F11*/, "", "Nochmal spawnen", "Spawn again", 0 },
    [M_H_SPI]      = { PG_SPAWN,   T_HEADER, 0,       "", "Items", "Items", 0 },
    [M_P_ITEM_HP]  = { PG_SPAWN,   T_PAGE,   0,       "", "Leben & Ruestung", "Health & armor", PG_ITEM_HP },
    [M_P_ITEM_GOLD]= { PG_SPAWN,   T_PAGE,   0,       "", "Gold & Schaetze", "Gold & treasures", PG_ITEM_GOLD },
    [M_P_ITEM_WPN] = { PG_SPAWN,   T_PAGE,   0,       "", "Waffen", "Weapons", PG_ITEM_WPN },
    [M_P_ITEM_AMMO]= { PG_SPAWN,   T_PAGE,   0,       "", "Munition", "Ammo", PG_ITEM_AMMO },
    [M_P_ITEM_MISC]= { PG_SPAWN,   T_PAGE,   0,       "", "Power-ups & Sonstiges", "Power-ups & misc", PG_ITEM_MISC },
    [M_ITEMAGAIN]  = { PG_SPAWN,   T_ACTION, 0x17A /*Shift+F11*/, "", "Nochmal spawnen", "Spawn again", 0 },
    [M_H_WAVE]     = { PG_SPAWN,   T_HEADER, 0,       "", "Arena-Wellen", "Arena waves", 0 },
    [M_WAVES]      = { PG_SPAWN,   T_TOGGLE, 0,       "", "Wellen", "Waves", 0 },
    [M_WAVEN]      = { PG_SPAWN,   T_SLIDER, 0,       "", "Gegner in Welle 1", "Enemies in wave 1", 0 },
    [M_WAVEADD]    = { PG_SPAWN,   T_SLIDER, 0,       "", "Mehr je Welle", "More per wave", 0 },
    [M_WAVEGAP]    = { PG_SPAWN,   T_SLIDER, 0,       "", "Pause zwischen Wellen", "Pause between waves", 0 },
    [M_WAVEBIG]    = { PG_SPAWN,   T_TOGGLE, 0,       "", "Grosse Gegner ab Welle 5", "Large enemies from wave 5", 0 },
    [M_WAVESUP]    = { PG_SPAWN,   T_TOGGLE, 0,       "", "Nachschub nach jeder Welle", "Supplies after each wave", 0 },
    [M_SPAWNCNT]   = { PG_NONE,    T_SLIDER, 0,       "", "Anzahl pro Klick", "Count per click", 0 },     /* on the enemy lists */
    [M_ITEMCNT]    = { PG_NONE,    T_SLIDER, 0,       "", "Anzahl pro Klick", "Count per click", 0 },     /* on the item lists */

    [M_PROF_SLOT]  = { PG_PROFILES,T_CYCLE,  0,       "", "Profil", "Profile", 0 },
    [M_PROF_LOAD]  = { PG_PROFILES,T_ACTION, 0,       "", "Profil jetzt laden", "Load profile now", 0 },
    [M_PROF_SAVE]  = { PG_PROFILES,T_ACTION, 0,       "", "Aktuelle Einstellungen hier speichern", "Save current settings here", 0 },
    [M_PROF_DEL]   = { PG_PROFILES,T_ACTION, 0,       "", "Profil loeschen", "Delete profile", 0 },
    [M_H_AUTO]     = { PG_PROFILES,T_HEADER, 0,       "", "Dieses Profil automatisch laden", "Load this profile automatically", 0 },
    [M_PROF_LEVEL] = { PG_PROFILES,T_TOGGLE, 0,       "", "In diesem Level", "In this level", 0 },
    [M_PROF_START] = { PG_PROFILES,T_TOGGLE, 0,       "", "Beim Spielstart", "At game start", 0 },

    [M_LANG]       = { PG_SETUP,   T_CYCLE,  0,       "", "Sprache / Language", "Sprache / Language", 0 },
    [M_MENUSIZE]   = { PG_SETUP,   T_CYCLE,  0,       "", "Menuegroesse", "Menu size", 0 },
    [M_HUD]        = { PG_SETUP,   T_TOGGLE, VK_F3,   "", "Kleines HUD", "Small HUD", 0 },
    [M_HUDPOS]     = { PG_SETUP,   T_CYCLE,  0,       "", "Position kleines HUD", "Small HUD position", 0 },
    [M_P_KEYS]     = { PG_SETUP,   T_PAGE,   0,       "", "Tasten belegen", "Change keys", PG_KEYS },

    [M_P_KEYS_A]   = { PG_KEYS,    T_PAGE,   0,       "", "Spieler & Bewegung", "Player & movement", PG_KEYS_A },
    [M_P_KEYS_B]   = { PG_KEYS,    T_PAGE,   0,       "", "Kampf, ESP, Spawnen, Profile", "Combat, ESP, spawning, profiles", PG_KEYS_B },
    [M_KEYRESET]   = { PG_KEYS,    T_HIDDEN, 0,       "", "Alle Tasten auf Standard", "All keys back to default", 0 },

    [M_MPSPAWN]    = { PG_LEVELS,  T_HIDDEN, 0,       "", "MP-Spawnpunkt", "MP spawn point", 0 },
};
static const char* itemLabel(int id) { return g_lang ? g_items[id].en : g_items[id].label; }

/* page changes: every page remembers its selected line, so "back" returns to where you came from */
static int g_pageSel[PG_COUNT], g_sel;       /* line action (item id, ACT_*) of the selected line */
static void gameKeysLoad(void);
static void setSel(int act) { g_sel = act; g_pageSel[g_menuPage] = act; }
static void goPage(int pg) {
    g_menuPage = pg;
    g_sel = g_pageSel[pg];
    if (pg >= PG_KEYS && pg <= PG_KEYS_B) gameKeysLoad();          /* may have changed in the game's menu */
}
static void menuBack(void) { if (g_pageParent[g_menuPage] != g_menuPage) goPage(g_pageParent[g_menuPage]); }
static void menuCat(int d) { goPage((pageCat(g_menuPage) + d + NCAT) % NCAT); }

/* menu size: font height in px, always small enough for the whole panel */
#define MENU_COLS 94           /* text columns of the panel */
#define MENU_BODY 24           /* lines of the page area */
#define MENU_ROWS (MENU_BODY + 4)      /* + title, status, message, keys */
static const int g_menuSizes[] = { 0, 80, 100, 125, 150, 175, 200 };      /* percent, 0 = auto */
#define NMENUSIZE 7
static int g_menuSize;         /* index into g_menuSizes */
static int g_menuPct = 100;    /* size really used */
static int menuPx(void) {
    int pct = g_menuSizes[g_menuSize], px;
    if (!pct) {
        pct = g_surfW * 9 / 16 < g_surfH ? g_surfW * 9 / 16 : g_surfH;
        pct /= 10;
        if (pct < 100) pct = 100;
        if (pct > 200) pct = 200;
    }
    px = (17 * pct + 50) / 100;
    while (px > 8 && (MENU_ROWS * (px + px / 8) + px + 2 * (px * 2 / 3) > g_surfH || MENU_COLS * px * 56 / 100 + 2 * (px * 2 / 3) > g_surfW)) px--;
    g_menuPct = (px * 100 + 8) / 17;
    return px;
}


/* ---- switches and sliders kept in wrt_settings.cfg (name = fixed name in the file, up to 15 characters) ---- */
static const struct { int id; int* v; const char* name; } g_setSw[] = {
    { M_RADAR, &g_radar, "radar" }, { M_RADARITEMS, &g_radarItems, "radaritems" }, { M_ARROW, &g_arrow, "enemyarrow" },
    { M_ENEMYCNT, &g_enemyCnt, "enemycount" }, { M_WAVEBIG, &g_waveBig, "wavebig" }, { M_WAVESUP, &g_waveSup, "wavesupply" },
    { M_STATS, &g_hudStats, "hudstats" }, { M_SECFOUND, &g_secFound, "secretsfound" }
};
static const struct { int id; const char* name; } g_setSl[] = {
    { M_RADARRANGE, "radarrange" }, { M_RADARSIZE, "radarsize" },
    { M_WAVEN, "wavestart" }, { M_WAVEADD, "wavemore" }, { M_WAVEGAP, "wavepause" }
};
#define NSETSW ((int)(sizeof(g_setSw) / sizeof(g_setSw[0])))
#define NSETSL ((int)(sizeof(g_setSl) / sizeof(g_setSl[0])))
static int* switchVar(int id) { int i; for (i = 0; i < NSETSW; i++) if (g_setSw[i].id == id) return g_setSw[i].v; return NULL; }

/* ---- sliders ---- */
typedef struct { float* v; float mn, mx, st, def; } SliderDef;
static float g_boxDummy;
static float* boxField(int which);      /* box editor (defined with the ESP code) */
static void   boxChanged(void);

static void teleportCrosshair(void);     /* defined with the ray test */
static void waveStart(void);
static void waveStop(void);
static void waveTick(void);

static int sliderDef(int id, SliderDef* d) {
    d->v = NULL; d->def = 0;
    switch (id) {
    case M_DAMAGE:   d->v = &g_dmgMul;    d->mn = 1;    d->mx = 10;   d->st = 1;     d->def = 1;   break;
    case M_SPEED:    d->v = &g_speed;     d->mn = 1;    d->mx = 10;   d->st = 0.5f;  d->def = 1;   break;
    case M_JUMP:     d->v = &g_jumpH;     d->mn = 1;    d->mx = 16;   d->st = 0.5f;  d->def = 1;   break;
    case M_TIME:     d->v = &g_timeScale; d->mn = 0.1f; d->mx = 3;    d->st = 0.1f;  d->def = 1;   break;
    case M_BIRDFWD:  d->v = &g_birdFwd;   d->mn = 0;    d->mx = 4;    d->st = 0.25f; d->def = 1;   break;
    case M_AIMFOV:   d->v = &g_aimRadius; d->mn = 20;   d->mx = 600;  d->st = 10;    d->def = 150; break;
    case M_AIMSMOOTH:d->v = &g_aimSpeed;  d->mn = 0.05f;d->mx = 1;    d->st = 0.05f; d->def = 0.5f;break;
    case M_RANGENPC: d->v = &g_rangeNpc;  d->mn = 10;   d->mx = 1000; d->st = 10;    d->def = 1000; break;
    case M_RANGEITEM:d->v = &g_rangeItem; d->mn = 5;    d->mx = 500;  d->st = 5;     d->def = 60;  break;
    case M_ITEMCNT:  d->v = &g_itemN;     d->mn = 1;    d->mx = 10;   d->st = 1;     d->def = 1;   break;
    case M_SPAWNCNT: d->v = &g_spawnN;    d->mn = 1;    d->mx = 10;   d->st = 1;     d->def = 1;   break;
    case M_RADARRANGE:d->v = &g_radarRange;d->mn = 10;  d->mx = 150;  d->st = 5;     d->def = 50;  break;
    case M_RADARSIZE:d->v = &g_radarSize; d->mn = 12;   d->mx = 40;   d->st = 1;     d->def = 22;  break;
    case M_WAVEN:    d->v = &g_waveN;     d->mn = 1;    d->mx = 20;   d->st = 1;     d->def = 4;   break;
    case M_WAVEADD:  d->v = &g_waveAdd;   d->mn = 0;    d->mx = 10;   d->st = 1;     d->def = 2;   break;
    case M_WAVEGAP:  d->v = &g_waveGap;   d->mn = 3;    d->mx = 30;   d->st = 1;     d->def = 8;   break;
    case M_BOX_H:    d->v = boxField(0);  d->mn = 0.2f; d->mx = 30;   d->st = 0.1f;  break;
    case M_BOX_W:    d->v = boxField(1);  d->mn = 0.2f; d->mx = 15;   d->st = 0.1f;  break;
    case M_BOX_Y:    d->v = boxField(2);  d->mn = -5;   d->mx = 5;    d->st = 0.1f;  break;
    default: return 0;
    }
    return 1;
}

static void sliderChanged(int id) {
    if (id == M_SPEED) applySpeed();
    if (id == M_DAMAGE) patchDamage();
    if (id == M_TIME) {
        if (g_timeScale > 0.95f && g_timeScale < 1.05f) g_timeScale = 1.0f; else g_timeLast = g_timeScale;
        patchTime();
    }
    if (id == M_RANGEITEM) g_cacheFrame = 0;
    if (id == M_BOX_H || id == M_BOX_W || id == M_BOX_Y) boxChanged();
    { int i; for (i = 0; i < NSETSL; i++) if (g_setSl[i].id == id) g_setDirty = GetTickCount() | 1; }        /* written by settingsTick */
}

static void sliderSet(int id, float v) {
    SliderDef d;
    float k;
    if (!sliderDef(id, &d) || !d.v) return;
    if (v < d.mn) v = d.mn;
    if (v > d.mx) v = d.mx;
    k = (v - d.mn) / d.st;
    k = (float)(int)(k + 0.5f);
    v = d.mn + k * d.st;
    if (v > d.mx) v = d.mx;
    *d.v = v;
    sliderChanged(id);
}

static float sliderFrac(int id) {
    SliderDef d;
    if (!sliderDef(id, &d) || !d.v || d.mx <= d.mn) return 0;
    return (*d.v - d.mn) / (d.mx - d.mn);
}

/* hotkeys step through presets (next preset above the current value, wraps) */
static void sliderPreset(int id) {
    static const float sp[] = { 1, 1.5f, 2, 3, 4, 5, 7, 10 };
    static const float jp[] = { 1, 2, 3, 5, 7, 10, 16 };
    static const float dp[] = { 1, 2, 3, 5, 10 };
    const float* t; int n, i;
    SliderDef d;
    if (!sliderDef(id, &d) || !d.v) return;
    if (id == M_TIME) { sliderSet(id, g_timeScale == 1.0f ? g_timeLast : 1.0f); return; }      /* on/off */
    if (id == M_SPEED) { t = sp; n = 8; } else if (id == M_JUMP) { t = jp; n = 7; } else if (id == M_DAMAGE) { t = dp; n = 5; } else return;
    for (i = 0; i < n; i++) if (t[i] > *d.v + 0.001f) break;
    sliderSet(id, i < n ? t[i] : t[0]);
}

static void s_flt2(char* d, float f) {     /* two decimals */
    int neg = f < 0; u32 i, frac;
    if (neg) f = -f;
    if (f > 999999.0f) f = 999999.0f;
    i = (u32)f; frac = (u32)((f - (float)i) * 100.0f + 0.5f);
    if (frac >= 100) { i++; frac = 0; }
    if (neg && (i || frac)) *d++ = '-';
    s_dec(d, i); while (*d) d++;
    *d++ = '.'; *d++ = (char)('0' + frac / 10); *d++ = (char)('0' + frac % 10); *d = 0;
}

/* ---- profiles (wrt_profiles.cfg) ---- */
#define NPROF 5
typedef struct { int used, god, ammo, pu, esp, items, secrets, dead, aim, aimrange; float speed, jump, aimr, aims, bird, rnpc, ritem, dmg; } Prof;
static Prof g_prof[NPROF + 1];
static int  g_profSel = 1, g_profStart, g_profStartDone, g_cfgLoaded;
#define MAXLP 96
static char g_lpName[MAXLP][40];
static int  g_lpProf[MAXLP], g_nlp;

static void levelKey(char* out) {          /* "lev_1_1_outdoor" (lower case, no extension) */
    const char* s = levelShort(g_curLevel);
    int i;
    for (i = 0; i < 39 && s[i] && s[i] != '.'; i++) out[i] = (s[i] >= 'A' && s[i] <= 'Z') ? (char)(s[i] + 32) : s[i];
    out[i] = 0;
}
static int levelProfile(void) {
    char k[40]; int i;
    levelKey(k);
    if (!k[0]) return 0;
    for (i = 0; i < g_nlp; i++) if (s_eq(g_lpName[i], k)) return g_lpProf[i];
    return 0;
}
static void setLevelProfile(int n) {          /* n = 0 removes the mapping */
    char k[40]; int i;
    levelKey(k);
    if (!k[0]) return;
    for (i = 0; i < g_nlp; i++) if (s_eq(g_lpName[i], k)) {
        if (n) g_lpProf[i] = n;
        else { g_nlp--; s_cpy(g_lpName[i], g_lpName[g_nlp]); g_lpProf[i] = g_lpProf[g_nlp]; }
        return;
    }
    if (n && g_nlp < MAXLP) { s_cpy(g_lpName[g_nlp], k); g_lpProf[g_nlp++] = n; }
}

/* own files live in bin\wrtrainer\; reading falls back to the old place in bin\ (up to v2.11) */
static int  fileRead(const char* name, char* buf, int max) {
    u32 got = 0;
    char path[96];
    HANDLE f;
    s_cpy(path, WRT_DIR "\\"); s_cat(path, name);
    f = CreateFileA(path, 0x80000000 /*GENERIC_READ*/, 1, NULL, 3 /*OPEN_EXISTING*/, 0x80, NULL);
    if (f == (HANDLE)-1) f = CreateFileA(name, 0x80000000, 1, NULL, 3, 0x80, NULL);
    if (f == (HANDLE)-1) return -1;
    ReadFile(f, buf, (u32)(max - 1), &got, NULL);
    CloseHandle(f);
    buf[got] = 0;
    return (int)got;
}
static int fileWrite(const char* name, const char* buf) {
    u32 w;
    char path[96];
    HANDLE f;
    s_cpy(path, WRT_DIR "\\"); s_cat(path, name);
    CreateDirectoryA(WRT_DIR, NULL);
    f = CreateFileA(path, 0x40000000, 0, NULL, 2, 0x80, NULL);
    if (f == (HANDLE)-1) return 0;
    WriteFile(f, buf, (u32)s_len(buf), &w, NULL);
    CloseHandle(f);
    return 1;
}

/* tiny tokenizer */
static const char* skipSp(const char* p) { while (*p == ' ' || *p == '\t' || *p == '\r') p++; return p; }
static const char* readTok(const char* p, char* out, int max) {
    int n = 0;
    p = skipSp(p);
    while (*p && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n' && *p != '=') { if (n < max - 1) out[n++] = *p; p++; }
    out[n] = 0;
    return p;
}
static float parseF(const char* s) {
    float v = 0, sc = 0.1f; int neg = 0;
    if (*s == '-') { neg = 1; s++; }
    while (*s >= '0' && *s <= '9') v = v * 10 + (float)(*s++ - '0');
    if (*s == '.') { s++; while (*s >= '0' && *s <= '9') { v += (float)(*s++ - '0') * sc; sc *= 0.1f; } }
    return neg ? -v : v;
}
static const char* nextLine(const char* p) { while (*p && *p != '\n') p++; return *p ? p + 1 : p; }

static void profFromCurrent(Prof* q) {
    u8* p = player();
    q->used = 1;
    q->god = p && (*(u32*)(p + PLR_FLAGS_OFS) & PLR_FLAG_GOD) ? 1 : 0;
    q->ammo = g_infAmmo; q->pu = g_infPowerups; q->esp = g_esp; q->items = g_espItems; q->secrets = g_secrets; q->dead = g_espDead; q->aim = g_aimMode; q->aimrange = g_aimInRange;
    q->speed = g_speed; q->dmg = g_dmgMul; q->jump = g_jumpH; q->aimr = g_aimRadius; q->aims = g_aimSpeed; q->rnpc = g_rangeNpc; q->ritem = g_rangeItem;
}
static void profApply(int n) {
    Prof* q = &g_prof[n];
    u8* p = player();
    if (n < 1 || n > NPROF || !q->used) return;
    if (p) { if (q->god) *(u32*)(p + PLR_FLAGS_OFS) |= PLR_FLAG_GOD; else *(u32*)(p + PLR_FLAGS_OFS) &= ~PLR_FLAG_GOD; }
    g_infAmmo = q->ammo; g_infPowerups = q->pu; g_esp = q->esp; g_espItems = q->items; g_secrets = q->secrets ? 1 : 0; g_espDead = q->dead;
    g_aimMode = q->aim >= 0 && q->aim <= 2 ? q->aim : 0;
    g_aimInRange = q->aimrange ? 1 : 0;
    g_speed = q->speed; g_jumpH = q->jump; g_aimRadius = q->aimr; g_aimSpeed = q->aims;
    sliderSet(M_SPEED, g_speed); sliderSet(M_JUMP, g_jumpH);
    sliderSet(M_DAMAGE, q->dmg >= 1.0f ? q->dmg : 1.0f);
    sliderSet(M_AIMFOV, g_aimRadius); sliderSet(M_AIMSMOOTH, g_aimSpeed);
    if (q->rnpc > 0) sliderSet(M_RANGENPC, q->rnpc);
    if (q->ritem > 0) sliderSet(M_RANGEITEM, q->ritem);
    g_cacheFrame = 0;
}

static char g_fileBuf[65536];           /* largest file: wrt_positions.cfg, 256 lines of up to 240 characters */

/* ---- key bindings (menu pages "Keys", saved in wrt_keys.cfg) ----
   code = virtual key | KM_*, 0 = no key; the defaults are the vk column of g_items */
#define KM_SHIFT 0x100
#define KM_CTRL  0x200
#define KM_ANY   0x300
enum { KB_MENU = M_COUNT, KB_DUMP, KB_CATPREV, KB_CATNEXT, KB_BACK, KB_COUNT };     /* functions without a menu item; from KB_CATPREV on: only while the menu is open */
typedef struct { int id; u8 page; const char* name; } Bind;     /* name = fixed name in wrt_keys.cfg */
static const Bind g_bind[] = {
    { M_GOD, PG_KEYS_A, "god" },           { M_AMMO, PG_KEYS_A, "ammo" },         { M_PU_INF, PG_KEYS_A, "powerups_inf" },
    { M_WEAPONS, PG_KEYS_A, "weapons" },   { M_ARMOR, PG_KEYS_A, "armor" },       { M_PU_GIVE, PG_KEYS_A, "powerups" },
    { M_GOLD, PG_KEYS_A, "gold" },         { M_SKIN, PG_KEYS_A, "skin" },         { M_SUICIDE, PG_KEYS_A, "suicide" },
    { M_SPEED, PG_KEYS_A, "speed" },       { M_JUMP, PG_KEYS_A, "jump" },         { M_TIME, PG_KEYS_A, "gamespeed" },
    { M_FLY, PG_KEYS_A, "fly" },           { M_TELE, PG_KEYS_A, "teleport" },     { M_POSSLOT, PG_KEYS_A, "posslot_next" },
    { M_SAVEPOS, PG_KEYS_A, "savepos" },   { M_LOADPOS, PG_KEYS_A, "loadpos" },
    { M_DAMAGE, PG_KEYS_B, "damage" },     { M_FREEZE, PG_KEYS_B, "freeze" },     { M_KILLALL, PG_KEYS_B, "killall" },
    { M_DIFF, PG_KEYS_B, "difficulty" },
    { M_AIM, PG_KEYS_B, "aimbot" },        { M_AIMRANGE, PG_KEYS_B, "aim_esprange" },
    { M_ESP, PG_KEYS_B, "esp" },           { M_ESPDEAD, PG_KEYS_B, "esp_dead" },  { M_ESPITEMS, PG_KEYS_B, "esp_items" },
    { M_SECRETS, PG_KEYS_B, "esp_secrets" },
    { M_RADAR, PG_KEYS_B, "radar" },       { M_ARROW, PG_KEYS_B, "enemy_arrow" }, { M_ENEMYCNT, PG_KEYS_B, "enemy_count" },
    { M_SPAWNAGAIN, PG_KEYS_B, "spawn_enemy" }, { M_ITEMAGAIN, PG_KEYS_B, "spawn_item" }, { M_WAVES, PG_KEYS_B, "waves" },
    { M_PROF_SLOT, PG_KEYS_B, "profile_next" }, { M_PROF_LOAD, PG_KEYS_B, "profile_load" },
    { KB_MENU, PG_KEYS, "menu" },          { KB_CATPREV, PG_KEYS, "menu_prev" },  { KB_CATNEXT, PG_KEYS, "menu_next" },
    { KB_BACK, PG_KEYS, "menu_back" },     { M_HUD, PG_KEYS, "hud" },             { M_HUDPOS, PG_KEYS, "hudpos" },
    { M_STATS, PG_KEYS, "hud_stats" },     { KB_DUMP, PG_KEYS, "dump" }
};
#define NBIND ((int)(sizeof(g_bind) / sizeof(g_bind[0])))
static int  g_bkey[KB_COUNT];
static int  g_capId = -1;          /* function that waits for its new key, -1 = none */
static int  g_kbHold;              /* key pressed during the capture: hidden from the game until released */
static u32  g_kbHoldEnd;
static char g_gameKey[0x108][20];  /* game command per DirectInput code (0x100.. = mouse buttons) */

static int kbBlocked(void) { return g_capId >= 0 || g_kbHold; }

static const char* bindLabel(int id) {
    switch (id) {
    case KB_MENU:      return TR("Trainer-Menue", "Trainer menu");
    case KB_CATPREV:   return TR("Im Menue: Kategorie zurueck", "In menu: previous category");
    case KB_CATNEXT:   return TR("Im Menue: Kategorie vor", "In menu: next category");
    case KB_BACK:      return TR("Im Menue: Ebene zurueck", "In menu: back");
    case M_HUD:        return TR("Kleines HUD an/aus", "Small HUD on/off");
    case KB_DUMP:      return TR("Dump (Fehlersuche)", "Dump (debugging)");
    case M_SPAWNAGAIN: return TR("Gegner nochmal spawnen", "Spawn enemy again");
    case M_ITEMAGAIN:  return TR("Item nochmal spawnen", "Spawn item again");
    case M_PROF_SLOT:  return TR("Naechstes Profil waehlen", "Select next profile");
    case M_POSSLOT:    return TR("Naechster Positions-Platz", "Next position slot");
    case M_WAVES:      return TR("Arena-Wellen an/aus", "Arena waves on/off");
    }
    return itemLabel(id);
}
static int keyDefault(int id) {
    switch (id) {
    case KB_MENU:    return VK_F5;
    case KB_DUMP:    return VK_F4;
    case KB_CATPREV: return 0x21;      /* Page Up */
    case KB_CATNEXT: return 0x22;      /* Page Down */
    case KB_BACK:    return 0x08;      /* Backspace */
    }
    return g_items[id].vk;
}
/* fixed keys of the open menu */
static const u8 g_navVk[] = { 0x26, 0x28, 0x25, 0x27, 0x0D, 0x1B };       /* up, down, left, right, Enter, Esc */
#define NNAV 6
static int navFixed(int vk) { int i; for (i = 0; i < NNAV; i++) if (g_navVk[i] == vk) return 1; return 0; }
/* not usable: left/right mouse, modifiers, Win keys, NumLock (switches the number pad), media and IME keys */
static int keyAllowed(int vk) {
    if (vk < 4 || vk > 0xE2 || vk == 7 || (vk >= 0x10 && vk <= 0x12)) return 0;
    if ((vk >= 0x15 && vk <= 0x1A) || (vk >= 0x1C && vk <= 0x1F)) return 0;
    if ((vk >= 0x5B && vk <= 0x5F) || vk == 0x90 || (vk >= 0xA0 && vk <= 0xB7)) return 0;
    return 1;
}

static void keyName(int code, char* out) {
    static const struct { int vk; const char* de; const char* en; } nm[] = {
        { 0x04, "Maus3", "Mouse3" }, { 0x05, "Maus4", "Mouse4" }, { 0x06, "Maus5", "Mouse5" },
        { 0x08, "Ruecktaste", "Backspace" }, { 0x09, "Tab", "Tab" }, { 0x0D, "Enter", "Enter" }, { 0x13, "Pause", "Pause" },
        { 0x14, "CapsLock", "CapsLock" }, { 0x1B, "Esc", "Esc" }, { 0x20, "Leertaste", "Space" }, { 0x21, "Bild auf", "Page Up" },
        { 0x22, "Bild ab", "Page Down" }, { 0x23, "Ende", "End" }, { 0x24, "Pos1", "Home" }, { 0x25, "Links", "Left" },
        { 0x26, "Hoch", "Up" }, { 0x27, "Rechts", "Right" }, { 0x28, "Runter", "Down" }, { 0x2C, "Druck", "Print" },
        { 0x2D, "Einfg", "Insert" }, { 0x2E, "Entf", "Delete" }, { 0x6A, "Num*", "Num*" }, { 0x6B, "Num+", "Num+" },
        { 0x6D, "Num-", "Num-" }, { 0x6E, "Num.", "Num." }, { 0x6F, "Num/", "Num/" }, { 0x91, "Rollen", "ScrollLock" }
    };
    int vk = code & 0xFF, i;
    u32 ch;
    char t[8];
    out[0] = 0;
    if (!code) { s_cpy(out, "-"); return; }
    if (code & KM_CTRL) s_cat(out, TR("Strg+", "Ctrl+"));
    if (code & KM_SHIFT) s_cat(out, "Shift+");
    if (vk >= 0x70 && vk <= 0x87) { s_cat(out, "F"); s_dec(t, (u32)(vk - 0x6F)); s_cat(out, t); return; }
    if (vk >= 0x60 && vk <= 0x69) { s_cat(out, "Num"); s_dec(t, (u32)(vk - 0x60)); s_cat(out, t); return; }
    for (i = 0; i < (int)(sizeof(nm) / sizeof(nm[0])); i++) if (nm[i].vk == vk) { s_cat(out, g_lang ? nm[i].en : nm[i].de); return; }
    ch = (vk >= '0' && vk <= '9') || (vk >= 'A' && vk <= 'Z') ? (u32)vk : MapVirtualKeyA((u32)vk, 2) & 0xFFFF;
    switch (ch) {                              /* the overlay font has no umlauts */
    case 0xC4: s_cat(out, "Ae"); return;
    case 0xD6: s_cat(out, "Oe"); return;
    case 0xDC: s_cat(out, "Ue"); return;
    case 0xDF: s_cat(out, "ss"); return;
    }
    if (ch > 32 && ch < 127) { t[0] = (char)ch; t[1] = 0; s_cat(out, t); return; }
    s_cat(out, TR("Taste ", "Key ")); s_dec(t, (u32)vk); s_cat(out, t);
}

/* virtual key -> DirectInput code */
static int keyScan(int vk) {
    int sc;
    if (vk >= 4 && vk <= 6) return vk == 6 ? 0 : 0x102 + vk - 4;      /* the game knows only 4 mouse buttons */
    if (vk == 0x13) return 0xC5;
    if (vk == 0x2C) return 0xB7;
    sc = (int)(MapVirtualKeyA((u32)vk, 0) & 0x7F);
    if (sc && ((vk >= 0x21 && vk <= 0x28) || vk == 0x2D || vk == 0x2E || vk == 0x6F)) sc |= 0x80;
    return sc;
}

/* the player's own bindings: controls.ini, without it [Command] in willrock.ini. Lines: NAME = " { 0x3B } { 0x38 0x2 } "
   Only single keys count; the game ignores held Shift/Ctrl, so the trainer's modifiers do not avoid a clash. */
static void gameKeysLoad(void) {
    const char *p, *q;
    int in = 0, i;
    for (i = 0; i < 0x108; i++) g_gameKey[i][0] = 0;
    if (fileRead("controls.ini", g_fileBuf, sizeof(g_fileBuf)) <= 0 && fileRead("willrock.ini", g_fileBuf, sizeof(g_fileBuf)) <= 0) return;
    for (p = g_fileBuf; *p; p = nextLine(p)) {
        char cmd[20];
        q = skipSp(p);
        if (*q == '[') {
            const char* w = "[Command]";
            while (*w && *q == *w) { q++; w++; }
            in = !*w;
            continue;
        }
        if (!in) continue;
        q = readTok(q, cmd, sizeof(cmd));
        while (cmd[0] && *q && *q != '\n') {
            int n = 0, code = 0;
            if (*q++ != '{') continue;
            while (*q && *q != '\n' && *q != '}') {
                if (q[0] != '0' || (q[1] | 32) != 'x') { q++; continue; }
                for (q += 2, code = 0, n++; ; q++) {
                    int c = *q | 32;
                    if (*q >= '0' && *q <= '9') code = code * 16 + *q - '0';
                    else if (c >= 'a' && c <= 'f') code = code * 16 + c - 'a' + 10;
                    else break;
                }
            }
            if (n == 1 && code > 0 && code < 0x108 && !g_gameKey[code][0]) s_cpy(g_gameKey[code], cmd);
        }
    }
}
/* who else uses this key? NULL = nobody (menu keys: hidden from the game while the menu is open) */
static const char* keyClash(int id, int code) {
    int vk = code & 0xFF, sc;
    if (!code || (id >= KB_CATPREV && id <= KB_BACK)) return NULL;
    sc = keyScan(vk);
    if (sc && g_gameKey[sc][0]) return g_gameKey[sc];
    if (vk == 0x75 || vk == 0x78 || vk == 0x7B || vk == 0x6F || vk == 0x2D || vk == 0x24 || vk == 0x2E) return TR("Grafikmod", "graphics mod");
    if (vk == 'C') return TR("Fly runter", "fly down");
    return NULL;
}

static void keysSave(void) {
    char* o = g_fileBuf; char t[32]; int i;
    o[0] = 0;
    o = s_cat(o, "# Will Rock Trainer - keys: function, code (0 = no key), key name. Delete this file for the default keys.\r\n");
    for (i = 0; i < NBIND; i++) {
        int k = g_bkey[g_bind[i].id];
        o = s_cat(o, g_bind[i].name); o = s_cat(o, " "); s_dec(t, (u32)k); o = s_cat(o, t);
        o = s_cat(o, " "); keyName(k, t); o = s_cat(o, t); o = s_cat(o, "\r\n");
    }
    if (!fileWrite("wrt_keys.cfg", g_fileBuf)) s_cpy(g_msg, TR("Fehler: wrt_keys.cfg nicht schreibbar", "Error: cannot write wrt_keys.cfg"));
}
static void keysDefault(void) { int i; for (i = 0; i < NBIND; i++) g_bkey[g_bind[i].id] = keyDefault(g_bind[i].id); }
static void keysLoad(void) {
    const char* p;
    u8 seen[NBIND];
    int i, j;
    keysDefault();
    if (fileRead("wrt_keys.cfg", g_fileBuf, sizeof(g_fileBuf)) <= 0) return;
    for (i = 0; i < NBIND; i++) seen[i] = 0;
    for (p = g_fileBuf; *p; p = nextLine(p)) {
        char k[24], v[16];
        int c;
        readTok(readTok(p, k, sizeof(k)), v, sizeof(v));
        if (v[0] < '0' || v[0] > '9') continue;
        c = (int)parseF(v);
        if (c && ((c & ~(0xFF | KM_ANY)) || !keyAllowed(c & 0xFF) || (c & 0xFF) == 0x1B)) continue;
        for (i = 0; i < NBIND; i++) if (s_eq(k, g_bind[i].name)) { g_bkey[g_bind[i].id] = c; seen[i] = 1; }
    }
    if (!g_bkey[KB_MENU]) g_bkey[KB_MENU] = VK_F5;                 /* the menu must stay reachable */
    for (i = 0; i < NBIND; i++) {                                /* defaults never double a key from the file */
        int id = g_bind[i].id;
        if (id == KB_MENU) continue;
        if (g_bkey[id] == g_bkey[KB_MENU]) g_bkey[id] = 0;
        if (!seen[i] && g_bkey[id]) for (j = 0; j < NBIND; j++) if (seen[j] && g_bkey[g_bind[j].id] == g_bkey[id]) { g_bkey[id] = 0; break; }
    }
}

static void bindSet(int id, int code) {
    char k[32];
    const char* c = keyClash(id, code);
    int i;
    keyName(code, k);
    if (id >= M_COUNT && id != KB_DUMP && navFixed(code & 0xFF)) { s_cpy(g_msg, k); s_cat(g_msg, TR(" ist im Menue fest belegt - andere Taste waehlen", " has a fixed use in the menu - choose another key")); return; }
    if (code == g_bkey[KB_MENU] && id != KB_MENU) { s_cpy(g_msg, k); s_cat(g_msg, TR(" oeffnet das Trainer-Menue - andere Taste waehlen", " opens the trainer menu - choose another key")); return; }
    s_cpy(g_msg, TR("Neue Taste: ", "New key: ")); s_cat(g_msg, k);
    if (c) { s_cat(g_msg, TR(" - Achtung, belegt: ", " - careful, also used: ")); s_cat(g_msg, c); }
    for (i = 0; i < NBIND; i++) if (g_bind[i].id != id && g_bkey[g_bind[i].id] == code) {
        g_bkey[g_bind[i].id] = 0;
        s_cpy(g_msg, k); s_cat(g_msg, TR(" war belegt, jetzt ohne Taste: ", " was taken, now without a key: ")); s_cat(g_msg, bindLabel(g_bind[i].id));
    }
    g_bkey[id] = code;
    keysSave();
}
static void bindClear(int id) {
    if (id == KB_MENU) { s_cpy(g_msg, TR("Das Menue braucht eine Taste", "The menu needs a key")); return; }
    if (!g_bkey[id]) return;
    g_bkey[id] = 0;
    s_cpy(g_msg, TR("Taste entfernt", "Key removed"));
    keysSave();
}
static void captureStart(int id) {
    int vk;
    for (vk = 4; vk <= 0xE2; vk++) keyPressed(vk);               /* keys already held do not count */
    g_capId = id;
    s_cpy(g_msg, TR("Taste, Radklick oder Maus-Seitentaste druecken (Esc = Abbruch)", "Press a key, the wheel button or a mouse side button (Esc = cancel)"));
}
static void captureCancel(void) { g_capId = -1; s_cpy(g_msg, TR("Abgebrochen", "Cancelled")); }
/* 1 = a function waits for its key, no hotkeys in this frame */
static int captureTick(void) {
    int vk, hit = 0, id = g_capId;
    if (id < 0) return 0;
    if (!g_mouseMenu) { g_capId = -1; return 0; }
    for (vk = 4; vk <= 0xE2; vk++) if (keyPressed(vk) && !hit && keyAllowed(vk)) hit = vk;
    if (!hit || keyDown(0x12 /*Alt: Alt+Tab, Alt+F4*/)) return 1;
    g_kbHold = hit; g_kbHoldEnd = g_frame + 3;
    if (hit == 0x1B) { captureCancel(); return 1; }
    g_capId = -1;
    bindSet(id, hit | (keyDown(0x10) ? KM_SHIFT : 0) | (keyDown(0x11) ? KM_CTRL : 0));
    return 1;
}
/* key text of a menu line: own key, otherwise the game's fixed debug key (Alt+n) */
static void itemKeyText(int id, char* out) {
    out[0] = 0;
    if (g_bkey[id]) keyName(g_bkey[id], out); else s_cpy(out, g_items[id].key);
}

/* ---- saved positions: 9 slots per level, kept in wrt_positions.cfg ---- */
#define NPOSSLOT 9
#define MAXPOS 256
typedef struct { char lv[40]; int slot; float pos[3], rot[9]; } PosSlot;       /* rot = rows right / up / forward of the player's node */
static PosSlot g_pos[MAXPOS];
static int     g_nPos, g_posSlot = 1;

/* coordinates are written and read in double, so nothing gets lost: dec decimals (up to 7); strict reading, 0 = not a number */
static void s_fltN(char* d, float f, int dec) {
    double v = f;
    u32 m = 1, i, r; int k;
    if (v < 0) { v = -v; *d++ = '-'; }
    if (!(v < 4000000.0)) v = 4000000.0;
    for (k = 0; k < dec; k++) m *= 10;
    i = (u32)v; r = (u32)((v - (double)i) * (double)m + 0.5);
    if (r >= m) { i++; r = 0; }
    s_dec(d, i); while (*d) d++;
    *d++ = '.'; d[dec] = 0;
    for (k = dec - 1; k >= 0; k--) { d[k] = (char)('0' + r % 10); r /= 10; }
}
static int parseNum(const char* s, float* out) {
    double v = 0, sc = 1; int neg = *s == '-', n = 0;
    if (neg) s++;
    for (; *s >= '0' && *s <= '9'; s++, n++) v = v * 10 + (double)(*s - '0');
    if (*s == '.') for (s++; *s >= '0' && *s <= '9'; s++, n++) { v = v * 10 + (double)(*s - '0'); sc *= 10; }
    if (*s || !n || n > 15) return 0;
    *out = (float)(neg ? -v / sc : v / sc);
    return 1;
}

static void posKey(char* k) { levelKey(k); for (; *k; k++) if (*k <= ' ' || *k == '=') *k = '_'; }        /* one word in the file */
static PosSlot* posFind(const char* lv, int slot) {
    int i;
    for (i = 0; i < g_nPos; i++) if (g_pos[i].slot == slot && s_eq(g_pos[i].lv, lv)) return &g_pos[i];
    return NULL;
}
static PosSlot* posCur(void) { char k[40]; posKey(k); return posFind(k, g_posSlot); }                      /* selected slot in this level, NULL = empty */

static int posSaveFile(void) {
    char* o = g_fileBuf; char t[24]; int i, j;
    o[0] = 0;
    o = s_cat(o, "# Will Rock Trainer - saved positions: level, slot 1-9, x y z, view (right, up, forward). Damaged lines are skipped.\r\n");
    for (i = 0; i < g_nPos; i++) {
        PosSlot* s = &g_pos[i];
        o = s_cat(o, s->lv); o = s_cat(o, " "); s_dec(t, (u32)s->slot); o = s_cat(o, t);
        for (j = 0; j < 12; j++) {
            if (j < 3) s_fltN(t, s->pos[j], 4); else s_fltN(t, s->rot[j - 3], 7);
            o = s_cat(o, " "); o = s_cat(o, t);
        }
        o = s_cat(o, "\r\n");
    }
    return fileWrite("wrt_positions.cfg", g_fileBuf);
}
static void posLoadFile(void) {
    const char* p;
    g_nPos = 0;
    if (fileRead("wrt_positions.cfg", g_fileBuf, sizeof(g_fileBuf)) <= 0) return;
    for (p = g_fileBuf; *p; p = nextLine(p)) {
        PosSlot s; PosSlot* d;
        char t[24]; float n;
        int j, ok = 1;
        const char* q = readTok(p, s.lv, sizeof(s.lv));
        if (!s.lv[0] || s.lv[0] == '#') continue;
        q = readTok(q, t, sizeof(t));
        if (!parseNum(t, &n) || n < 1 || n > NPOSSLOT || n != (float)(int)n) continue;
        s.slot = (int)n;
        for (j = 0; j < 12 && ok; j++) {
            q = readTok(q, t, sizeof(t));
            ok = parseNum(t, &n) && n > -1000000.0f && n < 1000000.0f;
            if (j < 3) s.pos[j] = n; else s.rot[j - 3] = n;
        }
        for (j = 0; j < 9 && ok; j += 3) {                       /* a row of zeros would squash the player's node */
            float l = s.rot[j] * s.rot[j] + s.rot[j + 1] * s.rot[j + 1] + s.rot[j + 2] * s.rot[j + 2];
            ok = l > 0.01f && l < 100.0f;
        }
        if (!ok) continue;
        d = posFind(s.lv, s.slot);
        if (!d) { if (g_nPos >= MAXPOS) continue; d = &g_pos[g_nPos++]; }
        *d = s;
    }
}

static void posMsg(const char* s) { char t[8]; s_cpy(g_msg, TR("Platz ", "Slot ")); s_dec(t, (u32)g_posSlot); s_cat(g_msg, t); s_cat(g_msg, s); }
static void posStore(u8* p) {
    float* m = nodeMatrix(p);
    PosSlot* s;
    char k[40];
    int i;
    if (!m) { s_cpy(g_msg, TR("Szenenknoten nicht gefunden", "Scene node not found")); return; }
    posKey(k);
    if (!k[0]) { s_cpy(g_msg, TR("Kein Level aktiv", "No level active")); return; }
    s = posFind(k, g_posSlot);
    if (!s) {
        if (g_nPos >= MAXPOS) { s_cpy(g_msg, TR("Positionsliste voll - einen belegten Platz ueberschreiben", "Position list full - overwrite a used slot")); return; }
        s = &g_pos[g_nPos++];
        s_cpy(s->lv, k); s->slot = g_posSlot;
    }
    for (i = 0; i < 3; i++) { s->pos[i] = m[12 + i]; s->rot[i] = m[i]; s->rot[3 + i] = m[4 + i]; s->rot[6 + i] = m[8 + i]; }
    posMsg(posSaveFile() ? TR(": Position + Blickrichtung gespeichert", ": position + view saved") : TR(": nur bis zum Beenden (wrt_positions.cfg nicht schreibbar)", ": only until you quit (cannot write wrt_positions.cfg)"));
}
static void posGoto(u8* p) {
    PosSlot* s = posCur();
    float* m;
    int i;
    if (!s) {
        posMsg(TR(" ist leer", " is empty"));
        if (g_bkey[M_SAVEPOS]) { char k[32]; keyName(g_bkey[M_SAVEPOS], k); s_cat(g_msg, " ("); s_cat(g_msg, k); s_cat(g_msg, TR(" = speichern)", " = save)")); }
        return;
    }
    m = nodeMatrix(p);
    if (m) for (i = 0; i < 3; i++) { m[i] = s->rot[i]; m[4 + i] = s->rot[3 + i]; m[8 + i] = s->rot[6 + i]; }
    setPlayerPos(p, s->pos);
    for (i = 0; i < 3; i++) { F(p, PLR_VEL_OFS + 4 * i) = 0.0f; g_flyPos[i] = s->pos[i]; }
    g_posJump = 1;
    posMsg(TR(": Position geladen", ": position loaded"));
}
static void profSaveFile(void) {
    char* o = g_fileBuf; char t[24]; int i;
    o[0] = 0;
    o = s_cat(o, "# Will Rock Trainer - Profile (wird vom Trainer geschrieben)\r\nstart "); s_dec(t, (u32)g_profStart); o = s_cat(o, t); o = s_cat(o, "\r\n");
    for (i = 1; i <= NPROF; i++) {
        Prof* q = &g_prof[i];
        if (!q->used) continue;
        o = s_cat(o, "profile "); s_dec(t, (u32)i); o = s_cat(o, t);
        o = s_cat(o, " god="); s_dec(t, (u32)q->god); o = s_cat(o, t);
        o = s_cat(o, " ammo="); s_dec(t, (u32)q->ammo); o = s_cat(o, t);
        o = s_cat(o, " pu="); s_dec(t, (u32)q->pu); o = s_cat(o, t);
        o = s_cat(o, " esp="); s_dec(t, (u32)q->esp); o = s_cat(o, t);
        o = s_cat(o, " items="); s_dec(t, (u32)q->items); o = s_cat(o, t);
        o = s_cat(o, " secrets="); s_dec(t, (u32)q->secrets); o = s_cat(o, t);
        o = s_cat(o, " dead="); s_dec(t, (u32)q->dead); o = s_cat(o, t);
        o = s_cat(o, " aim="); s_dec(t, (u32)q->aim); o = s_cat(o, t);
        o = s_cat(o, " aimrange="); s_dec(t, (u32)q->aimrange); o = s_cat(o, t);
        o = s_cat(o, " speed="); s_flt2(t, q->speed); o = s_cat(o, t);
        o = s_cat(o, " jump="); s_flt2(t, q->jump); o = s_cat(o, t);
        o = s_cat(o, " dmg="); s_flt2(t, q->dmg); o = s_cat(o, t);
        o = s_cat(o, " aimr="); s_flt2(t, q->aimr); o = s_cat(o, t);
        o = s_cat(o, " aims="); s_flt2(t, q->aims); o = s_cat(o, t);
        o = s_cat(o, " rnpc="); s_flt2(t, q->rnpc); o = s_cat(o, t);
        o = s_cat(o, " ritem="); s_flt2(t, q->ritem); o = s_cat(o, t);
        o = s_cat(o, "\r\n");
    }
    for (i = 0; i < g_nlp; i++) {
        o = s_cat(o, "level "); o = s_cat(o, g_lpName[i]); o = s_cat(o, " ");
        s_dec(t, (u32)g_lpProf[i]); o = s_cat(o, t); o = s_cat(o, "\r\n");
    }
    if (!fileWrite("wrt_profiles.cfg", g_fileBuf)) s_cpy(g_msg, TR("Fehler: wrt_profiles.cfg nicht schreibbar", "Error: cannot write wrt_profiles.cfg"));
}

static void profLoadFile(void) {
    const char* p = g_fileBuf;
    char k[40], v[40];
    if (fileRead("wrt_profiles.cfg", g_fileBuf, sizeof(g_fileBuf)) <= 0) return;
    while (*p) {
        const char* q = readTok(p, k, 40);
        if (s_eq(k, "start")) { q = readTok(q, v, 40); g_profStart = (int)parseF(v); if (g_profStart < 0 || g_profStart > NPROF) g_profStart = 0; }
        else if (s_eq(k, "level")) {
            char nm[40];
            q = readTok(q, nm, 40); q = readTok(q, v, 40);
            if (nm[0] && g_nlp < MAXLP) { int n = (int)parseF(v); if (n >= 1 && n <= NPROF) { s_cpy(g_lpName[g_nlp], nm); g_lpProf[g_nlp++] = n; } }
        } else if (s_eq(k, "profile")) {
            int n; Prof* r;
            q = readTok(q, v, 40); n = (int)parseF(v);
            if (n >= 1 && n <= NPROF) {
                r = &g_prof[n];
                r->used = 1; r->speed = 1; r->dmg = 1; r->jump = 1; r->aimr = 150; r->aims = 0.5f; r->bird = 1; r->rnpc = 1000; r->ritem = 60;
                for (;;) {
                    q = readTok(q, k, 40);
                    if (!k[0]) break;
                    if (*q != '=') continue;
                    q = readTok(q + 1, v, 40);
                    if (s_eq(k, "god")) r->god = (int)parseF(v);
                    else if (s_eq(k, "ammo")) r->ammo = (int)parseF(v);
                    else if (s_eq(k, "pu")) r->pu = (int)parseF(v);
                    else if (s_eq(k, "esp")) r->esp = (int)parseF(v);
                    else if (s_eq(k, "items")) r->items = (int)parseF(v);
                    else if (s_eq(k, "secrets")) r->secrets = (int)parseF(v);
                    else if (s_eq(k, "dead")) r->dead = (int)parseF(v);
                    else if (s_eq(k, "aim")) r->aim = (int)parseF(v);
                    else if (s_eq(k, "aimrange")) r->aimrange = (int)parseF(v);
                    else if (s_eq(k, "speed")) r->speed = parseF(v);
                    else if (s_eq(k, "jump")) r->jump = parseF(v);
                    else if (s_eq(k, "dmg")) r->dmg = parseF(v);
                    /* fps= / fov= (up to v2.8) are ignored: FPS limit and FOV are in the graphics mod now */
                    else if (s_eq(k, "aimr")) r->aimr = parseF(v);
                    else if (s_eq(k, "aims")) r->aims = parseF(v);
                    else if (s_eq(k, "rnpc")) r->rnpc = parseF(v);
                    else if (s_eq(k, "ritem")) r->ritem = parseF(v);
                }
            }
        }
        p = nextLine(p);
    }
}

/* box editor (implemented after the ESP size table) */
static void boxCycle(int dir);
static void boxPickNearest(void);
static void boxSave(void);
static void boxReset(void);
static const char* boxSelName(void);
static void boxLoadFile(void);

static int itemState(int id) {
    u8* p = player();
    SliderDef d;
    switch (id) {
    case M_GOD:    return p && (*(u32*)(p + PLR_FLAGS_OFS) & PLR_FLAG_GOD);
    case M_AMMO:   return g_infAmmo;
    case M_PU_INF: return g_infPowerups;
    case M_FLY:    return g_fly;
    case M_ESP:    return g_esp;
    case M_HUD:    return g_showHud;
    case M_ESPDEAD: return g_espDead;
    case M_ESPITEMS: return g_espItems;
    case M_SECRETS: return g_secrets;
    case M_DIFF:   return g_diffWish >= 0;
    case M_AIM:    return g_aimMode != 0;
    case M_AIMRANGE: return g_aimInRange;
    case M_SPEED: case M_JUMP: case M_DAMAGE: case M_TIME:
        return sliderDef(id, &d) && d.v && (*d.v > d.def + 0.001f || *d.v < d.def - 0.001f);
    case M_PROF_LEVEL: return levelProfile() == g_profSel;
    case M_PROF_START: return g_profStart == g_profSel;
    case M_WAVES:  return g_waveOn;
    }
    return switchVar(id) ? *switchVar(id) : 0;
}
/* counts as an active function in the category list and in the line "Active" of the HUD: options only while their main switch is on */
static int itemActive(int id) {
    switch (id) {
    case M_RADARITEMS: case M_RADARRANGE: case M_RADARSIZE: case M_RADARPOS: if (!g_radar) return 0; break;
    case M_WAVEBIG: case M_WAVESUP: case M_WAVEN: case M_WAVEADD: case M_WAVEGAP: if (!g_waveOn) return 0; break;
    case M_SECFOUND: if (!g_secrets) return 0; break;
    }
    return itemState(id);
}

static int pageActive(int pg) {
    int i, n = 0;
    if (pg == PG_PROFILES || pg == PG_SETUP) return 0;
    for (i = 0; i < M_COUNT; i++) if (g_items[i].page == pg && itemActive(i)) n++;
    return n;
}

static void itemValue(int id, char* out) {
    char t[24];
    out[0] = 0;
    switch (id) {
    case M_SPEED: s_flt(out, g_speed); s_cat(out, "x"); break;
    case M_TIME: s_flt2(out, g_timeScale); s_cat(out, "x"); if (g_timePatched < 0) s_cat(out, TR(" (Patch fehlgeschlagen)", " (patch failed)")); break;
    case M_DAMAGE: s_cpy(out, "x"); s_dec(out + 1, (u32)(g_dmgMul + 0.5f)); if (g_dmgPatched < 0) s_cat(out, TR(" (Patch fehlgeschlagen)", " (patch failed)")); break;
    case M_JUMP:  if (g_jumpH <= 1.001f) s_cpy(out, TR("AUS", "OFF")); else { s_flt(out, g_jumpH); s_cat(out, TR("x hoch", "x height")); } break;
    case M_BIRDFWD: s_flt2(out, g_birdFwd); s_cat(out, " m"); break;
    case M_AIMFOV: s_dec(out, (u32)g_aimRadius); s_cat(out, " px"); break;
    case M_AIMSMOOTH: s_dec(out, (u32)(g_aimSpeed * 100.0f + 0.5f)); s_cat(out, g_aimSpeed > 0.99f ? TR(" % (sofort)", " % (instant)") : " %"); break;
    case M_SPAWNCNT: s_dec(out, (u32)g_spawnN); break;
    case M_RANGENPC: if (g_rangeNpc > 999.0f) s_cpy(out, TR("unbegrenzt", "unlimited")); else { s_dec(out, (u32)g_rangeNpc); s_cat(out, " m"); } break;
    case M_RANGEITEM: s_dec(out, (u32)g_rangeItem); s_cat(out, " m"); break;
    case M_HUDPOS: s_cpy(out, (g_lang ? g_hudPosEn : g_hudPosDe)[g_hudPos]); break;
    case M_BOX_H: case M_BOX_W: case M_BOX_Y: {
        float* f = boxField(id - M_BOX_H);
        if (f) { s_flt2(out, *f); s_cat(out, " m"); } else s_cpy(out, "-");
        break; }
    case M_BOX_TYPE: s_cpy(out, boxSelName()); break;
    case M_POSSLOT: s_dec(out, (u32)g_posSlot); s_cat(out, posCur() ? TR(" (belegt)", " (used)") : TR(" (leer)", " (empty)")); break;
    case M_LOADPOS: if (!posCur()) s_cpy(out, TR("(leer)", "(empty)")); break;
    case M_RADARRANGE: s_dec(out, (u32)(g_radarRange + 0.5f)); s_cat(out, " m"); break;
    case M_RADARSIZE: s_dec(out, (u32)(g_radarSize + 0.5f)); s_cat(out, " %"); break;
    case M_RADARPOS: s_cpy(out, (g_lang ? g_radarPosEn : g_radarPosDe)[g_radarPos]); break;
    case M_WAVEN: s_dec(out, (u32)(g_waveN + 0.5f)); break;
    case M_WAVEADD: s_cpy(out, "+"); s_dec(out + 1, (u32)(g_waveAdd + 0.5f)); break;
    case M_WAVEGAP: s_dec(out, (u32)(g_waveGap + 0.5f)); s_cat(out, " s"); break;
    case M_DIFF:  s_cpy(out, g_diffWish < 0 ? TR("wie Spiel", "as the game") : diffName(g_diffWish)); break;
    case M_AIM:   s_cpy(out, (g_lang ? g_aimModeEn : g_aimModeTxt)[g_aimMode]); break;
    case M_MPSPAWN: s_dec(out, (u32)g_mpSpawn); break;
    case M_ITEMCNT: s_dec(out, (u32)g_itemN); break;
    case M_ITEMAGAIN: s_cpy(out, itemTypeLabel(g_itemIdx)); if (g_itemN > 1.5f) { s_cat(out, " x"); s_dec(t, (u32)g_itemN); s_cat(out, t); } break;
    case M_SPAWNAGAIN: s_cpy(out, spawnLabel(g_spawnIdx)); if (g_spawnN > 1.5f) { s_cat(out, " x"); s_dec(t, (u32)g_spawnN); s_cat(out, t); } break;
    case M_MENUSIZE:
        if (!g_menuSize) s_cpy(out, "Auto (");
        s_dec(t, (u32)(g_menuSize ? g_menuSizes[g_menuSize] : g_menuPct)); s_cat(out, t); s_cat(out, g_menuSize ? " %" : " %)");
        break;
    case M_LANG: s_cpy(out, g_lang ? "English" : "Deutsch"); break;
    case M_PROF_SLOT:
        s_dec(out, (u32)g_profSel);
        s_cat(out, g_prof[g_profSel].used ? TR("  (belegt)", "  (used)") : TR("  (leer)", "  (empty)"));
        break;
    }
}

/* wrt_settings.cfg, one "name value" per line: "lang de|en", "hudpos N", "menusize percent" (0 = auto), "posslot N",
   "radarpos N", then the switches (0/1) and sliders of g_setSw / g_setSl. Missing lines = default. */
static void saveSettings(void) {
    char b[1024], t[24]; int i;               /* up to 40 characters per line */
    s_cpy(b, g_lang ? "lang en\r\n" : "lang de\r\n");
    s_cat(b, "hudpos "); s_dec(t, (u32)g_hudPos); s_cat(b, t); s_cat(b, "\r\n");
    s_cat(b, "menusize "); s_dec(t, (u32)g_menuSizes[g_menuSize]); s_cat(b, t); s_cat(b, "\r\n");
    s_cat(b, "posslot "); s_dec(t, (u32)g_posSlot); s_cat(b, t); s_cat(b, "\r\n");
    s_cat(b, "radarpos "); s_dec(t, (u32)g_radarPos); s_cat(b, t); s_cat(b, "\r\n");
    for (i = 0; i < NSETSW; i++) { s_cat(b, g_setSw[i].name); s_cat(b, *g_setSw[i].v ? " 1\r\n" : " 0\r\n"); }
    for (i = 0; i < NSETSL; i++) {
        SliderDef d;
        if (!sliderDef(g_setSl[i].id, &d) || !d.v) continue;
        s_cat(b, g_setSl[i].name); s_cat(b, " "); s_flt2(t, *d.v); s_cat(b, t); s_cat(b, "\r\n");
    }
    g_setDirty = 0;
    fileWrite("wrt_settings.cfg", b);
}
/* one line of the file (k = name, r = rest of the line), for everything after "menusize" */
static void readSetting(const char* k, const char* r) {
    char v[16]; int i;
    readTok(r, v, sizeof(v));
    if (!v[0]) return;
    if (s_eq(k, "posslot")) { i = (int)parseF(v); if (i >= 1 && i <= NPOSSLOT) g_posSlot = i; }
    if (s_eq(k, "radarpos")) { i = (int)parseF(v); if (i >= 0 && i < NRADARPOS) g_radarPos = i; }
    for (i = 0; i < NSETSW; i++) if (s_eq(k, g_setSw[i].name)) *g_setSw[i].v = parseF(v) != 0;
    for (i = 0; i < NSETSL; i++) if (s_eq(k, g_setSl[i].name)) sliderSet(g_setSl[i].id, parseF(v));
}
/* sliders: not on every step of a drag, only when it is over or half a second after the last step */
static void settingsTick(int dragging) { if (g_setDirty && !dragging && (int)(GetTickCount() - g_setDirty) > 500) saveSettings(); }

static void doItem(int id, int dir) {
    u8* p = player();
    int i, n;
    char t[16];
    if (g_items[id].type == T_SLIDER) {        /* +/- one step (keys use presets) */
        SliderDef d;
        if (sliderDef(id, &d) && d.v) sliderSet(id, *d.v + (float)dir * d.st);
        return;
    }
    if (g_items[id].type == T_PAGE) { goPage(g_items[id].arg); return; }
    switch (id) {
    case M_GOD:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        *(u32*)(p + PLR_FLAGS_OFS) ^= PLR_FLAG_GOD;
        s_cpy(g_msg, itemState(M_GOD) ? TR("God-Mode AN", "God mode ON") : TR("God-Mode AUS", "God mode OFF"));
        break;
    case M_AMMO:
        g_infAmmo ^= 1;
        s_cpy(g_msg, g_infAmmo ? TR("Unendlich Munition AN", "Infinite ammo ON") : TR("Unendlich Munition AUS", "Infinite ammo OFF"));
        break;
    case M_WEAPONS:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        for (i = 0, n = 0; i < NUM_WEAPONS; i++) {
            u8* w = weapon(p, i);
            if (!w) continue;
            if (!(*(u32*)(w + WPN_FLAGS_OFS) & WPN_FLAG_OWNED)) n++;
            *(u32*)(w + WPN_FLAGS_OFS) |= WPN_FLAG_OWNED;
            if (F(w, WPN_MAXAMMO_OFS) > 0.0f) F(w, WPN_AMMO_OFS) = F(w, WPN_MAXAMMO_OFS);
        }
        s_cpy(g_msg, TR("Alle Waffen: ", "All weapons: ")); s_dec(t, (u32)n); s_cat(g_msg, t); s_cat(g_msg, TR(" neu", " new"));
        break;
    case M_ARMOR:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        if (F(p, PLR_ARMOR_OFS) < 100.0f) F(p, PLR_ARMOR_OFS) = 100.0f;
        *(u32*)(p + PLR_NETFLAGS_OFS) |= 0x40000;
        s_cpy(g_msg, TR("Ruestung 100", "Armor 100"));
        break;
    case M_PU_GIVE:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        for (i = 0, n = 0; i < 3; i++) {
            int* st = (int*)(p + PLR_POWERUP_OFS + 8 * i);
            if (*st == 0) { *st = 1; F(p, PLR_POWERUP_OFS + 8 * i + 4) = 0.0f; n++; }
        }
        *(u32*)(p + PLR_NETFLAGS_OFS) |= 0x3000000;
        s_cpy(g_msg, TR("Power-ups: ", "Power-ups: ")); s_dec(t, (u32)n); s_cat(g_msg, t); s_cat(g_msg, TR(" neu (I/O/P)", " new (I/O/P)"));
        break;
    case M_PU_INF:
        g_infPowerups ^= 1;
        s_cpy(g_msg, g_infPowerups ? TR("Power-ups laufen nicht ab", "Power-ups never expire") : TR("Power-ups normal", "Power-ups normal"));
        break;
    case M_GOLD:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        F(p, PLR_GOLD_OFS) += 500.0f;
        *(u32*)(p + PLR_NETFLAGS_OFS) |= 0x200000;
        s_cpy(g_msg, "+500 Gold");
        break;
    case M_FLY:
        g_fly ^= 1;
        g_flyInit = 0;
        applySpeed();
        s_cpy(g_msg, g_fly ? TR("Fly AN (WASD, Space hoch, C runter, Shift schnell)", "Fly ON (WASD, Space up, C down, Shift fast)") : TR("Fly AUS", "Fly OFF"));
        break;
    case M_TELE: teleportCrosshair(); break;
    case M_POSSLOT: {
        char v[24];
        g_posSlot = (g_posSlot - 1 + dir + NPOSSLOT) % NPOSSLOT + 1;
        saveSettings();
        itemValue(id, v);
        s_cpy(g_msg, TR("Positions-Platz ", "Position slot ")); s_cat(g_msg, v);
        break;
    }
    case M_SAVEPOS: case M_LOADPOS:
        if (!p) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
        if (id == M_SAVEPOS) posStore(p); else posGoto(p);
        break;
    case M_ESP:      g_esp ^= 1; s_cpy(g_msg, g_esp ? TR("ESP AN", "ESP ON") : TR("ESP AUS", "ESP OFF")); break;
    case M_ESPDEAD:  g_espDead ^= 1; s_cpy(g_msg, g_espDead ? TR("ESP: tote Gegner werden gezeigt", "ESP: showing dead enemies") : TR("ESP: nur lebende Gegner", "ESP: living enemies only")); break;
    case M_ESPITEMS: g_cacheFrame = 0; g_espItems ^= 1; s_cpy(g_msg, g_espItems ? TR("ESP: Items AN", "ESP: items ON") : TR("ESP: Items AUS", "ESP: items OFF")); break;
    case M_SECRETS:  g_secrets ^= 1; s_cpy(g_msg, g_secrets ? TR("ESP: Geheimnisse AN", "ESP: secrets ON") : TR("ESP: Geheimnisse AUS", "ESP: secrets OFF")); break;
    case M_DIFF:     diffCycle(dir); break;
    case M_RADAR: case M_RADARITEMS: case M_ARROW: case M_ENEMYCNT: case M_STATS: case M_SECFOUND: case M_WAVEBIG: case M_WAVESUP:
        *switchVar(id) ^= 1;
        g_cacheFrame = 0;                      /* items may be missing in the entity list */
        saveSettings();
        s_cpy(g_msg, itemLabel(id)); s_cat(g_msg, *switchVar(id) ? TR(": AN", ": ON") : TR(": AUS", ": OFF"));
        break;
    case M_RADARPOS:
        g_radarPos = (g_radarPos + dir + NRADARPOS) % NRADARPOS;
        saveSettings();
        s_cpy(g_msg, "Radar: "); s_cat(g_msg, (g_lang ? g_radarPosEn : g_radarPosDe)[g_radarPos]);
        break;
    case M_WAVES: if (g_waveOn) waveStop(); else waveStart(); break;
    case M_AIM:
        g_aimMode = (g_aimMode + dir + 3) % 3;
        s_cpy(g_msg, "Aimbot: "); s_cat(g_msg, (g_lang ? g_aimModeEn : g_aimModeTxt)[g_aimMode]);
        break;
    case M_AIMRANGE:
        g_aimInRange ^= 1;
        s_cpy(g_msg, g_aimInRange ? TR("Aimbot: nur in ESP-Reichweite", "Aimbot: ESP range only") : TR("Aimbot: ganze Reichweite", "Aimbot: any distance"));
        break;
    case M_BOX_TYPE:  boxCycle(dir); break;
    case M_BOX_PICK:  boxPickNearest(); break;
    case M_BOX_SAVE:  boxSave(); break;
    case M_BOX_RESET: boxReset(); break;
    case M_MPSPAWN:
        if (!isMpLevel()) { s_cpy(g_msg, TR("Nur auf MP-Karten (mpdm)", "MP maps only (mpdm)")); break; }
        mpTeleport(g_mpSpawn + dir);
        break;
    case M_SPAWNAGAIN: g_pendingSpawn = g_spawnIdx + 1; break;
    case M_ITEMAGAIN:  g_pendingItem = g_itemIdx + 1; break;
    case M_MENUSIZE:
        g_menuSize = (g_menuSize + dir + NMENUSIZE) % NMENUSIZE;
        saveSettings();
        s_cpy(g_msg, TR("Menuegroesse geaendert (wird bei Platzmangel verkleinert)", "Menu size changed (reduced if it does not fit)"));
        break;
    case M_HUD:
        g_showHud ^= 1;
        s_cpy(g_msg, g_showHud ? TR("Kleines HUD AN", "Small HUD ON") : TR("Kleines HUD AUS", "Small HUD OFF"));
        break;
    case M_HUDPOS:
        g_hudPos = (g_hudPos + dir + NHUDPOS) % NHUDPOS;
        saveSettings();
        s_cpy(g_msg, TR("Kleines HUD: ", "Small HUD: ")); s_cat(g_msg, (g_lang ? g_hudPosEn : g_hudPosDe)[g_hudPos]);
        break;
    case M_KEYRESET: {
        static u32 asked;                      /* second click within 4 s */
        u32 now = GetTickCount() | 1;
        if (!asked || now - asked > 4000) { asked = now; s_cpy(g_msg, TR("Nochmal klicken = alle Tasten zuruecksetzen", "Click again = reset all keys")); break; }
        asked = 0;
        s_cpy(g_msg, TR("Alle Tasten auf Standard", "All keys back to default"));
        keysDefault(); keysSave();
        break;
    }
    case M_LANG:
        g_lang ^= 1;
        saveSettings();
        s_cpy(g_msg, g_lang ? "Language: English" : "Sprache: Deutsch");
        break;
    case M_PROF_SLOT: g_profSel = (g_profSel - 1 + dir + NPROF) % NPROF + 1; break;
    case M_PROF_SAVE:
        profFromCurrent(&g_prof[g_profSel]); profSaveFile();
        s_cpy(g_msg, TR("Profil ", "Profile ")); s_dec(t, (u32)g_profSel); s_cat(g_msg, t); s_cat(g_msg, TR(" gespeichert", " saved"));
        break;
    case M_PROF_LOAD:
        if (!g_prof[g_profSel].used) { s_cpy(g_msg, TR("Profil ist leer", "Profile is empty")); break; }
        profApply(g_profSel);
        s_cpy(g_msg, TR("Profil ", "Profile ")); s_dec(t, (u32)g_profSel); s_cat(g_msg, t); s_cat(g_msg, TR(" geladen", " loaded"));
        break;
    case M_PROF_LEVEL:
        if (!g_curLevel[0]) { s_cpy(g_msg, TR("Kein Level aktiv", "No level active")); break; }
        if (!g_prof[g_profSel].used) { s_cpy(g_msg, TR("Profil ist leer - erst speichern", "Profile is empty - save first")); break; }
        setLevelProfile(levelProfile() == g_profSel ? 0 : g_profSel);
        profSaveFile();
        { char k[40]; levelKey(k); s_cpy(g_msg, k); s_cat(g_msg, levelProfile() ? TR(": Profil verknuepft", ": profile linked") : TR(": keine Verknuepfung", ": no link")); }
        break;
    case M_PROF_START:
        if (!g_prof[g_profSel].used && g_profStart != g_profSel) { s_cpy(g_msg, TR("Profil ist leer - erst speichern", "Profile is empty - save first")); break; }
        g_profStart = g_profStart == g_profSel ? 0 : g_profSel;
        profSaveFile();
        s_cpy(g_msg, g_profStart ? TR("Wird beim Spielstart geladen", "Loaded at game start") : TR("Kein Start-Profil", "No start profile"));
        break;
    case M_PROF_DEL:
        g_prof[g_profSel].used = 0;
        if (g_profStart == g_profSel) g_profStart = 0;
        for (i = g_nlp - 1; i >= 0; i--) if (g_lpProf[i] == g_profSel) { g_nlp--; s_cpy(g_lpName[i], g_lpName[g_nlp]); g_lpProf[i] = g_lpProf[g_nlp]; }
        profSaveFile();
        s_cpy(g_msg, TR("Profil geloescht", "Profile deleted"));
        break;
    case M_FREEZE:  injectDebugKey(0x02); s_cpy(g_msg, TR("Alt+1: Gegner einfrieren", "Alt+1: freeze enemies")); break;
    case M_SKIN:    injectDebugKey(0x06); s_cpy(g_msg, TR("Alt+5: Skin wechseln", "Alt+5: change skin")); break;
    case M_KILLALL: injectDebugKey(0x07); s_cpy(g_msg, TR("Alt+6: Alle Gegner toeten", "Alt+6: kill all enemies")); break;
    case M_SUICIDE: injectDebugKey(0x09); s_cpy(g_msg, TR("Alt+8: Selbstmord", "Alt+8: suicide")); break;
    }
}

/* ================================================================ */
/* level start: same message the main menu uses (0x4A3695 -> StartGame 0x534360).
   StartGame ends the running game, broadcasts GS_MSG_INIT_GAME and loads the level
   at its normal start point. */
typedef void (__thiscall *PFN_PostMsg)(void* sys, void* target, u32 msg, void* data, u32 flags);
static u8 g_startMsg[0x10C];

static int levelMatches(const char* cur, const char* target) {
    const char* a = levelShort(cur);
    const char* b = target;
    while (*a && *b && *b != '.') {
        char x = *a, y = *b;
        if (x >= 'A' && x <= 'Z') x += 32;
        if (y >= 'A' && y <= 'Z') y += 32;
        if (x != y) return 0;
        a++; b++;
    }
    return (*b == 0 || *b == '.') && (*a == 0 || *a == '.');
}

static void snapInventory(u8* p) {
    int i;
    g_snap.hp = F(p, PLR_HEALTH_OFS); g_snap.armor = F(p, PLR_ARMOR_OFS); g_snap.gold = F(p, PLR_GOLD_OFS);
    for (i = 0; i < 3; i++) g_snap.pu[i] = *(int*)(p + PLR_POWERUP_OFS + 8 * i);
    for (i = 0; i < NUM_WEAPONS; i++) {
        u8* w = weapon(p, i);
        g_snap.wflags[i] = w ? *(u32*)(w + WPN_FLAGS_OFS) : 0;
        g_snap.wammo[i]  = w ? F(w, WPN_AMMO_OFS) : 0.0f;
        g_snap.wclip[i]  = w ? *(int*)(w + WPN_CLIP_OFS) : -1;
    }
}

static void restoreInventory(u8* p) {
    int i;
    F(p, PLR_HEALTH_OFS) = g_snap.hp; F(p, PLR_ARMOR_OFS) = g_snap.armor; F(p, PLR_GOLD_OFS) = g_snap.gold;
    for (i = 0; i < 3; i++) {
        int* st = (int*)(p + PLR_POWERUP_OFS + 8 * i);
        if (g_snap.pu[i] && *st == 0) { *st = 1; F(p, PLR_POWERUP_OFS + 8 * i + 4) = 0.0f; }
    }
    for (i = 0; i < NUM_WEAPONS; i++) {
        u8* w = weapon(p, i);
        if (!w) continue;
        if (g_snap.wflags[i] & WPN_FLAG_OWNED) *(u32*)(w + WPN_FLAGS_OFS) |= WPN_FLAG_OWNED;
        if (g_snap.wammo[i] > F(w, WPN_AMMO_OFS)) F(w, WPN_AMMO_OFS) = g_snap.wammo[i];
        if (g_snap.wclip[i] >= 0) *(int*)(w + WPN_CLIP_OFS) = g_snap.wclip[i];
    }
    *(u32*)(p + PLR_NETFLAGS_OFS) |= 0x40000 | 0x200000 | 0x3000000;
}

static void startLevel(int idx) {
    void* target;
    u8* p = player();
    int i;
    const char* path = g_levels[idx].path;
    if (IsBadReadPtr((void*)ADDR_GAME_P, 4) || !(target = *(void**)ADDR_GAME_P)) {
        s_cpy(g_msg, TR("Level starten: Spielobjekt nicht gefunden", "Start level: game object not found")); return;
    }
    if (!p) { s_cpy(g_msg, TR("Level starten nur im laufenden Spiel", "Start level only while in game")); return; }
    if (g_keepInv) {
        snapInventory(p);
        s_cpy(g_restoreTarget, levelShort(path));
        g_restorePending = 1;
        g_restoreCount = 0;
        g_restoreSawGap = 0;
        g_restoreOldPlayer = p;
        g_restoreStart = g_frame;
    } else g_restorePending = 0;
    memset(g_startMsg, 0, sizeof(g_startMsg));
    g_startMsg[1] = 0x40;
    *(unsigned short*)(g_startMsg + 2) = 0x10C;
    for (i = 0; path[i] && i < 0x103; i++) g_startMsg[4 + i] = (u8)path[i];
    {   /* mode: keep current game mode, 1 (singleplayer) as fallback like StartGame without data */
        int mode = 1;
        u8* ng;
        if (!IsBadReadPtr((void*)ADDR_NETGAME_P, 4) && (ng = *(u8**)ADDR_NETGAME_P) && !IsBadReadPtr(ng + 0x28, 4)) {
            int m = *(int*)(ng + 0x28);
            if (m >= 1 && m <= 4) mode = m;
        }
        *(int*)(g_startMsg + 0x108) = mode;
    }
    ((PFN_PostMsg)FN_POST_MESSAGE)((void*)ADDR_MSGSYS, target, GM_MSG_START_GAME, g_startMsg, 0);
    s_cpy(g_msg, TR("Starte Level ", "Starting level ")); s_cat(g_msg, g_levels[idx].name);
}

/* ================================================================ */
/* per-frame cheats                                                  */
static void applyCheats(void) {
    u8* p = player();
    int i;

    /* level change -> re-init fly */
    {
        static char last[128];
        readLevel(g_curLevel);
        if (!s_eq(last, g_curLevel)) {
            s_cpy(last, g_curLevel); g_flyInit = 0;
            if (isMpLevel()) { g_mpAutoPending = 1; g_mpAutoFrame = g_frame; g_mpSpawn = 1; }
        }
    }
    if (!p) { g_flyInit = 0; if (g_restorePending) g_restoreSawGap = 1; return; }
    {   /* profiles: level profile on every (re)load of a level, start profile once */
        static u8* lastP; static char lastLv[128]; static u32 pend;
        if (p != lastP || !s_eq(lastLv, g_curLevel)) { lastP = p; s_cpy(lastLv, g_curLevel); pend = g_frame + 30; }
        if (pend && g_frame >= pend) {
            int n = levelProfile();
            char t[8];
            pend = 0;
            if (n && g_prof[n].used) { profApply(n); s_cpy(g_msg, TR("Level-Profil ", "Level profile ")); s_dec(t, (u32)n); s_cat(g_msg, t); s_cat(g_msg, TR(" geladen", " loaded")); }
            else if (!g_profStartDone && g_profStart && g_prof[g_profStart].used) { profApply(g_profStart); s_cpy(g_msg, TR("Start-Profil ", "Start profile ")); s_dec(t, (u32)g_profStart); s_cat(g_msg, t); s_cat(g_msg, TR(" geladen", " loaded")); }
            g_profStartDone = 1;
        }
    }
    if (g_mpAutoPending && g_frame - g_mpAutoFrame > 30) { g_mpAutoPending = 0; g_mpCount = 0; mpTeleport(1); }

    /* carry inventory over after a fresh level start:
       1) wait until the old player is gone / replaced (new game was built),
       2) in the target level count ~45 frames, restore, and restore again ~60 frames later
          (the game may hand out its default loadout late) */
    if (g_restorePending) {
        if (p != g_restoreOldPlayer) g_restoreSawGap = 1;
        if (g_frame - g_restoreStart > 60 * 120) g_restorePending = 0;                 /* give up */
        else if (g_restoreSawGap || g_frame - g_restoreStart > 300) {
            if (levelMatches(g_curLevel, g_restoreTarget)) {
                g_restoreCount++;
                if (g_restoreCount == 45) { restoreInventory(p); s_cpy(g_msg, TR("Inventar uebernommen", "Inventory carried over")); }
                if (g_restoreCount == 105) { restoreInventory(p); g_restorePending = 0; }
            } else g_restoreCount = 0;
        }
    }

    if (g_infPowerups) {
        for (i = 0; i < 3; i++) {
            int* st = (int*)(p + PLR_POWERUP_OFS + 8 * i);
            if (*st == 0) { *st = 1; F(p, PLR_POWERUP_OFS + 8 * i + 4) = 0.0f; }
            else if (*st == 2) F(p, PLR_POWERUP_OFS + 8 * i + 4) = POWERUP_TIME;
        }
    }
    if (g_infAmmo) {
        for (i = 0; i < NUM_WEAPONS; i++) {
            u8* w = weapon(p, i);
            int cm, c;
            if (!w) continue;
            if (F(w, WPN_MAXAMMO_OFS) > 0.0f && F(w, WPN_AMMO_OFS) < F(w, WPN_MAXAMMO_OFS))
                F(w, WPN_AMMO_OFS) = F(w, WPN_MAXAMMO_OFS);
            cm = *(int*)(w + WPN_CLIPMAX_OFS); c = *(int*)(w + WPN_CLIP_OFS);
            if (cm > 0 && cm < 10000 && c >= 0 && c < cm) *(int*)(w + WPN_CLIP_OFS) = cm;
        }
    }

    /* super jump: boost the frame where vertical velocity starts rising from rest */
    {
        float vy = F(p, PLR_VEL_OFS + 4);
        if (g_jumpH > 1.01f && !g_fly && g_lastVy <= 0.5f && vy > 3.0f) {
            vy *= f_sqrt(g_jumpH);          /* height ~ vy^2 */
            F(p, PLR_VEL_OFS + 4) = vy;
        }
        g_lastVy = vy;
    }

    /* fly / noclip: we own the position; game movement is scaled to ~0. Nothing moves in the pause and in the photo mode (WASD) */
    if (g_fly) {
        float* m = nodeMatrix(p);
        float dt = *(float*)ADDR_FRAME_DT, spd, mv[3] = { 0, 0, 0 };
        if (m && !g_photo && !gamePaused()) {
            if (!g_flyInit) { g_flyPos[0] = m[12]; g_flyPos[1] = m[13]; g_flyPos[2] = m[14]; g_flyInit = 1; }
            if (!(dt > 0.0f && dt < 0.5f)) dt = 1.0f / 60.0f;
            spd = 12.0f * g_speed * (keyDown(0x10) ? 3.0f : 1.0f) * dt;
            if (g_timePatched > 0) spd /= g_timeMul;        /* fly in real time, also in slow motion */
            if (gameHasFocus() && !g_mouseMenu) {
                if (keyDown('W')) for (i = 0; i < 3; i++) mv[i] += m[8 + i];
                if (keyDown('S')) for (i = 0; i < 3; i++) mv[i] -= m[8 + i];
                if (keyDown('D')) for (i = 0; i < 3; i++) mv[i] -= m[0 + i];
                if (keyDown('A')) for (i = 0; i < 3; i++) mv[i] += m[0 + i];
                if (keyDown(0x20)) mv[1] += 1.0f;
                if (keyDown('C'))  mv[1] -= 1.0f;
            }
            for (i = 0; i < 3; i++) g_flyPos[i] += mv[i] * spd;
            setPlayerPos(p, g_flyPos);
            for (i = 0; i < 3; i++) F(p, PLR_VEL_OFS + 4 * i) = 0.0f;
            F(p, PLR_FALL_OFS) = 0.0f;
        }
    } else g_flyInit = 0;
}

/* menu line actions: 0..M_COUNT-1 items, ACT_* special */
#define ACT_NONE    -1
#define ACT_BACK    1001
#define ACT_CAT     1100      /* + category */
#define ACT_CHAPTER 2000      /* + chapter */
#define ACT_LOAD    3000      /* + level index */
#define ACT_SPAWN   4000      /* + spawn type */
#define ACT_ITEM    5000      /* + item type */
#define ACT_KEY     6000      /* + function (g_bind id) */
#define MAXL 64
enum { PN_FULL, PN_SIDE, PN_PAGE };                 /* whole width (title, status, message; compact HUD) / categories / page */
typedef struct {
    int   act, row, y, x0, x1;                      /* y, x0, x1 = click area on the surface */
    u8    pane, head, sl;                           /* head: section heading, sl: slider bar */
    u32   col, vcol, kcol;
    float frac;
    char  txt[128], val[64], key[64];               /* name, value column, right-aligned column */
} MLine;
static MLine g_ln[MAXL + 1];                        /* last one = scratch when full */
static int g_nl, g_nLinesDrawn;
static int g_rowH = 16;
static int g_barX0, g_barX1, g_dragAct = -1;
static int g_selX, g_selY;    /* cursor position at the last selection by mouse */
static u8  g_navHide[256];    /* DirectInput codes the game does not get while the menu is open */
static int g_lmbDown;      /* defined with the DirectInput hook */
static int g_xfTrace;      /* F4: log the transform sequence of the next frames */

static int hitLine(void) {
    int i;
    for (i = 0; i < g_nLinesDrawn; i++)
        if (g_ln[i].act != ACT_NONE && g_curX >= g_ln[i].x0 && g_curX < g_ln[i].x1 && g_curY >= g_ln[i].y && g_curY < g_ln[i].y + g_rowH) return i;
    return -1;
}

static void sliderFromCursor(int id) {
    SliderDef d;
    float f;
    if (g_barX1 <= g_barX0 || !sliderDef(id, &d) || !d.v) return;
    f = (float)(g_curX - g_barX0) / (float)(g_barX1 - g_barX0);
    if (f < 0) f = 0;
    if (f > 1) f = 1;
    sliderSet(id, d.mn + f * (d.mx - d.mn));
}

static void doAction(int act, int dir) {
    if (act >= 0 && act < M_COUNT) doItem(act, dir);
    else if (act == ACT_BACK) menuBack();
    else if (act >= ACT_KEY) { if (dir < 0) bindClear(act - ACT_KEY); else captureStart(act - ACT_KEY); }
    else if (act >= ACT_ITEM) { g_itemIdx = act - ACT_ITEM; g_pendingItem = g_itemIdx + 1; }
    else if (act >= ACT_SPAWN) { g_spawnIdx = act - ACT_SPAWN; g_pendingSpawn = g_spawnIdx + 1; }
    else if (act >= ACT_LOAD) g_pendingLevel = act - ACT_LOAD;
    else if (act >= ACT_CHAPTER) { g_menuChapter = act - ACT_CHAPTER; goPage(PG_LEVELS); }
    else if (act >= ACT_CAT && act < ACT_CAT + NCAT) goPage(act - ACT_CAT);
}
/* lines with a value: left/right (mouse: left/right click) step through it */
static int actIsValue(int act) {
    return act >= 0 && act < M_COUNT && (g_items[act].type == T_SLIDER || g_items[act].type == T_CYCLE || act == M_MPSPAWN);
}

static void menuOpen(int on) {
    int i;
    g_mouseMenu = on;
    g_dragAct = -1;
    if (!on && g_setDirty) saveSettings();
    if (on) {
        g_curX = g_selX = g_surfW / 2; g_curY = g_selY = g_surfH / 2;
        for (i = 0; i < NNAV; i++) keyPressed(g_navVk[i]);           /* keys already held do not count */
        goPage(g_menuPage);
    }
    s_cpy(g_msg, on ? TR("Menue AN: Maus gehoert dem Menue, Rechtsklick = zurueck", "Menu ON: the mouse controls the menu, right click = back") : TR("Menue AUS", "Menu OFF"));
}

static void selStep(int d) {
    int i, n = 0, cur = -1, ix[MAXL];
    for (i = 0; i < g_nLinesDrawn; i++) if (g_ln[i].pane == PN_PAGE && g_ln[i].act != ACT_NONE) { if (g_ln[i].act == g_sel) cur = n; ix[n++] = i; }
    if (!n) return;
    cur = cur < 0 ? 0 : (cur + d + n) % n;
    setSel(g_ln[ix[cur]].act);
}

static void navKey(int vk) {
    int a = g_sel, item = a >= 0 && a < M_COUNT, d = vk == 0x25 ? -1 : 1;
    switch (vk) {
    case 0x26: selStep(-1); break;
    case 0x28: selStep(1); break;
    case 0x25: case 0x27:
        if (actIsValue(a)) doItem(a, d);
        else if (item && g_items[a].type == T_TOGGLE) { if (!itemState(a) == (d > 0)) doItem(a, 1); }
        else if (d < 0) menuBack();
        else if ((item && g_items[a].type == T_PAGE) || (a >= ACT_CHAPTER && a < ACT_LOAD)) doAction(a, 1);
        break;
    case 0x0D:
        if (item && g_items[a].type == T_SLIDER) sliderPreset(a); else doAction(a, 1);
        break;
    case 0x1B:
        g_kbHold = vk; g_kbHoldEnd = g_frame + 3;                /* the game must not see this Esc */
        menuOpen(0);
        break;
    }
}
/* fixed menu keys; arrows repeat while held */
static void navTick(void) {
    static int held;
    static u32 next;
    int i;
    u32 now = GetTickCount();
    if (!g_mouseMenu) { held = 0; return; }
    for (i = 0; i < NNAV && g_mouseMenu; i++) if (keyPressed(g_navVk[i])) {
        navKey(g_navVk[i]);
        held = i < 4 ? g_navVk[i] : 0; next = now + 400;
        if (g_capId >= 0) held = 0;
    }
    if (held && !keyDown(held)) held = 0;
    if (held && g_mouseMenu && (int)(now - next) >= 0) { navKey(held); next = now + 70; }
}
static void navHideUpdate(void) {
    int i, sc;
    for (i = 0; i < 256; i++) g_navHide[i] = 0;
    for (i = 0; i < NNAV; i++) g_navHide[keyScan(g_navVk[i]) & 0xFF] = 1;
    g_navHide[0x9C] = 1;                                         /* Enter on the number pad */
    for (i = KB_CATPREV; i <= KB_BACK; i++) if ((sc = keyScan(g_bkey[i] & 0xFF)) > 0 && sc < 0x100) g_navHide[sc] = 1;
    g_navHide[0] = 0;
}

static void bindFire(int id) {
    if (id == KB_DUMP) { doDump(); g_xfTrace = 4; logEv("Dump: Transform-Folge der naechsten 4 Bilder", NOVAL); }
    else if (id == KB_MENU) menuOpen(!g_mouseMenu);
    else if (id == KB_CATPREV || id == KB_CATNEXT) { if (g_mouseMenu) menuCat(id == KB_CATNEXT ? 1 : -1); }
    else if (id == KB_BACK) { if (g_mouseMenu) menuBack(); }
    else if (g_items[id].type == T_SLIDER) {
        char v[32];
        sliderPreset(id);
        itemValue(id, v);
        s_cpy(g_msg, itemLabel(id)); s_cat(g_msg, " "); s_cat(g_msg, v);
    } else {
        doItem(id, 1);
        if (id == M_PROF_SLOT) { char v[48]; itemValue(id, v); s_cpy(g_msg, TR("Profil ", "Profile ")); s_cat(g_msg, v); }
    }
}
/* A key without modifier also works while Shift/Ctrl are held (run, crouch), unless that combination has its own function. */
static void hotkeyTick(void) {
    static u8 st[256];                       /* 0 = not asked yet, 1 = no, 2 = just pressed */
    int i, j, mods = (keyDown(0x10) ? KM_SHIFT : 0) | (keyDown(0x11) ? KM_CTRL : 0);
    for (i = 0; i < 256; i++) st[i] = 0;
    for (i = 0; i < NBIND; i++) { int vk = g_bkey[g_bind[i].id] & 0xFF; if (vk && !st[vk]) st[vk] = keyPressed(vk) ? 2 : 1; }
    for (i = 0; i < NBIND; i++) {
        int code = g_bkey[g_bind[i].id], vk = code & 0xFF;
        if (!vk || st[vk] != 2) continue;
        if (code & KM_ANY) { if ((code & KM_ANY) != mods) continue; }
        else if (mods) {
            for (j = 0; j < NBIND; j++) if (g_bkey[g_bind[j].id] == (vk | mods)) break;
            if (j < NBIND) continue;
        }
        bindFire(g_bind[i].id);
    }
}

/* ---- photo mode of the graphics mod ----
   dsound.dll next to WillRock.exe exports wrgfx_photo (graphics mod v0.34 and newer): 1 = the photo mode runs. It pauses the game, moves
   a free camera with the keys and takes pictures, so the trainer closes its menu, draws nothing and leaves the keys alone meanwhile.
   Looked up once at the first frame; without that function nothing changes. */
typedef int (__cdecl *PFN_Photo)(void);
static PFN_Photo g_photoFn;
static int       g_photoAsked;
static void photoFind(void) {
    char path[300], *q, *name = NULL;
    void* h;
    u32 n = GetModuleFileNameA(NULL, path, 280);                 /* full path: the dsound.dll of Windows is loaded as well */
    g_photoAsked = 1;
    if (!n || n >= 280) return;
    for (q = path; *q; q++) if (*q == '\\') name = q + 1;
    if (!name) return;
    s_cpy(name, "dsound.dll");
    h = GetModuleHandleA(path);
    if (h) g_photoFn = (PFN_Photo)GetProcAddress(h, "wrgfx_photo");
    if (g_photoFn) logEv("Fotomodus des Grafikmods gefunden", NOVAL);
}
static void photoTick(void) {                                    /* every frame */
    static u32 end;
    int on, vk;
    if (!g_photoAsked) photoFind();
    on = g_photoFn && g_photoFn();
    if (on && !g_photo) { if (g_mouseMenu) menuOpen(0); g_capId = -1; }
    if (!on && g_photo) end = g_frame + 3;
    g_photo = on;
    if (g_frame < end) for (vk = 4; vk <= 0xE2; vk++) keyPressed(vk);        /* keys still held do not count; the mouse buttons come back a frame later */
}

static void frameTick(void) {
    static double lastT;
    double now;
    g_frame++;
    mouseKeysTick();
    timeTick();
    photoTick();
    if (g_qpcFreq == 0) {
        u32 li[2];
        QueryPerformanceFrequency(li);
        g_qpcFreq = (double)li[1] * 4294967296.0 + (double)li[0];
    }
    now = qpcNow();
    if (lastT != 0 && (now - lastT) / g_qpcFreq > 0.4 && g_restorePending) g_restoreSawGap = 1;   /* loading pause */
    lastT = now;
    {   /* FPS counter over 0.5 s windows */
        static double winT; static int winN;
        winN++;
        if (winT == 0) winT = now;
        if ((now - winT) / g_qpcFreq >= 0.5) { g_fpsShown = (int)((double)winN * g_qpcFreq / (now - winT) + 0.5); winN = 0; winT = now; }
    }
    if (!g_cfgLoaded) {
        g_cfgLoaded = 1;
        if (fileRead("wrt_settings.cfg", g_fileBuf, sizeof(g_fileBuf)) > 0) {
            const char* q = g_fileBuf;
            if (s_has(g_fileBuf, "lang en")) { g_lang = 1; s_cpy(g_msg, "Trainer loaded"); }
            while (*q) {
                char k[16], v[16];
                const char* r = readTok(q, k, 16);
                if (s_eq(k, "hudpos")) { readTok(r, v, 16); g_hudPos = (int)parseF(v); if (g_hudPos < 0 || g_hudPos >= NHUDPOS) g_hudPos = 0; }
                if (s_eq(k, "menusize")) { int n, z; readTok(r, v, 16); z = (int)parseF(v); for (n = 0; n < NMENUSIZE; n++) if (g_menuSizes[n] == z) g_menuSize = n; }
                readSetting(k, r);
                q = nextLine(q);
            }
            g_setDirty = 0;
        }
        profLoadFile(); boxLoadFile(); keysLoad(); posLoadFile();
    }
    applyCheats();
    if (g_diffWish >= 0) diffTick();
    if (g_hudStats && g_showHud) speedTick();

    if (g_kbHold) { if (keyDown(g_kbHold)) g_kbHoldEnd = g_frame + 3; else if (g_frame > g_kbHoldEnd) g_kbHold = 0; }

    /* mouse clicks from the DInput hook */
    if (g_capId >= 0 && (g_clickL || g_clickR)) {
        captureCancel(); g_clickR = 0;
        s_cpy(g_msg, TR("Abgebrochen (linke/rechte Maustaste geht hier nicht)", "Cancelled (left/right mouse button cannot be used)"));
    }
    if (g_mouseMenu && (g_clickL || g_clickR)) {
        int r = hitLine();
        if (r >= 0) {
            int act = g_ln[r].act;
            if (g_ln[r].pane == PN_PAGE) setSel(act);
            if (act >= 0 && act < M_COUNT && g_items[act].type == T_SLIDER && g_clickL && g_curX >= g_barX0 - 6 && g_curX <= g_barX1 + 6) {
                g_dragAct = act; sliderFromCursor(act);           /* click / drag on the bar */
            } else if (g_clickR && !actIsValue(act) && act < ACT_KEY) menuBack();
            else doAction(act, g_clickR ? -1 : 1);
        } else if (g_clickR) menuBack();
    }
    g_clickL = g_clickR = 0;
    if (g_dragAct >= 0) { if (g_mouseMenu && g_lmbDown) sliderFromCursor(g_dragAct); else g_dragAct = -1; }
    settingsTick(g_dragAct >= 0);
    if (g_pendingLevel >= 0) { startLevel(g_pendingLevel); g_pendingLevel = -1; }
    if (g_pendingSpawn) {
        int idx = g_pendingSpawn - 1, n = (int)(g_spawnN + 0.5f), k;
        float sp = g_spawnTypes[idx].dist >= 8 ? 6.0f : 2.0f;
        g_pendingSpawn = 0;
        for (k = 0; k < n; k++) spawnEnemy(&g_spawnTypes[idx], ((float)k - (float)(n - 1) * 0.5f) * sp);
        if (n > 1) { char t[8]; s_cat(g_msg, " x"); s_dec(t, (u32)n); s_cat(g_msg, t); }
    }
    if (g_pendingItem) {
        int idx = g_pendingItem - 1, n = (int)(g_itemN + 0.5f), k;
        g_pendingItem = 0;
        for (k = 0; k < n; k++) spawnItem(idx, ((float)k - (float)(n - 1) * 0.5f) * 1.0f);
        if (n > 1) { char t[8]; s_cat(g_msg, " x"); s_dec(t, (u32)n); s_cat(g_msg, t); }
    }
    waveTick();

    if (g_photo || !gameHasFocus()) return;
    if (!captureTick()) { navTick(); hotkeyTick(); }
    if (g_mouseMenu) navHideUpdate();
}

/* ================================================================ */
/* DirectInput hook                                                  */
static PFN_DICreateW     o_DICreateW;
static PFN_DIGetState    o_GetState;
static PFN_DIGetData     o_GetData;
static PFN_DIGetCaps     o_GetCaps;
static PFN_DISetFormat   o_SetFormat;
static void*             g_devPtr[8];
static int               g_devType[8];   /* 2 mouse, 3 keyboard, 0 other */
static int               g_nDev;

static const u32 GUID_SysMouse[4]    = { 0x6F1D2B60, 0x11CFD5A0, 0x4544C7BF /* BF C7 44 45 */, 0x00005453 };
static const u32 GUID_SysKeyboard[4] = { 0x6F1D2B61, 0x11CFD5A0, 0x4544C7BF, 0x00005453 };

static int devType(void* dev) {
    int i;
    u32 caps[11];
    for (i = 0; i < g_nDev; i++) if (g_devPtr[i] == dev) return g_devType[i];
    for (i = 0; i < 11; i++) caps[i] = 0;
    caps[0] = 44;
    i = 0;
    if (o_GetCaps && o_GetCaps(dev, caps) == 0) i = (int)(caps[2] & 0xFF);
    if (g_nDev < 8) { g_devPtr[g_nDev] = dev; g_devType[g_nDev] = i; g_nDev++; }
    return i;
}

static void cursorMove(int dx, int dy) {
    g_curX += dx; g_curY += dy;
    if (g_curX < 0) g_curX = 0;
    if (g_curY < 0) g_curY = 0;
    if (g_curX > g_surfW - 1) g_curX = g_surfW - 1;
    if (g_curY > g_surfH - 1) g_curY = g_surfH - 1;
}

static u8 g_mbPrev[2];
static int g_lmbDown;      /* game's left mouse button as seen through DirectInput */
static void* g_msDev;      /* the game's mouse */
static void* g_ms8;        /* ... if it accepted the format with 8 buttons */

/* The game asks for a mouse with 4 buttons (DIMOUSESTATE, 16 bytes, 0x60AFE0); button 5 would never arrive. It gets the
   same format with 8 buttons (20 bytes, same offsets); h_GetState still hands out the 16 bytes the game expects. */
static HRESULT WINAPI h_SetFormat(void* This, const u32* f) {
    static u32 fmt[6], obj[11][4];
    if (This == g_ms8) g_ms8 = NULL;
    if (f && f[0] == 24 && f[1] == 16 && f[3] == 16 && f[4] == 7 && f[5]) {
        HRESULT hr;
        int i;
        memcpy(obj, (const void*)f[5], 7 * 16);
        for (i = 7; i < 11; i++) { obj[i][0] = 0; obj[i][1] = (u32)i + 9; obj[i][2] = 0x80FFFF0C /*optional button*/; obj[i][3] = 0; }
        memcpy(fmt, f, 24);
        fmt[3] = 20; fmt[4] = 11; fmt[5] = (u32)obj;
        hr = o_SetFormat(This, fmt);
        if (hr == 0) { g_ms8 = This; logEv("Maus: Format mit 8 Tasten", NOVAL); return hr; }
        logEv("Maus: 8 Tasten abgelehnt", (u32)hr);
    }
    return o_SetFormat(This, f);
}

static HRESULT WINAPI h_GetState(void* This, u32 cb, void* data) {
    u32 raw[5];
    int t, i, wide = This == g_ms8 && cb == 16 && data;
    HRESULT hr = o_GetState(This, wide ? 20 : cb, wide ? raw : data);
    if (hr != 0 && This == g_msDev) for (i = 0; i < 3; i++) g_msBtn[i] = 0;      /* mouse lost (Alt+Tab): no button stays down */
    if (hr != 0 || !data) return hr;
    if (wide) memcpy(data, raw, 16);
    t = devType(This);
    if (t == 2 && cb >= 16) {
        const u8* b = wide ? (const u8*)raw : (const u8*)data;
        g_lmbDown = (b[12] & 0x80) != 0;
        g_msDev = This; g_msSeen = wide || cb >= 20 ? 3 : 2;
        for (i = 0; i < g_msSeen; i++) g_msBtn[i] = (b[14 + i] & 0x80) != 0;
    }
    if (t == 3 && kbBlocked()) memset(data, 0, cb);          /* a trainer key is being chosen */
    else if (t == 3 && g_mouseMenu && cb >= 256) { int i; for (i = 0; i < 256; i++) if (g_navHide[i]) ((u8*)data)[i] = 0; }     /* menu keys */
    if (t == 2 && g_mouseMenu && cb >= 16) {
        int* ms = (int*)data;
        u8* b = (u8*)data + 12;
        cursorMove(ms[0], ms[1]);
        if ((b[0] & 0x80) && !g_mbPrev[0]) g_clickL = 1;
        if ((b[1] & 0x80) && !g_mbPrev[1]) g_clickR = 1;
        g_mbPrev[0] = b[0] & 0x80; g_mbPrev[1] = b[1] & 0x80;
        memset(data, 0, cb);
    } else if (t == 3 && g_injKey && cb >= 256) {
        if (g_frame - g_injStart < INJ_FRAMES) {
            ((u8*)data)[DIK_LALT] = 0x80;
            ((u8*)data)[g_injKey] = 0x80;
        } else g_injKey = 0;
    }
    return hr;
}

static HRESULT WINAPI h_GetData(void* This, u32 cbObj, void* rg, u32* inout, u32 flags) {
    u32 cap = inout ? *inout : 0, n, i;
    HRESULT hr = o_GetData(This, cbObj, rg, inout, flags);
    int t;
    if ((hr != 0 && hr != 1 /*DI_BUFFEROVERFLOW*/) || !inout) return hr;
    t = devType(This);
    n = *inout;
    if (t == 2 && rg && cbObj >= 16 && !(flags & 1)) {
        for (i = 0; i < n; i++) {
            u32* r = (u32*)((u8*)rg + i * cbObj);
            if (r[0] == 12) g_lmbDown = (r[1] & 0x80) != 0;
            if (r[0] >= 14 && r[0] <= 16) {                      /* buttons 3-5, also clicks shorter than a frame */
                g_msBtn[r[0] - 14] = (r[1] & 0x80) != 0;
                if (r[1] & 0x80) g_msHit[r[0] - 14] = 1;
            }
        }
    }
    if (t == 3 && (kbBlocked() || g_mouseMenu) && rg && cbObj >= 16) {        /* key being chosen: only releases pass; open menu: no menu keys */
        u32 k = 0;
        for (i = 0; i < n; i++) {
            u8* r = (u8*)rg + i * cbObj;
            if ((((u32*)r)[1] & 0x80) && (kbBlocked() || g_navHide[((u32*)r)[0] & 0xFF])) continue;
            if (k != i) memcpy((u8*)rg + k * cbObj, r, cbObj);
            k++;
        }
        *inout = n = k;
    }
    if (t == 2 && g_mouseMenu) {
        if (rg && cbObj >= 16) {
            for (i = 0; i < n; i++) {
                u32* r = (u32*)((u8*)rg + i * cbObj);
                switch (r[0]) {                      /* dwOfs */
                case 0:  cursorMove((int)r[1], 0); break;
                case 4:  cursorMove(0, (int)r[1]); break;
                case 12: if (r[1] & 0x80) g_clickL = 1; break;
                case 13: if (r[1] & 0x80) g_clickR = 1; break;
                }
            }
        }
        *inout = 0;                                  /* game sees no mouse input */
    } else if (t == 3 && g_injKey && rg && cbObj >= 16 && !(flags & 1 /*DIGDD_PEEK*/)) {
        int down = -1;
        if (!g_injDownSent) { down = 1; g_injDownSent = 1; }
        else if (!g_injUpSent && g_frame - g_injStart >= INJ_FRAMES) { down = 0; g_injUpSent = 1; }
        if (down >= 0 && n + 2 <= cap) {
            u8 keys[2]; int k;
            keys[0] = DIK_LALT; keys[1] = g_injKey;
            for (k = 0; k < 2; k++) {
                u32* r = (u32*)((u8*)rg + n * cbObj);
                u8 key = down ? keys[k] : keys[1 - k];
                memset(r, 0, cbObj);
                r[0] = key; r[1] = down ? 0x80 : 0; r[2] = GetTickCount(); r[3] = 0;
                n++;
            }
            *inout = n;
        }
        if (g_injUpSent) g_injKey = 0;
    }
    return hr;
}

static void patchSlot(void** vt, int idx, void* fn, void** orig) {
    u32 old;
    if (vt[idx] == fn) return;               /* already hooked (shared vtable) */
    VirtualProtect(&vt[idx], 4, 0x40 /*PAGE_EXECUTE_READWRITE*/, &old);
    *orig = vt[idx];
    vt[idx] = fn;
    VirtualProtect(&vt[idx], 4, old, &old);
}

static void hookDeviceVtable(void* di, const u32* guid) {
    void* dev = NULL;
    void** vt;
    if (((PFN_DICreateDevice)(*(void***)di)[3])(di, guid, &dev, NULL) != 0 || !dev) return;
    vt = *(void***)dev;
    if (vt[9] != (void*)h_GetState) {
        if (!o_GetState) {
            o_GetCaps = (PFN_DIGetCaps)vt[3];
            patchSlot(vt, 9,  (void*)h_GetState, (void**)&o_GetState);
            patchSlot(vt, 10, (void*)h_GetData,  (void**)&o_GetData);
            patchSlot(vt, 11, (void*)h_SetFormat, (void**)&o_SetFormat);
        }
    }
    ((PFN_Release)(*(void***)dev)[2])(dev);
}

static HRESULT WINAPI h_DICreateW(void* inst, u32 ver, void** out, void* outer) {
    HRESULT hr = o_DICreateW(inst, ver, out, outer);
    if (hr == 0 && out && *out) {
        hookDeviceVtable(*out, GUID_SysMouse);
        hookDeviceVtable(*out, GUID_SysKeyboard);
    }
    return hr;
}

static void hookDInputIAT(void) {
    void** slot = (void**)ADDR_IAT_DINPUT;
    void* dinput = GetModuleHandleA("dinput.dll");
    void* real;
    u32 old;
    if (!dinput || IsBadReadPtr(slot, 4)) return;
    real = GetProcAddress(dinput, "DirectInputCreateW");
    if (!real || *slot != real) return;           /* only patch if it is what we expect */
    o_DICreateW = (PFN_DICreateW)real;
    VirtualProtect(slot, 4, 0x04 /*PAGE_READWRITE*/, &old);
    *slot = (void*)h_DICreateW;
    VirtualProtect(slot, 4, old, &old);
}

static void drawLine(void* dc, int x, int y, const char* s, u32 color) {
    SetTextColor(dc, 0x000000);
    TextOutA(dc, x + 1, y + 1, s, s_len(s));
    SetTextColor(dc, color);
    TextOutA(dc, x, y, s, s_len(s));
}

/* ================================================================ */
/* Direct3D7: capture view/projection for ESP + aimbot               */
typedef HRESULT (WINAPI *PFN_QI)(void*, const u32*, void**);
typedef HRESULT (WINAPI *PFN_D3DCreateDevice)(void*, const void*, void*, void**);
typedef HRESULT (WINAPI *PFN_SetTransform)(void*, u32, const float*);
typedef HRESULT (WINAPI *PFN_SetRenderState)(void*, u32, u32);
static PFN_SetRenderState  o_SetRenderState;
static u32 g_zEnable = 1;                 /* D3DRENDERSTATE_ZENABLE: 1 z-buffer, 2 w-buffer */
typedef HRESULT (WINAPI *PFN_Lock)(void*, void*, void*, u32, void*);
typedef HRESULT (WINAPI *PFN_Unlock)(void*, void*);
static PFN_QI              o_DDQueryInterface;
static PFN_D3DCreateDevice o_D3DCreateDevice;
static PFN_SetTransform    o_SetTransform;
static const u32 IID_IDirect3D7[4] = { 0xF5049E77, 0x11D24861, 0xA00007A4, 0xA82906C9 };

#define MAXVIEWS 12
static float g_projCur[16];
static float g_views[MAXVIEWS][16], g_projs[MAXVIEWS][16];
static int   g_viewWantsProj;         /* last VIEW still waits for its PROJECTION */
#define MAXPROJ 16
static float g_projList[MAXPROJ][16]; /* every PROJECTION of this frame */
static int   g_nProj;
static int   g_nViews, g_nViewsLast;
static float g_view[16], g_proj[16], g_cam[3], g_corr[3];
static int   g_haveCam, g_camIdx;
static float g_camDist;

/* ---- x87 math (no CRT) ---- */
static float f_sin(float x) { float r; __asm__("fsin" : "=t"(r) : "0"(x)); return r; }
static float f_cos(float x) { float r; __asm__("fcos" : "=t"(r) : "0"(x)); return r; }
static float f_atan2(float y, float x) { float r; __asm__("fpatan" : "=t"(r) : "0"(x), "u"(y) : "st(1)"); return r; }
static float f_sqrt(float x) { float r; if (x <= 0) return 0; __asm__("fsqrt" : "=t"(r) : "0"(x)); return r; }
#define PI_F 3.14159265f

static int isIdentity(const float* m) {
    int i;
    for (i = 0; i < 16; i++) {
        float e = (i % 5 == 0) ? 1.0f : 0.0f, d = m[i] - e;
        if (d > 0.0001f || d < -0.0001f) return 0;
    }
    return 1;
}

static void* g_liveDev;             /* most recently created D3D device (the only one we draw with) */
static void* g_devFrame;            /* D3D device that rendered this frame */
static HRESULT WINAPI h_SetTransform(void* dev, u32 state, const float* m) {
    int i;
    if (!g_liveDev || dev == g_liveDev) g_devFrame = dev;
    if (m && !IsBadReadPtr(m, 64)) {
        if (g_xfTrace) {
            char t[96], h[16];
            s_cpy(t, state == 3 ? "  PROJ P0 " : state == 2 ? "  VIEW cam " : "  XF ");
            if (state == 3) { s_flt2(h, m[0]); s_cat(t, h); s_cat(t, " P5 "); s_flt2(h, m[5]); s_cat(t, h); }
            else if (state == 2) { float c[3]; int j;
                for (j = 0; j < 3; j++) c[j] = -(m[12] * m[j * 4 + 0] + m[13] * m[j * 4 + 1] + m[14] * m[j * 4 + 2]);
                for (j = 0; j < 3; j++) { s_flt(h, c[j]); s_cat(t, h); s_cat(t, " "); } }
            logEv(t, state);
        }
        if (state == 3) {                                                    /* PROJECTION */
            for (i = 0; i < 16; i++) g_projCur[i] = m[i];
            if (g_nProj < MAXPROJ) { for (i = 0; i < 16; i++) g_projList[g_nProj][i] = m[i]; g_nProj++; }
            /* the game sets VIEW first, then the PROJECTION of the same camera (0x4BF7BB / 0x4BF7D7) */
            if (g_viewWantsProj && g_nViews > 0) { for (i = 0; i < 16; i++) g_projs[g_nViews - 1][i] = m[i]; g_viewWantsProj = 0; }
        } else if (state == 2) {                                             /* VIEW */
            g_viewWantsProj = 0;
            if (g_nViews < MAXVIEWS && !isIdentity(m)) {
                for (i = 0; i < 16; i++) { g_views[g_nViews][i] = m[i]; g_projs[g_nViews][i] = g_projCur[i]; }
                g_nViews++;
                g_viewWantsProj = 1;
            }
        }
    }
    return o_SetTransform(dev, state, m);
}

static HRESULT WINAPI h_SetRenderState(void* dev, u32 state, u32 val) {
    if (state == 7 /*D3DRENDERSTATE_ZENABLE*/ && val) g_zEnable = val;
    return o_SetRenderState(dev, state, val);
}

static void* g_fontTex; static void* g_fontDD; static int g_fontFail;
static int   g_trace;               /* log the next present calls step by step (after a device rebuild) */
static HRESULT WINAPI h_D3DCreateDevice(void* d3d, const void* clsid, void* surf, void** out) {
    HRESULT hr = o_D3DCreateDevice(d3d, clsid, surf, out);
    logEv("D3D CreateDevice hr", (u32)hr);
    if (hr == 0 && out && *out) {            /* every device: d3dim700 may have been reloaded */
        void** vt = *(void***)*out;
        patchSlot(vt, 11, (void*)h_SetTransform,   (void**)&o_SetTransform);
        patchSlot(vt, 20, (void*)h_SetRenderState, (void**)&o_SetRenderState);
        g_nViews = 0; g_nProj = 0; g_haveCam = 0;
        /* new device (game rebuilds its video after alt-tab): the font texture is a plain video-memory
           DirectDraw surface (not D3D-managed), it stays valid; if it was lost, buildFont recreates it */
        g_trace = 3;
        /* the device that rendered the last frame before alt-tab is destroyed now; that frame was never
           presented, so g_devFrame still pointed at it -> BeginScene on a dead device (crash in d3dim) */
        g_devFrame = NULL;
        g_liveDev = *out;
        logEv("  neues Device", (u32)*out);
    }
    return hr;
}

static HRESULT WINAPI h_DDQueryInterface(void* dd, const u32* iid, void** out) {
    HRESULT hr = o_DDQueryInterface(dd, iid, out);
    if (hr == 0 && out && *out && iid &&
        iid[0] == IID_IDirect3D7[0] && iid[1] == IID_IDirect3D7[1] && iid[2] == IID_IDirect3D7[2] && iid[3] == IID_IDirect3D7[3])
        patchSlot(*(void***)*out, 4, (void*)h_D3DCreateDevice, (void**)&o_D3DCreateDevice);
    return hr;
}

/* camera position from a D3D view matrix (row vectors): cam = -t * R^T */
static void viewCam(const float* v, float* c) {
    int j;
    for (j = 0; j < 3; j++) c[j] = -(v[12] * v[j * 4 + 0] + v[13] * v[j * 4 + 1] + v[14] * v[j * 4 + 2]);
}

/* eye of the player in entity space: node position + 1.6 m (weapon eye can be stale) */
static int playerEye(u8* p, float* eye) {
    float* m = nodeMatrix(p);
    if (!m) return 0;
    eye[0] = m[12]; eye[1] = m[13] + 1.6f; eye[2] = m[14];
    return 1;
}

/* pick the frame's world camera: the VIEW whose camera is nearest to the player's eye
   (skips reflection / mirror cameras); keep a residual offset (level anchors) */
static void pickCamera(void) {
    g_nViewsLast = g_nViews;
    if (!g_nViews) { g_haveCam = 0; return; }   /* never use a stale matrix */
    u8* p = player();
    float eye[3], c[3], best = 1e30f, bc[3] = { 0, 0, 0 };
    int i, j, bi = -1;
    if (!g_nViews) return;
    if (!p || !playerEye(p, eye)) { bi = 0; viewCam(g_views[0], bc); }
    else for (i = 0; i < g_nViews; i++) {
        float d = 0;
        viewCam(g_views[i], c);
        for (j = 0; j < 3; j++) d += (c[j] - eye[j]) * (c[j] - eye[j]);
        if (d < best) { best = d; bi = i; for (j = 0; j < 3; j++) bc[j] = c[j]; }
    }
    for (j = 0; j < 16; j++) { g_view[j] = g_views[bi][j]; g_proj[j] = g_projs[bi][j]; }
    for (j = 0; j < 3; j++) g_cam[j] = bc[j];
    if (p && best < 50.0f * 50.0f) for (j = 0; j < 3; j++) g_corr[j] = bc[j] - eye[j];
    else for (j = 0; j < 3; j++) g_corr[j] = 0;
    /* residuals up to 2 m are crouch / view bob / eye-height guess, not a level offset */
    if (g_corr[0] * g_corr[0] + g_corr[1] * g_corr[1] + g_corr[2] * g_corr[2] < 2.0f * 2.0f)
        g_corr[0] = g_corr[1] = g_corr[2] = 0;
    {   /* projection: the one whose P[5] = cot(V/2) of the main camera (the game builds P[5] from +0x150 in
           0x4BFA20); pairing by order alone flickered between cameras with different projections */
        u8* cam;
        int pi = -1, k;
        float v, want = 0;
        if (!IsBadReadPtr((void*)ADDR_CAMERA_P, 4) && (cam = *(u8**)ADDR_CAMERA_P) && !IsBadReadPtr(cam + 0x150, 4)) {
            v = F(cam, 0x150);
            if (v > 1.0f && v < 179.0f) {
                float a = v * (PI_F / 360.0f), sn = f_sin(a);
                if (sn > 0.0001f) want = f_cos(a) / sn;
            }
        }
        if (want > 0) for (k = g_nProj - 1; k >= 0; k--) {
            float d = g_projList[k][5] - want;
            if (d < 0) d = -d;
            if (d < want * 0.01f) { pi = k; break; }
        }
        if (pi >= 0) for (j = 0; j < 16; j++) g_proj[j] = g_projList[pi][j];
        if (g_xfTrace) {
            char t[96], h[16];
            s_cpy(t, "  Wahl: View "); s_dec(h, (u32)bi); s_cat(t, h); s_cat(t, "/"); s_dec(h, (u32)g_nViews); s_cat(t, h);
            s_cat(t, " Proj "); if (pi >= 0) { s_dec(h, (u32)pi); s_cat(t, h); } else s_cat(t, "Paar");
            s_cat(t, "/"); s_dec(h, (u32)g_nProj); s_cat(t, h);
            s_cat(t, " cot(V/2) "); s_flt2(h, want); s_cat(t, h);
            s_cat(t, " P0 "); s_flt2(h, g_proj[0]); s_cat(t, h); s_cat(t, " P5 "); s_flt2(h, g_proj[5]); s_cat(t, h);
            logEv(t, NOVAL);
        }
    }
    g_camIdx = bi; g_camDist = f_sqrt(best);
    g_haveCam = 1;
}

/* entity-space point -> screen (+ NDC depth) */
static int project(const float* pe, int* sx, int* sy, float* depth) {
    float v[3], a[4], c[4];
    int i, j;
    for (j = 0; j < 3; j++) v[j] = pe[j] + g_corr[j];
    for (j = 0; j < 4; j++) a[j] = v[0] * g_view[j] + v[1] * g_view[4 + j] + v[2] * g_view[8 + j] + g_view[12 + j];
    for (j = 0; j < 4; j++) { c[j] = 0; for (i = 0; i < 4; i++) c[j] += a[i] * g_proj[i * 4 + j]; }
    if (c[3] < 0.05f) return 0;
    *sx = (int)((c[0] / c[3] * 0.5f + 0.5f) * (float)g_surfW);
    *sy = (int)((0.5f - c[1] / c[3] * 0.5f) * (float)g_surfH);
    if (depth) {
        if (g_zEnable == 2) {                  /* w-buffer: linear (w - near) / (far - near) */
            float P22 = g_proj[10], P32 = g_proj[14], fr, nr;
            if (P22 > 1.000001f && P32 < 0) { fr = -P32 / (P22 - 1.0f); nr = -P32 / P22; }
            else { fr = 1000.0f; nr = 0.0f; }
            *depth = (c[3] - nr) / (fr - nr);
        } else *depth = c[2] / c[3];
    }
    return *sx > -2000 && *sx < g_surfW + 2000 && *sy > -2000 && *sy < g_surfH + 2000;
}

/* ---- line of sight: the game's own ray test (used by its AI) ----
   0x4DEFD0 thiscall(world, from, to, flags, filter, hit) ret 0x14 -> 1 = free. With flags 0 only faces
   turned towards the viewer count, like in the picture. Filter flag 2 = level geometry + solid objects only
   (no enemies, items, effects); +0xC = scene node to ignore. */
typedef int (__thiscall *PFN_Los)(void* world, const float* from, const float* to, u32 flags, void* filter, void* hit);
typedef struct { u32 vt, flags, mask; void* ignore; u32 mode; } LosFilter;
static int g_losState;      /* 0 not checked yet, 1 ok, -1 other exe version */

static int losReady(void) {
    static const u8 sig[8] = { 0x83, 0xEC, 0x0C, 0x8B, 0x44, 0x24, 0x14, 0x56 };
    int i;
    if (g_losState) return g_losState > 0;
    g_losState = -1;
    if (!IsBadReadPtr((void*)FN_LINE_OF_SIGHT, 8)) {
        for (i = 0; i < 8 && ((u8*)FN_LINE_OF_SIGHT)[i] == sig[i]; i++) {}
        if (i == 8) g_losState = 1;
    }
    logEv(g_losState > 0 ? "Sichtpruefung: Raycast ok" : "Sichtpruefung: Funktion nicht gefunden", NOVAL);
    return g_losState > 0;
}

/* first free point of pts[]: its index, -1 = all hidden, -2 = unknown */
static int losTest(u8* e, float pts[][3], int n) {
    u8* world;
    LosFilter f;
    float eye[3];
    int i;
    if (!losReady() || IsBadReadPtr((void*)ADDR_WORLD_P, 4)) return -2;
    world = *(u8**)ADDR_WORLD_P;
    if (!world || IsBadReadPtr(world + 0x50, 4) || !*(void**)(world + 0x50)) return -2;   /* no level collision */
    for (i = 0; i < 3; i++) eye[i] = g_cam[i] - g_corr[i];
    for (i = 0; i < n; i++) {
        f.vt = LOS_FILTER_VT; f.flags = 2; f.mask = 0; f.ignore = *(void**)(e + PLR_NODE_OFS); f.mode = 0;
        if (((PFN_Los)FN_LINE_OF_SIGHT)(world, eye, pts[i], 0, &f, NULL)) return i;
    }
    return -1;
}

/* ---- teleport to the crosshair ----
   distance to the first wall by bisection with the ray test above, then room for the player is made at the
   target (floor, ceiling, walls around) and the player's node is placed there. */
static int rayFree(u8* p, const float* a, const float* b) {
    u8* world = *(u8**)ADDR_WORLD_P;
    LosFilter f;
    f.vt = LOS_FILTER_VT; f.flags = 2; f.mask = 0; f.ignore = *(void**)(p + PLR_NODE_OFS); f.mode = 0;
    return ((PFN_Los)FN_LINE_OF_SIGHT)(world, a, b, 0, &f, NULL);
}
/* distance from "from" along the unit vector dir to the first wall, -1 = nothing within max */
static float rayDist(u8* p, const float* from, const float* dir, float max) {
    float lo = 0, hi = max, to[3];
    int i;
    for (i = 0; i < 3; i++) to[i] = from[i] + dir[i] * max;
    if (rayFree(p, from, to)) return -1.0f;
    while (hi - lo > 0.01f) {
        float mid = (lo + hi) * 0.5f;
        for (i = 0; i < 3; i++) to[i] = from[i] + dir[i] * mid;
        if (rayFree(p, from, to)) lo = mid; else hi = mid;
    }
    return lo;
}
/* can the two functions above be used? (ray test found, level collision loaded) */
static int rayReady(void) {
    u8* world;
    if (!losReady() || IsBadReadPtr((void*)ADDR_WORLD_P, 4) || !(world = *(u8**)ADDR_WORLD_P)) return 0;
    return !IsBadReadPtr(world + 0x50, 4) && *(void**)(world + 0x50);
}
static void teleportCrosshair(void) {
    static const float up[3] = { 0, 1, 0 }, dn[3] = { 0, -1, 0 };
    static const float side[8][2] = { {1,0}, {-1,0}, {0,1}, {0,-1}, {0.7071f,0.7071f}, {-0.7071f,0.7071f}, {0.7071f,-0.7071f}, {-0.7071f,-0.7071f} };
    u8* p = player();
    float eye[3], dir[3], q[3], b[3], len, d;
    char t[16];
    int i, k, pass;
    if (!p || !nodeMatrix(p)) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
    if (!g_haveCam || !rayReady()) { s_cpy(g_msg, TR("Teleport hier nicht moeglich", "Teleport not possible here")); return; }
    dir[0] = g_view[2]; dir[1] = g_view[6]; dir[2] = g_view[10];            /* view direction */
    len = f_sqrt(dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
    if (len < 0.5f) { s_cpy(g_msg, TR("Teleport hier nicht moeglich", "Teleport not possible here")); return; }
    if (g_proj[11] < 0) len = -len;
    for (i = 0; i < 3; i++) { dir[i] /= len; eye[i] = g_cam[i] - g_corr[i]; }
    d = rayDist(p, eye, dir, 500.0f);
    if (d < 0) { s_cpy(g_msg, TR("Teleport: kein Ziel (Himmel oder ueber 500 m)", "Teleport: no target (sky or over 500 m)")); return; }
    if (d < 1.5f) { s_cpy(g_msg, TR("Teleport: Ziel zu nah", "Teleport: target too close")); return; }
    for (i = 0; i < 3; i++) q[i] = eye[i] + dir[i] * (d - 0.7f);            /* q = new eye position */
    len = rayDist(p, q, dn, 1.7f);                                          /* feet 1.6 m below the eye */
    if (len >= 0) {
        float need = 1.7f - len;
        if (rayDist(p, q, up, need + 0.2f) >= 0) { s_cpy(g_msg, TR("Teleport: dort ist kein Platz", "Teleport: no room there")); return; }
        q[1] += need;
    }
    for (pass = 0; pass < 2; pass++) for (k = 0; k < 8; k++) {              /* 0.6 m away from walls, head + hip */
        float sd[3], from[3], w;
        sd[0] = side[k][0]; sd[1] = 0; sd[2] = side[k][1];
        for (i = 0; i < 3; i++) from[i] = q[i];
        if (pass) from[1] -= 0.9f;
        w = rayDist(p, from, sd, 0.6f);
        if (w < 0) continue;
        for (i = 0; i < 3; i++) b[i] = from[i] - sd[i] * (0.6f - w);
        if (!rayFree(p, from, b)) { s_cpy(g_msg, TR("Teleport: dort ist kein Platz", "Teleport: no room there")); return; }
        q[0] = b[0]; q[2] = b[2];
    }
    q[1] -= 1.6f;                                                           /* eye -> node (see playerEye) */
    setPlayerPos(p, q);
    for (i = 0; i < 3; i++) { F(p, PLR_VEL_OFS + 4 * i) = 0.0f; g_flyPos[i] = q[i]; }
    g_posJump = 1;
    F(p, PLR_FALL_OFS) = 0.0f;
    s_cpy(g_msg, TR("Teleportiert: ", "Teleported: ")); s_dec(t, (u32)(d + 0.5f)); s_cat(g_msg, t); s_cat(g_msg, " m");
}

/* ---- arena waves (single player only) ----
   countdown -> enemies appear one by one around the player -> wait until all are dead -> supplies -> next countdown.
   Real time; it stands still while a game menu is open, the game is paused or in the background, the photo mode runs or a cut scene
   shows something else (waveRests). */
#define MAXWAVE 24                       /* wave enemies alive at the same time */
typedef struct { u8* e; char name[24]; u32 born; int seen, here; } WaveNpc;       /* name = name of its instance, every name is used only once */
static WaveNpc g_wv[MAXWAVE];
static int     g_nWv;                    /* wave enemies alive at the last look at the entity list */
static int     g_waveNo, g_waveDone;     /* running or next wave; finished waves */
static int     g_waveLeft, g_waveLeftBig;      /* normal / large enemies of this wave that are not there yet */
static float   g_waveRest, g_waveEndT;   /* seconds until the wave starts (0 = it runs); seconds the end message stays */
static u32     g_waveClk;                /* frames in which the waves did not stand still; g_waveNext and "born" count in it */
static u32     g_waveNext;               /* time of the next spawn */
static int     g_waveFails;              /* failed spawns in a row */
static int     g_waveTight;              /* tries in a row that found no free place */
#define WAVE_TIGHT 9                     /* from so many on the display says so */
static u8*     g_wavePl;                 /* player and level the waves belong to */
static char    g_waveLv[128];
static u8*     g_waveSt;                 /* level statistics and level time at the last look (waveTimeBack) */
static float   g_waveT;

static u32 g_rnd;                        /* xorshift, started with the clock of qpcNow */
static u32 rnd(u32 n) {                  /* 0..n-1 */
    if (!g_rnd) { u32 li[2]; QueryPerformanceCounter(li); g_rnd = li[0] | 1; }
    g_rnd ^= g_rnd << 13; g_rnd ^= g_rnd >> 17; g_rnd ^= g_rnd << 5;
    return n ? g_rnd % n : 0;
}
static float rndF(float a, float b) { return a + (b - a) * (float)(int)rnd(10001) / 10000.0f; }

/* free place on the ground around the player: lo..hi m away, closer with every try but never less than mn m.
   The line from the player's eye has to be free up to "wall" m behind the place and "wall" m to both sides (last tries: 0.6 m),
   for the first tries also "room" m upwards; the ground may be "deep" m below the eye. dir = unit vector from the player to
   the place. */
static int findPlace(u8* p, float lo, float hi, float mn, float wall, float room, float deep, float* pos, float* dir) {
    static const float dn[3] = { 0, -1, 0 };
    float eye[3], q[3], r[3], a = rndF(0, 2 * PI_F), d, w;
    int i, k;
    if (!rayReady() || !playerEye(p, eye)) return 0;
    for (k = 0; k < 12; k++, a += 2.4f) {                        /* golden angle: the tries spread over the whole circle */
        float f = (float)k / 11.0f, l = lo + (mn - lo) * f;
        dir[0] = f_sin(a); dir[1] = 0; dir[2] = f_cos(a);
        d = rndF(l, hi + (lo - hi) * f);
        w = rayDist(p, eye, dir, d + wall);
        if (w >= 0) d = w - wall;
        if (d < l) continue;
        for (i = 0; i < 3; i++) q[i] = eye[i] + dir[i] * d;
        w = k < 8 || wall < 0.6f ? wall : 0.6f;
        r[0] = q[0] + dir[2] * w; r[1] = q[1]; r[2] = q[2] - dir[0] * w;
        if (!rayFree(p, q, r)) continue;
        r[0] = q[0] - dir[2] * w; r[2] = q[2] + dir[0] * w;
        if (!rayFree(p, q, r)) continue;
        if (k < 8) {
            r[0] = q[0]; r[1] = q[1] + room; r[2] = q[2];
            if (!rayFree(p, q, r)) continue;
        }
        w = rayDist(p, q, dn, deep);
        if (w < 0) continue;
        pos[0] = q[0]; pos[1] = q[1] - w; pos[2] = q[2];
        return 1;
    }
    return 0;
}

/* called for every '$NPC' while the entity list is walked, so e is valid. A wave enemy is known by its address and by the
   name of its instance: another object that got the same memory does not count. */
static void waveLook(u8* e) {
    u8* node; const char* n = NULL;
    int i;
    for (i = 0; i < g_nWv; i++) {
        if (g_wv[i].e != e) continue;
        if (!n && (!(node = *(u8**)(e + PLR_NODE_OFS)) || IsBadReadPtr(node + 0x18, 4) || !(n = *(const char**)(node + 0x18)) || IsBadReadPtr(n, 1))) return;
        if (s_eq(n, g_wv[i].name) && F(e, NPC_HEALTH_OFS) > 0.0f) g_wv[i].here = g_wv[i].seen = 1;
    }
}
/* after the walk: forget the dead ones (new ones get two seconds to show up alive) */
static void waveLookEnd(void) {
    int i = 0;
    while (i < g_nWv) {
        if (g_wv[i].here || (!g_wv[i].seen && g_waveClk - g_wv[i].born < 120)) { g_wv[i++].here = 0; continue; }
        if (!g_wv[i].seen) logEv("Wellen: Gegner nie lebend gesehen", (u32)g_wv[i].e);
        g_wv[i] = g_wv[--g_nWv];
    }
}

static int waveType(int big) {                                   /* index into g_spawnTypes */
    static const u8 ty[] = { 0, 1, 3, 4, 15,  2, 5, 6, 7, 11, 12,  8, 9, 10, 13, 16,  17, 18, 19 }, bt[] = { 20, 21, 23 };
    return big ? bt[rnd(3)] : ty[rnd(g_waveNo >= 7 ? 19 : g_waveNo >= 5 ? 16 : g_waveNo >= 3 ? 11 : 5)];
}
/* 1 = there is one more enemy, 0 = the game did not create it, -1 = no free place now. Never in front of the player instead: behind a
   wall nobody could kill the enemy and the wave would not end. */
static int waveSpawn(u8* p) {
    static const float mn[2][3] = { { 6, 5, 4 }, { 10, 7, 4 } };         /* least distance (normal, large), smaller after 3 and 6 tries */
    int big = g_waveLeftBig > 0 && (int)rnd((u32)(g_waveLeft + g_waveLeftBig)) < g_waveLeftBig;
    const SpawnType* st = &g_spawnTypes[waveType(big)];
    float pos[3], dir[3];
    WaveNpc* w = &g_wv[g_nWv];
    if (rayReady()) {
        if (!findPlace(p, big ? 14.0f : 8.0f, big ? 22.0f : 16.0f, mn[big][g_waveTight < 6 ? g_waveTight / 3 : 2], 1.5f, big ? 5.0f : 1.0f, 15.0f, pos, dir)) return -1;
        pos[1] += 0.2f + st->yoff; dir[0] = -dir[0]; dir[2] = -dir[2];                  /* looks at the player */
    } else if (!spawnFront(st, rndF(-2, 2), pos, &dir[0], &dir[2])) return -1;          /* walls cannot be checked at all */
    w->e = spawnAt(st->tpl, st->cls, pos, dir[0], dir[2], NULL);
    if (!w->e) return 0;
    s_cpy(w->name, "wrt_spawn_"); s_dec(w->name + 10, (u32)g_spawnCount);
    w->born = g_waveClk; w->seen = w->here = 0;
    g_nWv++;
    if (big) g_waveLeftBig--; else g_waveLeft--;
    return 1;
}

static int waveItem(u8* p, const char* tpl) {                    /* next to the player; no room there = at his feet */
    float pos[3], dir[3];
    float* m = nodeMatrix(p);
    if (!m) return 0;
    if (!findPlace(p, 1.6f, 2.4f, 1.0f, 0.5f, 0.2f, 3.5f, pos, dir)) { pos[0] = m[12]; pos[1] = m[13]; pos[2] = m[14]; dir[0] = 0; dir[2] = 1; }
    pos[1] += 0.5f;
    return spawnAt(tpl, itemClass(tpl), pos, -dir[0], -dir[2], NULL) != NULL;
}
static int waveSupply(u8* p) {
    const char* am[NITEMT];
    int i, n = 0, ok;
    for (i = 0; i < NITEMT; i++) if (g_itemTypes[i].cat == IC_AMMO && !s_has(g_itemTypes[i].tpl, "nuke")) am[n++] = g_itemTypes[i].tpl;
    ok = waveItem(p, "item_medkit2");
    i = (int)rnd((u32)n);
    ok += waveItem(p, am[i]); ok += waveItem(p, am[(i + 1 + (int)rnd((u32)n - 1)) % n]);      /* two different ones */
    if (g_waveDone % 5 == 0) { ok += waveItem(p, "item_armor3"); ok += waveItem(p, rnd(2) ? "item_quad_damage" : "item_unholy_armor"); }
    return ok;
}

static void waveMsg(char* d, const char* de, const char* en, int n) { char t[12]; s_cat(d, g_lang ? en : de); s_dec(t, (u32)n); s_cat(d, t); }
/* savegame of the same level loaded (the player may keep his address): other statistics or the level time went back */
static int waveTimeBack(void) {
    u8* st = statsObj();
    float t;
    if (!st) return 0;
    if (g_waveSt && st != g_waveSt) return 1;
    g_waveSt = st;
    if (!levelTime(st, &t)) return 0;
    if (t < g_waveT - 0.05f) return 1;
    g_waveT = t;
    return 0;
}
/* the waves stand still: game menu, pause, photo mode, background, or the camera is more than 5 m away from the player (cut scene).
   Never longer than 60 s for the camera alone: a level whose camera space is shifted must not stop the waves for good */
static int waveRests(u8* p) {
    static double since;
    u8* cam;
    float eye[3], d = 0;
    int i;
    if (inGameMenu() || gamePaused() || g_photo || !gameHasFocus()) return 1;
    if (IsBadReadPtr((void*)ADDR_CAMERA_P, 4) || !(cam = *(u8**)ADDR_CAMERA_P) || IsBadReadPtr(cam + 0x30, 12) || !playerEye(p, eye)) return 0;
    for (i = 0; i < 3; i++) { eye[i] -= F(cam, 0x30 + 4 * i); d += eye[i] * eye[i]; }
    if (!(d > 5.0f * 5.0f)) { since = 0; return 0; }
    if (since == 0) since = qpcNow();
    return (qpcNow() - since) / g_qpcFreq < 60.0;
}
static void waveStart(void) {
    u8* p = player();
    if (!p || F(p, PLR_HEALTH_OFS) <= 0.0f || !g_curLevel[0]) { s_cpy(g_msg, TR("Kein Spieler aktiv", "No active player")); return; }
    if (!singlePlayer()) { s_cpy(g_msg, TR("Arena-Wellen gibt es nur im Einzelspieler", "Arena waves work only in single player")); return; }
    g_waveOn = 1; g_waveNo = 1; g_waveDone = 0; g_nWv = 0; g_waveLeft = g_waveLeftBig = g_waveFails = g_waveTight = 0;
    g_waveRest = g_waveGap; g_waveEndT = 0;
    g_wavePl = p; s_cpy(g_waveLv, g_curLevel);
    g_waveSt = NULL; g_waveT = 0; waveTimeBack();
    s_cpy(g_msg, TR("Arena-Wellen AN", "Arena waves ON"));
}
static void waveStop(void) {
    if (!g_waveOn) return;
    g_waveOn = 0; g_nWv = 0; g_waveEndT = 5.0f;
    g_msg[0] = 0; waveMsg(g_msg, "Wellen beendet: ", "Waves ended: ", g_waveDone); s_cat(g_msg, TR(" geschafft", " completed"));
}
static void waveTick(void) {                                     /* every frame */
    static double last;
    double now = qpcNow();
    float dt = last > 0 ? (float)((now - last) / g_qpcFreq) : 0;
    u8* p = player();
    int ok;
    last = now;
    if (dt > 0.25f) dt = 0.25f;                                  /* hitch, loading pause */
    if (g_waveEndT > 0 && !gamePaused() && !g_photo) g_waveEndT -= dt;
    if (!g_waveOn) return;
    if (!p || p != g_wavePl || !s_eq(g_waveLv, g_curLevel) || F(p, PLR_HEALTH_OFS) <= 0.0f || !singlePlayer() || waveTimeBack()) { waveStop(); return; }      /* other level, savegame loaded, dead, multiplayer */
    if (waveRests(p)) return;
    g_waveClk++;
    if (g_waveRest > 0) {
        g_waveRest -= dt;
        if (g_waveRest > 0) return;
        g_waveLeft = (int)(g_waveN + 0.5f) + (g_waveNo - 1) * (int)(g_waveAdd + 0.5f);
        g_waveLeftBig = g_waveBig && g_waveNo % 5 == 0 ? g_waveNo / 5 : 0;
        g_waveNext = g_waveClk;
        return;
    }
    if (g_waveLeft + g_waveLeftBig > 0) {
        if (g_nWv >= MAXWAVE || (int)(g_waveClk - g_waveNext) < 0) return;
        ok = waveSpawn(p);
        g_waveNext = g_waveClk + (ok < 0 ? 15 : 10);
        if (ok > 0) g_waveFails = g_waveTight = 0;
        else if (ok < 0) { if (++g_waveTight == WAVE_TIGHT) logEv("Wellen: kein freier Platz fuer Gegner", NOVAL); }       /* goes on trying */
        else if (++g_waveFails >= 30) { logEv(g_msg, NOVAL); waveStop(); s_cat(g_msg, TR(" (Spawnen fehlgeschlagen)", " (spawning failed)")); }
        return;
    }
    if (g_nWv) return;
    g_waveDone = g_waveNo++;
    g_waveRest = g_waveGap;
    ok = g_waveSup ? waveSupply(p) : 0;
    g_msg[0] = 0; waveMsg(g_msg, "Welle ", "Wave ", g_waveDone); s_cat(g_msg, TR(" geschafft", " completed"));
    if (ok) s_cat(g_msg, TR(" - Nachschub liegt neben dir", " - supplies are next to you"));
}
/* text of the display at the top of the screen, 0 = nothing to show */
static int waveText(char* d) {
    d[0] = 0;
    if (g_waveOn && g_waveRest > 0) {
        int s = (int)g_waveRest;
        if ((float)s < g_waveRest) s++;
        waveMsg(d, "Welle ", "Wave ", g_waveNo); waveMsg(d, " in ", " in ", s); s_cat(d, " s");
    } else if (g_waveOn) {
        int n = g_nWv + g_waveLeft + g_waveLeftBig;
        waveMsg(d, "Welle ", "Wave ", g_waveNo); waveMsg(d, " - noch ", " - ", n);
        s_cat(d, g_lang ? n == 1 ? " enemy left" : " enemies left" : " Gegner");
        if (g_waveTight >= WAVE_TIGHT) s_cat(d, TR(" - zu eng hier", " - not enough room"));
    } else if (g_waveEndT > 0) { waveMsg(d, "Wellen beendet: ", "Waves ended: ", g_waveDone); s_cat(d, TR(" geschafft", " completed")); }
    return d[0] != 0;
}

/* result per object, renewed every few frames (enemies 3, items 12) */
#define LOS_SLOTS 2048
static struct { u8* e; u32 frame; int res; } g_los[LOS_SLOTS];
static int losCached(u8* e, float pts[][3], int n, u32 age) {
    u32 k = ((u32)e >> 4) & (LOS_SLOTS - 1);
    if (g_los[k].e != e || (u32)g_frame - g_los[k].frame >= age || g_los[k].res >= n) {
        g_los[k].e = e; g_los[k].frame = (u32)g_frame; g_los[k].res = losTest(e, pts, n);
    }
    return g_los[k].res;
}

/* ---- target collection (shared by ESP drawing and aimbot) ---- */
typedef u8* (__fastcall *PFN_NextEnt)(u8* cur);
typedef struct { int x, y, w, h, ax, ay; float hp, dist, aim[3]; int alive, vis, item, sz; const char* name; } Target;
#define MAXT 512
static Target g_t[MAXT];
static int    g_nt, g_espCount, g_aimTarget = -1;

/* entity scan is expensive (walks every '$ENT'); keep a cached NPC/item list */
#define MAXCACHE 1024
static u8*  g_cache[MAXCACHE];
static float g_cacheH[MAXCACHE], g_cacheW[MAXCACHE];
static u8   g_cacheBird[MAXCACHE];
static float g_cacheY[MAXCACHE];
static int   g_cacheSz[MAXCACHE];
static char g_cacheName[MAXCACHE][24];

/* NPC template name: node+0x20 -> template object, name string at its start ("ai_sphinx") */
static void npcTemplate(u8* e, char* out, int max) {
    u8* node; const char* t; int i;
    out[0] = 0;
    if (IsBadReadPtr(e + 0xC0, 4) || !(node = *(u8**)(e + 0xC0)) || IsBadReadPtr(node + 0x20, 4)) return;
    t = *(const char**)(node + 0x20);
    if (!t || IsBadReadPtr(t, 32)) return;
    if (t[0] == 'a' && t[1] == 'i' && t[2] == '_') t += 3;
    for (i = 0; i < max - 1 && t[i] >= 0x20 && t[i] < 0x7F; i++) out[i] = t[i];
    out[i] = 0;
}


/* box size (height, width, vertical offset in m) by template (name without "ai_"), defaults from the
   user's test list. Runtime copy g_sz[] is edited in the box editor and saved to wrt_boxes.cfg.
   Lookup: exact name first, then prefix (longer names listed before their prefixes). */
typedef struct { const char* key; float h, w, y; } NpcSize;
static const NpcSize g_npcSizes[] = {
    { "skeletavr",    2.9f, 2.4f }, { "sketavr",   2.9f, 2.4f }, { "skel",   1.6f, 0.9f },
    { "satyr",        2.5f, 0.9f }, { "glad",      1.5f, 0.9f }, { "mino",   1.3f, 0.7f },
    { "tiger",        1.6f, 2.6f }, { "lion",      1.6f, 2.6f }, { "cerber", 2.0f, 0.9f },
    { "croc",         0.91f, 0.63f, -1.0f }, { "rat",       1.0f, 0.9f }, { "amur",   1.0f, 0.9f },
    { "cent",         2.9f, 2.4f }, { "diskobolus",6.8f, 3.0f }, { "atlas",  6.8f, 2.5f },
    { "perseus",      6.8f, 3.2f }, { "sphinx",    3.2f, 3.0f }, { "medusa",15.0f, 6.5f },
    { "gefest",      15.0f, 7.0f }, { "cyclops_mini", 1.8f, 0.9f }, { "cyclop", 15.0f, 7.0f },
    { "zevs",        25.0f,11.0f }, { "bird",      1.0f, 0.9f },
};
#define NDEFSZ ((int)(sizeof(g_npcSizes) / sizeof(g_npcSizes[0])))
#define MAXSZ 64
typedef struct { char key[24]; float h, w, y; } BoxSz;
static BoxSz g_sz[MAXSZ];
static int   g_nsz, g_boxSel = -1;

static int keyMatch(const char* k, const char* n, int exact) {
    int j;
    for (j = 0; k[j] && n[j] == k[j]; j++) {}
    return !k[j] && (!exact || !n[j]);
}
static void szInit(void) {
    int i;
    if (g_nsz) return;
    for (i = 0; i < NDEFSZ && i < MAXSZ; i++) {
        s_cpy(g_sz[i].key, g_npcSizes[i].key);
        g_sz[i].h = g_npcSizes[i].h; g_sz[i].w = g_npcSizes[i].w; g_sz[i].y = g_npcSizes[i].y;
    }
    g_nsz = i;
}
static int szFind(const char* n, int exactOnly) {
    int i;
    for (i = 0; i < g_nsz; i++) if (keyMatch(g_sz[i].key, n, 1)) return i;
    if (exactOnly) return -1;
    for (i = 0; i < g_nsz; i++) if (keyMatch(g_sz[i].key, n, 0)) return i;
    return -1;
}
static void defaultSize(const char* n, float* h, float* w, float* y) {
    int i;
    *h = 1.8f; *w = 0.9f; *y = 0.0f;
    for (i = 0; i < NDEFSZ; i++) if (keyMatch(g_npcSizes[i].key, n, 1)) break;
    if (i == NDEFSZ) for (i = 0; i < NDEFSZ; i++) if (keyMatch(g_npcSizes[i].key, n, 0)) break;
    if (i < NDEFSZ) { *h = g_npcSizes[i].h; *w = g_npcSizes[i].w; *y = g_npcSizes[i].y; }
}
static int npcSize(const char* n, float* h, float* w, float* y) {
    int i;
    szInit();
    i = szFind(n, 0);
    if (i >= 0) { *h = g_sz[i].h; *w = g_sz[i].w; *y = g_sz[i].y; }
    else { *h = 1.8f; *w = 0.9f; *y = 0.0f; }
    return i;
}

/* ---- box editor ---- */
static float* boxField(int which) {
    if (g_boxSel < 0 || g_boxSel >= g_nsz) return NULL;
    return which == 0 ? &g_sz[g_boxSel].h : which == 1 ? &g_sz[g_boxSel].w : &g_sz[g_boxSel].y;
}
static void boxChanged(void) { g_cacheFrame = 0; }
static const char* boxSelName(void) { return g_boxSel >= 0 && g_boxSel < g_nsz ? g_sz[g_boxSel].key : TR("(keiner)", "(none)"); }
static void boxCycle(int dir) {
    szInit();
    g_boxSel = g_boxSel < 0 ? 0 : (g_boxSel + dir + g_nsz) % g_nsz;
    if (!g_esp) { g_esp = 1; s_cpy(g_msg, TR("ESP eingeschaltet (fuer die Vorschau)", "ESP switched on (for the preview)")); }
}
static void boxPickNearest(void) {
    int i, best = -1, cx = g_surfW / 2, cy = g_surfH / 2;
    float bd = 1e30f;
    const char* n;
    if (!g_esp && !g_espItems) { g_esp = 1; g_cacheFrame = 0; s_cpy(g_msg, TR("ESP eingeschaltet - nochmal klicken", "ESP switched on - click again")); return; }
    for (i = 0; i < g_nt; i++) {
        float dx = (float)(g_t[i].x - cx), dy = (float)(g_t[i].y - g_t[i].h / 2 - cy), d = dx * dx + dy * dy;
        if (!g_t[i].name || !g_t[i].name[0]) continue;
        if (g_t[i].item ? !g_espItems : !g_esp) continue;
        if (d < bd) { bd = d; best = i; }
    }
    if (best < 0) { s_cpy(g_msg, TR("Kein Gegner im Bild", "Nothing on screen")); return; }
    n = g_t[best].name;
    szInit();
    i = szFind(n, 1);
    if (i < 0) {                                  /* own entry for this exact type */
        if (g_nsz >= MAXSZ) { s_cpy(g_msg, TR("Box-Tabelle voll", "Box table full")); return; }
        i = g_nsz++;
        s_cpy(g_sz[i].key, n);
        { int j = szFind(n, 0); if (j >= 0 && j != i) { g_sz[i].h = g_sz[j].h; g_sz[i].w = g_sz[j].w; g_sz[i].y = g_sz[j].y; }
          else if (g_t[best].item) { g_sz[i].h = 0.6f; g_sz[i].w = 0.6f; g_sz[i].y = 0; }
          else defaultSize(n, &g_sz[i].h, &g_sz[i].w, &g_sz[i].y); }
    }
    g_boxSel = i;
    boxChanged();
    s_cpy(g_msg, TR("Gewaehlt: ", "Selected: ")); s_cat(g_msg, n);
}
static void boxReset(void) {
    if (g_boxSel < 0) { s_cpy(g_msg, TR("Erst einen Gegner waehlen", "Select an enemy first")); return; }
    defaultSize(g_sz[g_boxSel].key, &g_sz[g_boxSel].h, &g_sz[g_boxSel].w, &g_sz[g_boxSel].y);
    boxChanged();
    s_cpy(g_msg, g_sz[g_boxSel].key); s_cat(g_msg, TR(": Standard (Speichern nicht vergessen)", ": default (remember to save)"));
}
static void boxSave(void) {
    char* o = g_fileBuf; char t[24]; int i;
    szInit();
    o[0] = 0;
    o = s_cat(o, "# Will Rock Trainer - ESP-Boxen: Name Hoehe Breite Verschiebung (m)\r\n");
    for (i = 0; i < g_nsz; i++) {
        o = s_cat(o, g_sz[i].key); o = s_cat(o, " ");
        s_flt2(t, g_sz[i].h); o = s_cat(o, t); o = s_cat(o, " ");
        s_flt2(t, g_sz[i].w); o = s_cat(o, t); o = s_cat(o, " ");
        s_flt2(t, g_sz[i].y); o = s_cat(o, t); o = s_cat(o, "\r\n");
    }
    o = s_cat(o, "harpy_vorne "); s_flt2(t, g_birdFwd); o = s_cat(o, t); o = s_cat(o, "\r\n");
    s_cpy(g_msg, fileWrite("wrt_boxes.cfg", g_fileBuf) ? TR("Boxen gespeichert (wrt_boxes.cfg)", "Boxes saved (wrt_boxes.cfg)") : TR("Fehler: wrt_boxes.cfg nicht schreibbar", "Error: cannot write wrt_boxes.cfg"));
}
static void boxLoadFile(void) {
    const char* p = g_fileBuf;
    char k[24], a[24], b[24], c[24];
    szInit();
    if (fileRead("wrt_boxes.cfg", g_fileBuf, sizeof(g_fileBuf)) <= 0) return;
    while (*p) {
        const char* q = readTok(p, k, 24);
        if (s_eq(k, "harpy_vorne")) { readTok(q, a, 24); if (a[0]) sliderSet(M_BIRDFWD, parseF(a)); }
        else if (k[0] && k[0] != '#') {
            int i;
            q = readTok(q, a, 24); q = readTok(q, b, 24); q = readTok(q, c, 24);
            if (a[0] && b[0]) {
                i = szFind(k, 1);
                if (i < 0 && g_nsz < MAXSZ) { i = g_nsz++; s_cpy(g_sz[i].key, k); }
                if (i >= 0) { g_sz[i].h = parseF(a); g_sz[i].w = parseF(b); g_sz[i].y = c[0] ? parseF(c) : 0.0f;
                              if (g_sz[i].h < 0.1f) g_sz[i].h = 0.1f; if (g_sz[i].w < 0.1f) g_sz[i].w = 0.1f; }
            }
        }
        p = nextLine(p);
    }
}
static int  g_nCache;
static char g_cacheLevel[128];

static void rebuildCache(void) {
    u8* e = NULL;
    int guard = 0, items = g_espItems || (g_radar && g_radarItems);
    g_nCache = 0;
    {
    int nNpc = 0, nItm = 0;
    while (guard++ < 50000) {
        u32 tag;
        e = ((PFN_NextEnt)FN_NEXT_ENTITY)(e);
        if (!e) break;
        tag = *(u32*)(e + 0x14);
        if (g_nWv && tag == ENT_TAG_NPC) waveLook(e);
        if (g_nCache >= MAXCACHE) continue;
        if (tag == ENT_TAG_NPC) { if (nNpc >= 512) continue; nNpc++; }
        else if (items && tag == ENT_TAG_ITEM) { if (nItm >= 512) continue; nItm++; }
        else continue;
        {
            g_cacheName[g_nCache][0] = 0; g_cacheH[g_nCache] = 0.6f; g_cacheW[g_nCache] = 0.6f; g_cacheBird[g_nCache] = 0; g_cacheY[g_nCache] = 0.0f; g_cacheSz[g_nCache] = -1;
            npcTemplate(e, g_cacheName[g_nCache], 24);
            if (tag == ENT_TAG_NPC) {
                g_cacheSz[g_nCache] = npcSize(g_cacheName[g_nCache], &g_cacheH[g_nCache], &g_cacheW[g_nCache], &g_cacheY[g_nCache]);
                g_cacheBird[g_nCache] = s_has(g_cacheName[g_nCache], "bird") ? 1 : 0;
            } else {                                   /* items: own entry in the box table, else 0.6 m cube */
                szInit();
                g_cacheSz[g_nCache] = g_cacheName[g_nCache][0] ? szFind(g_cacheName[g_nCache], 0) : -1;
                if (g_cacheSz[g_nCache] >= 0) { BoxSz* b = &g_sz[g_cacheSz[g_nCache]]; g_cacheH[g_nCache] = b->h; g_cacheW[g_nCache] = b->w; g_cacheY[g_nCache] = b->y; }
            }
            g_cache[g_nCache++] = e;
        }
    }
    }
    if (g_nWv) waveLookEnd();
    g_cacheFrame = g_frame;
    s_cpy(g_cacheLevel, g_curLevel);
}
/* foot of the box of cache entry ci, m = matrix of its node */
static void cacheBase(int ci, const float* m, float* base) {
    int k;
    base[0] = m[12]; base[1] = m[13] + g_cacheY[ci]; base[2] = m[14];
    if (g_cacheBird[ci] && g_birdFwd > 0.001f) {                 /* harpy: model sits ahead of its node */
        float fl = f_sqrt(m[8] * m[8] + m[9] * m[9] + m[10] * m[10]);
        if (fl > 0.0001f) for (k = 0; k < 3; k++) base[k] += m[8 + k] / fl * g_birdFwd;
    }
}

/* ---- overview: radar, arrow to the nearest enemy, enemy counter ----
   Fed every frame from the entity list above; the switches and ranges of the ESP do not matter here. Something new on
   the radar needs only an addMark() (world position, kind, colour) in overviewCollect. */
enum { MK_NPC, MK_SECRET, MK_ITEM, MK_KINDS };      /* drawn from the last kind to the first, so enemies are on top */
typedef struct { float pos[3]; u32 c; int kind; } Mark;
#define MAXMARK (MAXCACHE + 128)
static Mark  g_mk[MAXMARK];
static int   g_nMk;
static int   g_npcAlive = -1;            /* living enemies in the level, -1 = not known in this frame */
static float g_nearPos[3], g_nearDist;   /* the nearest one: position, distance in m */
static int   g_nearSeen;                 /* ... is somewhere in the picture */

static void addMark(const float* pos, int kind, u32 c) {
    Mark* k = &g_mk[g_nMk];
    if (g_nMk >= MAXMARK) return;
    k->pos[0] = pos[0]; k->pos[1] = pos[1]; k->pos[2] = pos[2]; k->kind = kind; k->c = c;
    g_nMk++;
}
/* is any part of a box (foot point, height, width) inside the picture? Looks at 9 heights */
static int inPicture(const float* base, float h, float w) {
    int i, x, y;
    for (i = 0; i <= 8; i++) {
        float q[3], z, hw;
        q[0] = base[0]; q[1] = base[1] + h * (float)i / 8.0f; q[2] = base[2];
        if (!project(q, &x, &y, NULL)) continue;
        z = ((q[0] + g_corr[0]) * g_view[2] + (q[1] + g_corr[1]) * g_view[6] + (q[2] + g_corr[2]) * g_view[10] + g_view[14]) * g_proj[11];
        hw = w * 0.25f * g_proj[0] * (float)g_surfW / z;         /* half the width in px */
        if (hw < 0) hw = -hw;
        if ((float)x + hw >= 0 && (float)x - hw < (float)g_surfW && y >= 0 && y < g_surfH) return 1;
    }
    return 0;
}
static void overviewCollect(const float* pm) {
    int ci, k, near = -1;
    float best = 1e30f, base[3];
    g_npcAlive = 0;
    for (ci = 0; ci < g_nCache; ci++) {
        u8* e = g_cache[ci];
        float* m; float d = 0;
        u32 tag;
        if (IsBadReadPtr(e, 0x100)) continue;
        tag = *(u32*)(e + 0x14);
        if (tag == ENT_TAG_ITEM ? !g_radar || !g_radarItems : tag != ENT_TAG_NPC || F(e, NPC_HEALTH_OFS) <= 0.0f) continue;
        if (!(m = nodeMatrix(e))) continue;
        cacheBase(ci, m, base);
        if (tag == ENT_TAG_ITEM) { addMark(base, MK_ITEM, 0xFFFFE020); continue; }
        addMark(base, MK_NPC, 0xFFFF3030);
        g_npcAlive++;
        for (k = 0; k < 3; k++) d += (base[k] - pm[12 + k]) * (base[k] - pm[12 + k]);
        if (d < best) { best = d; near = ci; for (k = 0; k < 3; k++) g_nearPos[k] = base[k]; }
    }
    g_nearDist = near < 0 ? 0 : f_sqrt(best);
    g_nearSeen = near < 0 || inPicture(g_nearPos, g_cacheH[near], g_cacheW[near]);
}

/* ---- secrets ----
   [0x64FFBC] -> list, +0xA0 = number of zones, +0xA4 = pointers to them. A zone has an upright box (volume at +0x98, set up when +0x9C
   is not 0): x +0xB0 / +0xBC, y +0xA0 / +0xA4 (both equal = open to the top), z +0xB8 / +0xC4. Found = flag 0x20 at +0x80, or +0x130
   above 0. Read again every frame, the zones belong to the level. */
#define MAXSECRET  100
#define SECRET_COL 0xFF70D0FF
typedef struct { float b[2][3], mid[3], dist; int found, on, x, y; } Secret;      /* b = lowest / highest corner; on, x, y = centre in the picture */
static Secret g_sec[MAXSECRET];
static int    g_nSec;
static void secretsCollect(const float* pm) {
    static const u8 ofs[2][3] = { { 0xB0, 0xA0, 0xB8 }, { 0xBC, 0xA4, 0xC4 } };
    u8 *list, *z;
    int i, k, n;
    if (IsBadReadPtr((void*)ADDR_SECRETS_P, 4) || !(list = *(u8**)ADDR_SECRETS_P) || IsBadReadPtr(list + 0xA0, 4 + 4 * MAXSECRET)) return;
    n = *(int*)(list + 0xA0);
    if (n > MAXSECRET) return;
    for (i = 0; i < n; i++) {
        Secret* s = &g_sec[g_nSec];
        float d = 0;
        z = *(u8**)(list + 0xA4 + 4 * i);
        if (!z || IsBadReadPtr(z, 0x174) || *(u32*)(z + 0x98) != SECRET_VT || !*(u32*)(z + 0x9C)) continue;
        s->found = (*(u32*)(z + 0x80) & 0x20) || *(int*)(z + 0x130) > 0;
        if (s->found && !g_secFound) continue;
        for (k = 0; k < 3; k++) {
            float lo = F(z, ofs[0][k]), hi = F(z, ofs[1][k]);
            if (!(lo > -100000.0f && lo < 100000.0f && hi > -100000.0f && hi < 100000.0f)) break;
            if (hi < lo) { float t = lo; lo = hi; hi = t; }
            if (k == 1 && hi - lo < 0.0001f) hi = lo + 3.2f;
            s->b[0][k] = lo; s->b[1][k] = hi; s->mid[k] = (lo + hi) * 0.5f;
            d += (s->mid[k] - pm[12 + k]) * (s->mid[k] - pm[12 + k]);
        }
        if (k < 3) continue;
        s->dist = f_sqrt(d);
        if (g_radar) addMark(s->mid, MK_SECRET, s->found ? 0xFF909090 : SECRET_COL);
        g_nSec++;
    }
}

static void collectTargets(void* surf) {
    u8* e;
    u8* p = player();
    float* pm = p ? nodeMatrix(p) : NULL;
    int ci, n = 0, esp = g_esp || g_espItems || g_aimMode, menu = inGameMenu();
    int over = pm && (((g_radar || g_arrow) && !menu) || (g_enemyCnt && g_showHud && !g_mouseMenu));       /* only what is drawn */
    g_nt = 0; g_nMk = 0; g_nSec = 0; g_npcAlive = -1;
    pickCamera();
    if (!g_haveCam || !p) return;
    if (g_secrets && pm && !menu) secretsCollect(pm);
    if (!(esp || over || g_nWv)) return;
    if (g_frame - g_cacheFrame >= 10 || !s_eq(g_cacheLevel, g_curLevel)) rebuildCache();
    if (over) overviewCollect(pm);
    if (!esp) return;
    (void)surf;
    for (ci = 0; ci < g_nCache && g_nt < MAXT; ci++) {
        float* m;
        float base[3], head[3], mid[3], dB, dH, dM, hp = 0;
        int x0, y0, x1, y1, xm, ym, h, w, isItem, k;
        u32 tag;
        Target* t;
        e = g_cache[ci];
        if (IsBadReadPtr(e, 0x100)) continue;
        tag = *(u32*)(e + 0x14);
        isItem = tag == ENT_TAG_ITEM;
        if (tag != ENT_TAG_NPC && !(isItem && g_espItems)) continue;
        m = nodeMatrix(e);
        if (!m) continue;
        if (isItem && pm) {
            float dx = m[12] - pm[12], dy = m[13] - pm[13], dz = m[14] - pm[14];
            if (dx * dx + dy * dy + dz * dz > g_rangeItem * g_rangeItem) continue;
        }
        if (!isItem) {
            hp = F(e, NPC_HEALTH_OFS);
            if (hp <= 0.0f && !g_espDead) continue;
        }
        cacheBase(ci, m, base);
        for (k = 0; k < 3; k++) { head[k] = base[k]; mid[k] = base[k]; }
        head[1] += g_cacheH[ci];
        mid[1]  += isItem ? g_cacheH[ci] * 0.5f : g_cacheH[ci] * 0.65f;
        if (!project(base, &x0, &y0, &dB) || !project(head, &x1, &y1, &dH) || !project(mid, &xm, &ym, &dM)) continue;
        h = y0 - y1; if (h < 0) h = -h;
        if (h < 6) h = 6;
        w = (int)((float)h * g_cacheW[ci] / g_cacheH[ci]);
        t = &g_t[g_nt++];
        t->x = x0; t->y = y0; t->w = w; t->h = h; t->ax = xm; t->ay = ym;
        t->hp = hp; t->item = isItem; t->alive = isItem || hp > 0.0f; t->name = g_cacheName[ci]; t->sz = g_cacheSz[ci];
        for (k = 0; k < 3; k++) t->aim[k] = mid[k];
        t->dist = 0;
        if (pm) {
            float dx = base[0] - pm[12], dy = base[1] - pm[13], dz = base[2] - pm[14];
            t->dist = f_sqrt(dx * dx + dy * dy + dz * dz);
        }
        {   /* aim at the first point that is not behind a wall: chest, head, legs */
            float pts[3][3];
            int s;
            for (k = 0; k < 3; k++) pts[0][k] = pts[1][k] = pts[2][k] = base[k];
            pts[0][1] = mid[1]; pts[1][1] += g_cacheH[ci] * 0.9f; pts[2][1] += g_cacheH[ci] * 0.25f;
            s = losCached(e, pts, 3, isItem ? 12 : 3);
            t->vis = s >= 0 ? 1 : s == -1 ? 0 : -1;
            if (s > 0) for (k = 0; k < 3; k++) t->aim[k] = pts[s][k];
        }
        if (!isItem && t->alive) n++;
    }
    g_espCount = n;
}

/* ---- D3D drawing (pre-transformed vertices on the game's device) ---- */
typedef struct { float x, y, z, rhw; u32 c; } Vtx;
typedef HRESULT (WINAPI *PFN_Dev0)(void*);
typedef HRESULT (WINAPI *PFN_GetRS)(void*, u32, u32*);
typedef HRESULT (WINAPI *PFN_DrawPrim)(void*, u32, u32, void*, u32, u32);
typedef HRESULT (WINAPI *PFN_GetTex)(void*, u32, void**);
typedef HRESULT (WINAPI *PFN_SetTex)(void*, u32, void*);
typedef HRESULT (WINAPI *PFN_GetTSS)(void*, u32, u32, u32*);
typedef HRESULT (WINAPI *PFN_SetTSS)(void*, u32, u32, u32);
#define MAXV 4096
#define MAXTV 24576                           /* room for MAXMARK radar marks of 18 corners each + disc, arrow, wave display */
static Vtx g_lv[MAXV]; static int g_nlv;      /* line list */
static Vtx g_tv[MAXTV]; static int g_ntv;     /* triangle list (overview: radar, arrow, wave display) */

static void addLineV(float x0, float y0, float x1, float y1, u32 c) {
    if (g_nlv + 2 > MAXV) return;
    g_lv[g_nlv].x = x0; g_lv[g_nlv].y = y0; g_lv[g_nlv].z = 0; g_lv[g_nlv].rhw = 1; g_lv[g_nlv].c = c; g_nlv++;
    g_lv[g_nlv].x = x1; g_lv[g_nlv].y = y1; g_lv[g_nlv].z = 0; g_lv[g_nlv].rhw = 1; g_lv[g_nlv].c = c; g_nlv++;
}
static void addRectV(float x0, float y0, float x1, float y1, u32 c, int thick) {
    int k;
    for (k = 0; k < thick; k++) {
        addLineV(x0 - k, y0 - k, x1 + k, y0 - k, c); addLineV(x1 + k, y0 - k, x1 + k, y1 + k, c);
        addLineV(x1 + k, y1 + k, x0 - k, y1 + k, c); addLineV(x0 - k, y1 + k, x0 - k, y0 - k, c);
    }
}

static const u32 g_rsList[] = { 7 /*ZENABLE*/, 14 /*ZWRITE*/, 27 /*ALPHABLEND*/, 28 /*FOG*/, 22 /*CULL*/, 15 /*ALPHATEST*/, 8 /*FILLMODE*/, 19 /*SRCBLEND*/, 20 /*DESTBLEND*/, 52 /*STENCIL*/ };
static const u32 g_rsSet[]  = { 0, 0, 0, 0, 1, 0, 3, 5, 6, 0 };
#define NRS 10

static void d3dFlush(void) {
    void* dev = g_devFrame;
    void** vt;
    u32 save[NRS], ts[4];
    void* tex = NULL;
    int i;
    if (!dev || (!g_nlv && !g_ntv)) return;
    vt = *(void***)dev;
    if (((PFN_Dev0)vt[5])(dev) != 0) return;                       /* BeginScene */
    for (i = 0; i < NRS; i++) { save[i] = 0; ((PFN_GetRS)vt[21])(dev, g_rsList[i], &save[i]); ((PFN_SetRenderState)o_SetRenderState ? (void)o_SetRenderState(dev, g_rsList[i], g_rsSet[i]) : (void)((PFN_SetRenderState)vt[20])(dev, g_rsList[i], g_rsSet[i])); }
    ((PFN_GetTex)vt[34])(dev, 0, &tex);
    ((PFN_SetTex)vt[35])(dev, 0, NULL);
    ((PFN_GetTSS)vt[36])(dev, 0, 1, &ts[0]); ((PFN_GetTSS)vt[36])(dev, 0, 2, &ts[1]);
    ((PFN_GetTSS)vt[36])(dev, 0, 4, &ts[2]); ((PFN_GetTSS)vt[36])(dev, 0, 5, &ts[3]);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, 2 /*SELECTARG1*/); ((PFN_SetTSS)vt[37])(dev, 0, 2, 0 /*DIFFUSE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, 2); ((PFN_SetTSS)vt[37])(dev, 0, 5, 0);
    if (g_ntv) {
        if (o_SetRenderState) o_SetRenderState(dev, 27, 1);          /* alpha blend for translucent fills */
        ((PFN_DrawPrim)vt[25])(dev, 4 /*TRIANGLELIST*/, 0x44 /*XYZRHW|DIFFUSE*/, g_tv, (u32)g_ntv, 0);
        if (o_SetRenderState) o_SetRenderState(dev, 27, 0);
    }
    if (g_nlv) ((PFN_DrawPrim)vt[25])(dev, 2 /*LINELIST*/, 0x44, g_lv, (u32)g_nlv, 0);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, ts[0]); ((PFN_SetTSS)vt[37])(dev, 0, 2, ts[1]);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, ts[2]); ((PFN_SetTSS)vt[37])(dev, 0, 5, ts[3]);
    ((PFN_SetTex)vt[35])(dev, 0, tex);
    if (tex) ((PFN_Release)(*(void***)tex)[2])(tex);
    for (i = 0; i < NRS; i++) { if (o_SetRenderState) o_SetRenderState(dev, g_rsList[i], save[i]); }
    ((PFN_Dev0)vt[6])(dev);                                         /* EndScene */
}

static void espGeometry(void) {
    int i;
    if (g_aimMode) {
        float r = g_aimRadius, cx = (float)(g_surfW / 2), cy = (float)(g_surfH / 2), a0, a1;
        for (i = 0; i < 48; i++) {
            a0 = (float)i * (2 * PI_F / 48); a1 = (float)(i + 1) * (2 * PI_F / 48);
            addLineV(cx + r * f_cos(a0), cy + r * f_sin(a0), cx + r * f_cos(a1), cy + r * f_sin(a1), 0x80C0C0C0);
        }
    }
    if (g_esp || g_espItems) for (i = 0; i < g_nt; i++) {
        Target* t = &g_t[i];
        if (t->item ? !g_espItems : !g_esp) continue;
        if (!t->item && g_rangeNpc < 999.0f && t->dist > g_rangeNpc && i != g_aimTarget) continue;
        u32 c = t->vis == 0 ? 0xFF909090 : t->item ? 0xFFFFFF00 : !t->alive ? 0xFF606060 : 0xFFFF2020;     /* grey = behind a wall */
        int thick = t->item || t->vis == 0 ? 1 : 2;
        if (g_mouseMenu && g_menuPage == PG_BOXES && g_boxSel >= 0 && t->sz == g_boxSel) { c = 0xFF00FFFF; thick = 3; }
        if (i == g_aimTarget) { c = 0xFFFFFF00; thick = 3; }
        addRectV((float)(t->x - t->w / 2), (float)(t->y - t->h), (float)(t->x + t->w / 2), (float)t->y, c, thick);
    }
}

/* line cut off at the borders of the picture, its ends may be far outside; thick = 1 or 2 px */
static void addLineClip(float x0, float y0, float x1, float y1, u32 c, int thick) {
    float dx = x1 - x0, dy = y1 - y0, t0 = 0, t1 = 1, p, q;
    int k;
    for (k = 0; k < 4; k++) {                                    /* left, right, top, bottom */
        p = k == 0 ? -dx : k == 1 ? dx : k == 2 ? -dy : dy;
        q = k == 0 ? x0 : k == 1 ? (float)g_surfW - x0 : k == 2 ? y0 : (float)g_surfH - y0;
        if (p == 0) { if (q < 0) return; continue; }
        q /= p;
        if (p < 0) { if (q > t0) t0 = q; } else if (q < t1) t1 = q;
    }
    if (!(t0 < t1)) return;
    x1 = x0 + dx * t1; y1 = y0 + dy * t1; x0 += dx * t0; y0 += dy * t0;
    addLineV(x0, y0, x1, y1, c);
    if (thick < 2) return;
    if ((dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy)) addLineV(x0, y0 + 1, x1, y1 + 1, c); else addLineV(x0 + 1, y0, x1 + 1, y1, c);
}
/* secrets: the edges of the box, or a small diamond at its centre when a part of the box is behind the camera */
static void secretGeometry(void) {
    int i, j, k;
    for (i = 0; i < g_nSec; i++) {
        Secret* s = &g_sec[i];
        u32 c = s->found ? 0xFF909090 : SECRET_COL;
        int x[8], y[8], front = 0, th = s->found ? 1 : 2;
        s->on = project(s->mid, &s->x, &s->y, NULL);
        if (g_nlv >= MAXV / 2) continue;                         /* the other half is for the ESP boxes */
        for (k = 0; k < 8; k++) {
            float q[3];
            for (j = 0; j < 3; j++) q[j] = s->b[k >> j & 1][j];
            x[k] = 0x7FFFFFFF;                                   /* stays like this only when the point is behind the camera */
            project(q, &x[k], &y[k], NULL);
            if (x[k] != 0x7FFFFFFF) front++;
        }
        if (front == 8) {
            for (k = 0; k < 8; k++) for (j = 1; j < 8; j <<= 1)
                if (!(k & j)) addLineClip((float)x[k], (float)y[k], (float)x[k | j], (float)y[k | j], c, th);
        } else if (s->on) {
            float cx = (float)s->x, cy = (float)s->y, d = (float)(g_surfH / 90 + 1);
            addLineClip(cx, cy - d, cx + d, cy, c, th); addLineClip(cx + d, cy, cx, cy + d, c, th);
            addLineClip(cx, cy + d, cx - d, cy, c, th); addLineClip(cx - d, cy, cx, cy - d, c, th);
        }
    }
}

/* ---- text via a system-memory surface + colour-key blit (no read-back of the frame) ---- */
#define TXT_W 800
#define TXT_H 900
#define LBL_W 256
#define LBL_ROWS 64
static void* g_txt;  static void* g_lbl;  static void* g_cur;
static u32   g_key;  static int g_offFail;

static void* makeSysSurface(int w, int h) {
    u32 d[31];
    void* s = NULL;
    int i;
    if (!g_dd || !o_CreateSurface) return NULL;
    for (i = 0; i < 31; i++) d[i] = 0;
    d[0] = 124; d[1] = 0x1 | 0x2 | 0x4;                 /* CAPS | HEIGHT | WIDTH */
    d[2] = (u32)h; d[3] = (u32)w;
    d[26] = 0x40 | 0x800;                              /* ddsCaps: OFFSCREENPLAIN | SYSTEMMEMORY */
    if (o_CreateSurface(g_dd, d, &s, NULL) != 0) return NULL;
    /* colour key = magenta in this surface's pixel format */
    for (i = 0; i < 31; i++) d[i] = 0;
    d[0] = 124;
    if (((PFN_GetSurfDesc)(*(void***)s)[22])(s, d) == 0) g_key = d[22] | d[24];   /* R mask | B mask */
    {
        u32 ck[2]; ck[0] = ck[1] = g_key;
        ((HRESULT (WINAPI *)(void*, u32, void*))(*(void***)s)[29])(s, 0x8 /*DDCKEY_SRCBLT*/, ck);
    }
    return s;
}

static void fillSurf(void* s, int x0, int y0, int x1, int y1, u32 color) {
    u32 fx[25], r[4];
    int i;
    for (i = 0; i < 25; i++) fx[i] = 0;
    fx[0] = 100; fx[20] = color;                       /* DDBLTFX.dwFillColor */
    r[0] = (u32)x0; r[1] = (u32)y0; r[2] = (u32)x1; r[3] = (u32)y1;
    o_Blt(s, r, NULL, NULL, 0x400 /*COLORFILL*/ | 0x1000000 /*WAIT*/, fx);
}

static void blitKeyed(void* dst, void* src, int sx, int sy, int w, int h, int dx, int dy) {
    u32 sr[4], dr[4];
    if (dx < 0) { sx -= dx; w += dx; dx = 0; }
    if (dy < 0) { sy -= dy; h += dy; dy = 0; }
    if (dx + w > g_surfW) w = g_surfW - dx;
    if (dy + h > g_surfH) h = g_surfH - dy;
    if (w <= 0 || h <= 0) return;
    sr[0] = (u32)sx; sr[1] = (u32)sy; sr[2] = (u32)(sx + w); sr[3] = (u32)(sy + h);
    dr[0] = (u32)dx; dr[1] = (u32)dy; dr[2] = (u32)(dx + w); dr[3] = (u32)(dy + h);
    o_Blt(dst, dr, src, sr, 0x8000 /*KEYSRC*/ | 0x1000000 /*WAIT*/, NULL);
}

static void ensureSurfaces(void) {
    if (g_offFail || (g_txt && g_lbl && g_cur)) return;
    if (!g_txt) g_txt = makeSysSurface(TXT_W, TXT_H);
    if (!g_lbl) g_lbl = makeSysSurface(LBL_W, LBL_ROWS * 16);
    if (!g_cur) {
        g_cur = makeSysSurface(16, 24);
        if (g_cur) {
            void* dc = NULL;
            fillSurf(g_cur, 0, 0, 16, 24, g_key);
            if (((PFN_GetDC)(*(void***)g_cur)[17])(g_cur, &dc) == 0 && dc) {
                int pt[14];
                void* ob; void* op;
                if (!g_brCur) { g_brCur = CreateSolidBrush(0x00FFFFFF); g_penCur = CreatePen(0, 1, 0x00000000); }
                ob = SelectObject(dc, g_brCur); op = SelectObject(dc, g_penCur);
                pt[0] = 0; pt[1] = 0; pt[2] = 0; pt[3] = 17; pt[4] = 4; pt[5] = 13; pt[6] = 8; pt[7] = 20;
                pt[8] = 10; pt[9] = 19; pt[10] = 7; pt[11] = 12; pt[12] = 12; pt[13] = 12;
                Polygon(dc, pt, 7);
                SelectObject(dc, ob); SelectObject(dc, op);
                ((PFN_ReleaseDC)(*(void***)g_cur)[26])(g_cur, dc);
            }
        }
    }
    if (!g_txt) g_offFail = 1;
}

/* ESP labels: one row per label in g_lbl, one small keyed blit each */
static void drawLabels(void* target) {
    void* dc = NULL;
    int i, row = 0, rows[LBL_ROWS], tx[LBL_ROWS], ty[LBL_ROWS], tw[LBL_ROWS];
    char t[64], hx[16];
    if (!g_lbl || !(g_esp || g_espItems) || !g_nt) return;
    fillSurf(g_lbl, 0, 0, LBL_W, LBL_ROWS * 16, g_key);
    if (((PFN_GetDC)(*(void***)g_lbl)[17])(g_lbl, &dc) != 0 || !dc) return;
    SelectObject(dc, g_font);
    SetBkMode(dc, 1);
    for (i = 0; i < g_nt && row < LBL_ROWS; i++) {
        Target* tg = &g_t[i];
        int sz[2];
        t[0] = 0;
        if (tg->item ? !g_espItems : !g_esp) continue;
        if (!tg->item) { if (tg->name[0]) { s_cpy(t, tg->name); s_cat(t, " "); } s_flt(hx, tg->hp); s_cat(t, hx); s_cat(t, " "); }
        s_dec(hx, (u32)tg->dist); s_cat(t, hx); s_cat(t, "m");
        drawLine(dc, 0, row * 16, t, tg->vis == 0 ? 0x00A0A0A0 : tg->item ? 0x0000FFFF : !tg->alive ? 0x00707070 : 0x004040FF);
        sz[0] = sz[1] = 0;
        GetTextExtentPoint32A(dc, t, s_len(t), sz);
        rows[row] = row; tx[row] = tg->x - tg->w / 2; ty[row] = tg->y - tg->h - 16;
        tw[row] = sz[0] + 2 > LBL_W ? LBL_W : sz[0] + 2;
        row++;
    }
    ((PFN_ReleaseDC)(*(void***)g_lbl)[26])(g_lbl, dc);
    for (i = 0; i < row; i++) blitKeyed(target, g_lbl, 0, rows[i] * 16, tw[i], 16, tx[i], ty[i]);
}

/* ---- GPU text: font atlas texture 1024x512, ASCII 32..127:
   normal font 16x6 cells of 20x20 px at (0,0), menu font (size g_bigPx, smoothed) 16x6 cells of g_bigCell px at (0,128) ---- */
typedef struct { float x, y, z, rhw; u32 c; float u, v; } TVtx;
#define MAXQ 48000
#define MAXQ_LBL 24000      /* ESP labels: the rest is kept for the menu */
static TVtx  g_qv[MAXQ]; static int g_nqv, g_qMax = MAXQ;     /* text quads (triangle list) */
static Vtx   g_bv[1536]; static int g_nbv;     /* background triangles of the panel */
static Vtx   g_cv[64];   static int g_ncv;     /* cursor triangles (drawn last) */
static int g_nlvEsp, g_nqvEsp;                 /* lines / text up to here belong to the ESP (below the panel) */
static int g_nqvOver;                          /* text from g_nqvEsp up to here belongs to the overview (between ESP and panel) */
static int g_cw = 8, g_cwBig = 9, g_bigText;   /* g_bigText: qText uses the menu font */
static int g_bigPx, g_bigWant = 17, g_bigCell = 21;
static void* g_fontBig;
#define ATLAS_W 1024
#define ATLAS_H 512
#define SMALL_CELL 20       /* Consolas 15 px is 18 px high; 16 px cells showed bits of the letters above */

/* both fonts in white on black */
static void atlasText(void* dc) {
    int i, sz[2];
    char ch[2];
    void* old;
    if (!g_font) g_font = CreateFontA(-15, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 3, 0x31, "Consolas");
    if (g_fontBig && g_bigPx != g_bigWant) { DeleteObject(g_fontBig); g_fontBig = NULL; }
    g_bigPx = g_bigWant; g_bigCell = g_bigPx * 6 / 5 + 1;        /* up to 34 px: 41 px cells */
    if (!g_fontBig) g_fontBig = CreateFontA(-g_bigPx, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 4 /*ANTIALIASED*/, 0x31, "Consolas");
    old = SelectObject(dc, g_font);
    SetBkMode(dc, 1);
    SetTextColor(dc, 0x00FFFFFF);
    sz[0] = sz[1] = 0;
    GetTextExtentPoint32A(dc, "M", 1, sz);
    if (sz[0] >= 4 && sz[0] <= 16) g_cw = sz[0];
    ch[1] = 0;
    for (i = 32; i < 128; i++) { ch[0] = (char)i; TextOutA(dc, ((i - 32) % 16) * SMALL_CELL, ((i - 32) / 16) * SMALL_CELL, ch, 1); }
    if (g_fontBig) {
        SelectObject(dc, g_fontBig);
        sz[0] = sz[1] = 0;
        GetTextExtentPoint32A(dc, "M", 1, sz);
        if (sz[0] >= 4 && sz[0] <= g_bigCell) g_cwBig = sz[0];
        for (i = 32; i < 128; i++) { ch[0] = (char)i; TextOutA(dc, ((i - 32) % 16) * g_bigCell, 128 + ((i - 32) / 16) * g_bigCell, ch, 1); }
    }
    SelectObject(dc, old);
}

static void buildFont(void) {
    void* tmp; void* dc = NULL; u32 d[31], t[31];
    int i, x, y, bpp, pitch, tpitch, tbpp;
    u8* src; u8* dst;
    if (g_fontTex && g_fontDD == g_dd) {
        int lost = ((HRESULT (WINAPI *)(void*))(*(void***)g_fontTex)[24])(g_fontTex) != 0;
        if (lost || g_bigPx != g_bigWant) {
            logEv(lost ? "Schrift-Textur verloren - wird neu erstellt" : "Neue Menuegroesse", lost ? NOVAL : (u32)g_bigWant);   /* same DirectDraw object: safe to release */
            ((PFN_Release)(*(void***)g_fontTex)[2])(g_fontTex);
            g_fontTex = NULL;
        }
    }
    if (g_fontFail || (g_fontTex && g_fontDD == g_dd) || !g_dd) return;
    if (g_fontTex) { g_fontTex = NULL; }          /* belonged to an older DirectDraw object: do not touch it */
    logEv("Schrift-Textur wird erstellt", NOVAL);
    tmp = makeSysSurface(ATLAS_W, ATLAS_H);
    if (!tmp) { g_fontFail = 1; return; }
    fillSurf(tmp, 0, 0, ATLAS_W, ATLAS_H, 0);
    if (((PFN_GetDC)(*(void***)tmp)[17])(tmp, &dc) == 0 && dc) {
        atlasText(dc);
        ((PFN_ReleaseDC)(*(void***)tmp)[26])(tmp, dc);
    } else {                                     /* no text yet: try again next frame, give up after a while */
        static int tries;
        ((PFN_Release)(*(void***)tmp)[2])(tmp);
        if (++tries > 20) g_fontFail = 1;
        return;
    }
    /* texture: plain video-memory surface ARGB8888, fallback ARGB4444. Not D3D-managed: a managed texture
       is tied to the game's Direct3D object, which the game destroys on alt-tab (crash in d3dim). */
    for (i = 0; i < 2 && !g_fontTex; i++) {
        for (x = 0; x < 31; x++) t[x] = 0;
        t[0] = 124; t[1] = 0x1 | 0x2 | 0x4 | 0x1000;   /* CAPS|HEIGHT|WIDTH|PIXELFORMAT */
        t[2] = ATLAS_H; t[3] = ATLAS_W;
        t[18] = 32; t[19] = 0x40 | 0x1;                 /* DDPF_RGB | DDPF_ALPHAPIXELS */
        if (i == 0) { t[21] = 32; t[22] = 0xFF0000; t[23] = 0xFF00; t[24] = 0xFF; t[25] = 0xFF000000; }
        else        { t[21] = 16; t[22] = 0x0F00;   t[23] = 0x00F0; t[24] = 0x0F; t[25] = 0xF000; }
        t[26] = 0x1000 | 0x4000;                        /* DDSCAPS_TEXTURE | DDSCAPS_VIDEOMEMORY */
        t[27] = 0;
        if (o_CreateSurface(g_dd, t, &g_fontTex, NULL) != 0) g_fontTex = NULL;
    }
    if (!g_fontTex) { ((PFN_Release)(*(void***)tmp)[2])(tmp); g_fontFail = 1; return; }
    for (x = 0; x < 31; x++) { d[x] = 0; t[x] = 0; }
    d[0] = 124; t[0] = 124;
    if (((PFN_Lock)(*(void***)tmp)[25])(tmp, NULL, d, 0x1, NULL) == 0) {
        if (((PFN_Lock)(*(void***)g_fontTex)[25])(g_fontTex, NULL, t, 0x1, NULL) == 0) {
            src = (u8*)d[9]; pitch = (int)d[4]; bpp = (int)d[21] / 8;
            dst = (u8*)t[9]; tpitch = (int)t[4]; tbpp = (int)t[21] / 8;
            for (y = 0; y < ATLAS_H; y++) for (x = 0; x < ATLAS_W; x++) {     /* white text: any channel = coverage */
                u8* sp = src + y * pitch + x * bpp;
                u32 a = bpp == 2 ? (u32)(*(unsigned short*)sp & 0x1F) * 255 / 31 : sp[0];
                if (tbpp == 4) *(u32*)(dst + y * tpitch + x * 4) = a << 24 | 0x00FFFFFF;
                else *(unsigned short*)(dst + y * tpitch + x * 2) = (unsigned short)((a >> 4) << 12 | 0x0FFF);
            }
            ((PFN_Unlock)(*(void***)g_fontTex)[32])(g_fontTex, NULL);
        }
        ((PFN_Unlock)(*(void***)tmp)[32])(tmp, NULL);
    }
    ((PFN_Release)(*(void***)tmp)[2])(tmp);
    g_fontDD = g_dd;
}

static void qText(float x, float y, const char* str, u32 c) {
    int cs = g_bigText ? g_bigCell : SMALL_CELL, cw = g_bigText ? g_cwBig : g_cw, oy = g_bigText ? 128 : 0;
    for (; *str && g_nqv + 6 <= g_qMax; str++, x += (float)cw) {
        int ch = (u8)*str, col, row;
        float u0, v0, u1, v1, x0 = x - 0.5f, y0 = y - 0.5f, x1 = x0 + (float)cw, y1 = y0 + (float)cs;
        TVtx* q = &g_qv[g_nqv];
        if (ch < 33 || ch > 127) continue;
        col = (ch - 32) % 16; row = (ch - 32) / 16;
        u0 = (float)(col * cs) / (float)ATLAS_W; u1 = (float)(col * cs + cw) / (float)ATLAS_W;
        v0 = (float)(oy + row * cs) / (float)ATLAS_H; v1 = (float)(oy + row * cs + cs) / (float)ATLAS_H;
        q[0].x = x0; q[0].y = y0; q[0].u = u0; q[0].v = v0;
        q[1].x = x1; q[1].y = y0; q[1].u = u1; q[1].v = v0;
        q[2].x = x0; q[2].y = y1; q[2].u = u0; q[2].v = v1;
        q[3] = q[1];
        q[4].x = x1; q[4].y = y1; q[4].u = u1; q[4].v = v1;
        q[5] = q[2];
        { int k; for (k = 0; k < 6; k++) { q[k].z = 0; q[k].rhw = 1; q[k].c = c; } }
        g_nqv += 6;
    }
}
/* text with 1 px black shadow; colour given as GDI BGR -> convert to ARGB */
static void qTextS(float x, float y, const char* str, u32 bgr) {
    u32 argb = 0xFF000000 | ((bgr & 0xFF) << 16) | (bgr & 0xFF00) | ((bgr >> 16) & 0xFF);
    qText(x + 1, y + 1, str, 0xFF000000);
    qText(x, y, str, argb);
}
static void addQuadV(Vtx* arr, int* n, int max, float x0, float y0, float x1, float y1, u32 c) {
    Vtx v[6]; int k;
    if (*n + 6 > max) return;
    v[0].x = x0; v[0].y = y0; v[1].x = x1; v[1].y = y0; v[2].x = x0; v[2].y = y1;
    v[3].x = x1; v[3].y = y0; v[4].x = x1; v[4].y = y1; v[5].x = x0; v[5].y = y1;
    for (k = 0; k < 6; k++) { v[k].z = 0; v[k].rhw = 1; v[k].c = c; arr[(*n)++] = v[k]; }
}

/* untextured: colour = diffuse; textured: texture alpha * diffuse */
static void passPlain(void* dev, void** vt) {
    ((PFN_SetTex)vt[35])(dev, 0, NULL);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, 2); ((PFN_SetTSS)vt[37])(dev, 0, 2, 0);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, 2); ((PFN_SetTSS)vt[37])(dev, 0, 5, 0);
}
static void passText(void* dev, void** vt, int from, int to) {
    if (to <= from || !g_fontTex) return;
    ((PFN_SetTex)vt[35])(dev, 0, g_fontTex);
    ((PFN_SetTSS)vt[37])(dev, 0, 1, 4 /*MODULATE*/); ((PFN_SetTSS)vt[37])(dev, 0, 2, 2 /*TEXTURE*/); ((PFN_SetTSS)vt[37])(dev, 0, 3, 0 /*DIFFUSE*/);
    ((PFN_SetTSS)vt[37])(dev, 0, 4, 4);               ((PFN_SetTSS)vt[37])(dev, 0, 5, 2);             ((PFN_SetTSS)vt[37])(dev, 0, 6, 0);
    ((PFN_SetTSS)vt[37])(dev, 0, 16, 1 /*POINT*/); ((PFN_SetTSS)vt[37])(dev, 0, 17, 1); ((PFN_SetTSS)vt[37])(dev, 0, 18, 1 /*NONE*/);
    if (g_trace) logEv("   Text zeichnen, Textur", (u32)g_fontTex);
    ((PFN_DrawPrim)vt[25])(dev, 4, 0x144 /*XYZRHW|DIFFUSE|TEX1*/, g_qv + from, (u32)(to - from), 0);
    if (g_trace) logEv("   Text gezeichnet", NOVAL);
    passPlain(dev, vt);
}
/* full GPU pass: ESP, panel, text, cursor */
static void d3dFlushAll(void) {
    void* dev = g_devFrame;
    void** vt;
    static const u32 tssList[] = { 1, 2, 3, 4, 5, 6, 16, 17, 18 };
    u32 save[NRS], ts[9], ts1;
    void* tex = NULL;
    int i;
    if (!dev || (!g_nlv && !g_ntv && !g_nqv && !g_nbv && !g_ncv)) return;
    vt = *(void***)dev;
    if (g_trace) logEv("   BeginScene, Device", (u32)dev);
    if (((PFN_Dev0)vt[5])(dev) != 0) { if (g_trace) logEv("   BeginScene fehlgeschlagen", NOVAL); return; }
    for (i = 0; i < NRS; i++) { save[i] = 0; ((PFN_GetRS)vt[21])(dev, g_rsList[i], &save[i]); if (o_SetRenderState) o_SetRenderState(dev, g_rsList[i], g_rsSet[i]); }
    if (g_trace) logEv("   Renderstates gesetzt", NOVAL);
    ((PFN_GetTex)vt[34])(dev, 0, &tex);
    for (i = 0; i < 9; i++) ((PFN_GetTSS)vt[36])(dev, 0, tssList[i], &ts[i]);
    ((PFN_GetTSS)vt[36])(dev, 1, 1, &ts1);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, 1 /*DISABLE*/);
    passPlain(dev, vt);
    if (o_SetRenderState) o_SetRenderState(dev, 27, 1);
    /* ESP first, then the overview, the panel above them, the cursor last */
    if (g_nlvEsp) ((PFN_DrawPrim)vt[25])(dev, 2, 0x44, g_lv, (u32)g_nlvEsp, 0);
    passText(dev, vt, 0, g_nqvEsp);
    if (g_ntv) ((PFN_DrawPrim)vt[25])(dev, 4, 0x44, g_tv, (u32)g_ntv, 0);
    passText(dev, vt, g_nqvEsp, g_nqvOver);
    if (g_nbv) ((PFN_DrawPrim)vt[25])(dev, 4, 0x44, g_bv, (u32)g_nbv, 0);
    passText(dev, vt, g_nqvOver, g_nqv);
    if (g_ncv) ((PFN_DrawPrim)vt[25])(dev, 4, 0x44, g_cv, (u32)g_ncv, 0);
    if (g_nlv > g_nlvEsp) ((PFN_DrawPrim)vt[25])(dev, 2, 0x44, g_lv + g_nlvEsp, (u32)(g_nlv - g_nlvEsp), 0);
    /* restore */
    for (i = 0; i < 9; i++) ((PFN_SetTSS)vt[37])(dev, 0, tssList[i], ts[i]);
    ((PFN_SetTSS)vt[37])(dev, 1, 1, ts1);
    ((PFN_SetTex)vt[35])(dev, 0, tex);
    if (tex) ((PFN_Release)(*(void***)tex)[2])(tex);
    for (i = 0; i < NRS; i++) if (o_SetRenderState) o_SetRenderState(dev, g_rsList[i], save[i]);
    ((PFN_Dev0)vt[6])(dev);
}

static void cursorGeometry(void) {
    /* arrow: two triangles (head) + stem quad, white with dark outline via lines; grows with the menu font */
    static const u8 pt[9][2] = { { 0, 0 }, { 12, 12 }, { 0, 17 }, { 4, 12 }, { 7, 12 }, { 10, 19 }, { 4, 12 }, { 10, 19 }, { 7, 20 } };
    float x = (float)g_curX, y = (float)g_curY, f = g_bigPx > 17 ? (float)g_bigPx / 17.0f : 1.0f;
    Vtx* v = g_cv; int k;
    for (k = 0; k < 9; k++) { v[k].x = x + f * pt[k][0]; v[k].y = y + f * pt[k][1]; v[k].z = 0; v[k].rhw = 1; v[k].c = 0xFFFFFFFF; }
    g_ncv = 9;
    addLineV(x, y, x + 12 * f, y + 12 * f, 0xFF000000); addLineV(x, y, x, y + 17 * f, 0xFF000000);
    addLineV(x, y + 17 * f, x + 4 * f, y + 12 * f, 0xFF000000);
}

/* ---- aimbot: rotate the player's scene node (yaw) and pitch field toward the target ---- */
static void aimbot(void) {
    u8* p = player();
    float* m;
    int i, best = -1, cx = g_surfW / 2, cy = g_surfH / 2, r = (int)g_aimRadius;
    float bestD = 1e30f, d[3], yaw, pitch, cyaw, cpitch, dyaw, dpitch, s, sy, cyw, sp, cp;
    g_aimTarget = -1;
    if (!g_aimMode || !p || !g_haveCam || g_mouseMenu || !gameHasFocus()) return;
    if (g_aimMode == 1 && !g_lmbDown && !keyDown(0x01 /*VK_LBUTTON*/)) return;
    if (!(m = nodeMatrix(p))) return;
    for (i = 0; i < g_nt; i++) {
        Target* t = &g_t[i];
        float dx = (float)(t->ax - cx), dy = (float)(t->ay - cy), dd = dx * dx + dy * dy;
        if (t->item || !t->alive || t->vis == 0) continue;      /* never through walls */
        if (g_aimInRange && g_rangeNpc < 999.0f && t->dist > g_rangeNpc) continue;
        if (dd > (float)(r * r)) continue;
        if (dd < bestD) { bestD = dd; best = i; }
    }
    if (best < 0) return;
    g_aimTarget = best;
    for (i = 0; i < 3; i++) d[i] = g_t[best].aim[i] + g_corr[i] - g_cam[i];
    yaw = f_atan2(d[0], d[2]);
    pitch = f_atan2(d[1], f_sqrt(d[0] * d[0] + d[2] * d[2]));
    cyaw = f_atan2(m[8], m[10]);
    cpitch = f_atan2(m[9], f_sqrt(m[8] * m[8] + m[10] * m[10]));
    dyaw = yaw - cyaw;
    while (dyaw > PI_F) dyaw -= 2 * PI_F;
    while (dyaw < -PI_F) dyaw += 2 * PI_F;
    dpitch = pitch - cpitch;
    s = g_aimSpeed;
    yaw = cyaw + dyaw * s; pitch = cpitch + dpitch * s;
    if (pitch > 1.5f) pitch = 1.5f;
    if (pitch < -1.5f) pitch = -1.5f;
    sy = f_sin(yaw); cyw = f_cos(yaw); sp = f_sin(pitch); cp = f_cos(pitch);
    m[0] = cyw;      m[1] = 0;   m[2] = -sy;          /* right */
    m[8] = sy * cp;  m[9] = sp;  m[10] = cyw * cp;    /* forward */
    m[4] = m[9] * m[2] - m[10] * m[1];                /* up = forward x right */
    m[5] = m[10] * m[0] - m[8] * m[2];
    m[6] = m[8] * m[1] - m[9] * m[0];
    F(p, PLR_PITCH_OFS) = 90.0f - pitch * (180.0f / PI_F);
}

/* ================================================================ */
/* overlay drawing                                                   */

/* ---- lines of the menu / compact HUD ---- */
#define C_WHITE  0x00FFFFFF     /* colours are GDI BGR */
#define C_GREY   0x00A0A0A0
#define C_DIM    0x00808080
#define C_GREEN  0x0050F050
#define C_YELLOW 0x0000FFFF
#define C_ORANGE 0x0000A5FF
#define C_HEAD   0x00FFC070
static int g_rowC;                               /* next free line of the page area */
static MLine* addL(int pane, int row, u32 col, int act) {
    MLine* l = &g_ln[g_nl < MAXL ? g_nl++ : MAXL];
    l->act = act; l->row = row; l->pane = (u8)pane; l->head = l->sl = 0;
    l->col = l->vcol = col; l->kcol = C_GREY;
    l->txt[0] = l->val[0] = l->key[0] = 0;
    return l;
}
static char*  addLine(u32 col) { return addL(PN_FULL, g_nl, col, ACT_NONE)->txt; }        /* compact HUD */
static MLine* pageLine(u32 col, int act) { return addL(PN_PAGE, g_rowC++, col, act); }
static void   pageHint(const char* s, u32 col) { s_cpy(pageLine(col, ACT_NONE)->txt, s); }

static void padTo(char* l, int col) { int n = s_len(l); while (n < col) l[n++] = ' '; l[n] = 0; }

/* text columns of the menu: categories 1..19, page 22..92 */
#define SB_COL  1
#define SB_LEN  18
#define PG_COL  22
#define PG_LEN  71
#define VAL_COL (PG_COL + 32)                    /* value column; sliders: bar, then the value */
#define SL_LEN  14
#define SLV_COL (VAL_COL + SL_LEN + 1)
static void addItemLine(int id) {
    const Item* it = &g_items[id];
    MLine* l;
    int on = itemState(id), i;
    if (it->type == T_HEADER) {
        if (g_rowC > 1) g_rowC++;
        l = pageLine(C_HEAD, ACT_NONE); l->head = 1;
        s_cpy(l->txt, itemLabel(id));
        return;
    }
    l = pageLine(C_WHITE, id);
    s_cpy(l->txt, itemLabel(id));
    itemValue(id, l->val);
    if (on) l->vcol = C_GREEN;
    if (it->type == T_TOGGLE) { s_cpy(l->val, on ? TR("AN", "ON") : TR("AUS", "OFF")); if (!on) l->vcol = C_DIM; }
    else if (it->type == T_CYCLE) { char v[48]; s_cpy(v, l->val); s_cpy(l->val, "< "); s_cat(l->val, v); s_cat(l->val, " >"); }
    else if (it->type == T_PAGE) { s_cpy(l->val, ">"); l->vcol = C_GREY; }
    else if (it->type == T_SLIDER) { l->sl = 1; l->frac = sliderFrac(id); }
    itemKeyText(id, l->key);
    i = PG_LEN - 32 - s_len(l->key) - 1;                        /* long value and long key name: shorten the value */
    if (!l->sl && l->key[0] && s_len(l->val) > i && i > 2) s_cpy(l->val + i - 2, "..");
}
static void addKeyLine(int id) {
    const char* c = keyClash(id, g_bkey[id]);
    MLine* l = pageLine(C_WHITE, ACT_KEY + id);
    s_cpy(l->txt, bindLabel(id));
    if (id == g_capId) { s_cpy(l->val, TR("[ Taste druecken ]", "[ press a key ]")); l->vcol = C_YELLOW; return; }
    keyName(g_bkey[id], l->val);
    if (!g_bkey[id]) l->vcol = C_DIM;
    if (c) { s_cpy(l->key, "! "); s_cat(l->key, c); l->vcol = l->kcol = C_ORANGE; }
}
static void catFlt(char* d, const char* name, float f) { char t[24]; s_cat(d, name); s_flt(t, f); s_cat(d, t); }
static void catDec(char* d, u32 v) { char t[16]; s_dec(t, v); s_cat(d, t); }
static void clip(char* s, int n) { if (s_len(s) > n) s[n] = 0; }
static int isCurLevel(int i) { return levelShort(g_curLevel)[0] && s_eq(levelShort(g_curLevel), levelShort(g_levels[i].path)); }

static void buildMenu(void) {
    int pg = g_menuPage, i, sel = -1, hov = hitLine(), hovPane = -1, hovAct = ACT_NONE;     /* hit test on the lines of the last frame */
    MLine* l;
    char* t;
    u8* p = player();

    if (hov >= 0) { hovPane = g_ln[hov].pane; hovAct = g_ln[hov].act; }

    /* title + status */
    g_nl = 0;
    s_cpy(addL(PN_FULL, 0, C_YELLOW, ACT_NONE)->txt, TITLE);
    l = addL(PN_FULL, 1, 0x00C0C0C0, ACT_NONE); t = l->txt;
    if (p) {
        catFlt(t, "HP ", F(p, PLR_HEALTH_OFS)); catFlt(t, TR("   Ruestung ", "   Armor "), F(p, PLR_ARMOR_OFS)); catFlt(t, "   Gold ", F(p, PLR_GOLD_OFS));
    } else s_cpy(t, TR("Kein Spieler aktiv", "No active player"));
    s_cat(t, "   |   "); s_cat(t, difficultyName());
    s_cpy(l->key, g_curLevel[0] ? levelShort(g_curLevel) : "-"); l->kcol = l->col;

    /* categories with the number of active functions */
    for (i = 0; i < NCAT; i++) {
        int n = pageActive(i), cur = pageCat(pg) == i;
        l = addL(PN_SIDE, i, cur ? C_WHITE : 0x00C0C0C0, ACT_CAT + i);
        s_cpy(l->txt, pageTitle(i));
        if (n) { s_dec(l->key, (u32)n); l->kcol = C_GREEN; }
    }

    /* page */
    g_rowC = 0;
    t = pageLine(C_YELLOW, ACT_NONE)->txt;
    if (pageCat(pg) != pg) { s_cpy(t, pageTitle(pageCat(pg))); s_cat(t, " > "); }
    if (pg == PG_KEYS_A || pg == PG_KEYS_B) { s_cat(t, pageTitle(PG_KEYS)); s_cat(t, " > "); }
    s_cat(t, pageTitle(pg));
    if (pg == PG_LEVELS) { if (g_menuChapter == 11) s_cpy(t, TR("Level > Multiplayer-Karten", "Levels > Multiplayer maps")); else { s_cat(t, " "); catDec(t, (u32)g_menuChapter); } }
    if (g_pageParent[pg] != pg) s_cpy(pageLine(C_WHITE, ACT_BACK)->txt, TR("< Zurueck", "< Back"));
    if (pg == PG_SPAWN_N || pg == PG_SPAWN_B) addItemLine(M_SPAWNCNT);
    if (pg >= PG_ITEM_HP && pg <= PG_ITEM_MISC) addItemLine(M_ITEMCNT);
    for (i = 0; i < M_COUNT; i++) if (g_items[i].page == pg && g_items[i].type != T_HIDDEN) addItemLine(i);
    if (pg == PG_CHAPTERS) {
        int c;
        for (c = 1; c <= NCHAPTERS; c++) {
            int n = 0, cur = 0;
            for (i = 0; i < NLEVELS; i++) if (g_levels[i].chapter == c) { n++; if (isCurLevel(i)) cur = 1; }
            l = pageLine(cur ? C_GREEN : C_WHITE, ACT_CHAPTER + c);
            if (c == 11) s_cpy(l->txt, TR("Multiplayer-Karten", "Multiplayer maps"));
            else { s_cpy(l->txt, TR("Kapitel ", "Chapter ")); catDec(l->txt, (u32)c); }
            catDec(l->val, (u32)n); s_cat(l->val, TR(" Level  >", " levels  >")); l->vcol = C_GREY;
        }
        g_rowC++; pageHint(TR("Gruen = hier bist du gerade", "Green = where you are now"), C_GREY);
    } else if (pg == PG_LEVELS) {
        for (i = 0; i < NLEVELS; i++) if (g_levels[i].chapter == g_menuChapter) s_cpy(pageLine(isCurLevel(i) ? C_GREEN : C_WHITE, ACT_LOAD + i)->txt, g_levels[i].name);
        if (g_menuChapter == 11) {
            g_rowC++;
            l = pageLine(isMpLevel() ? C_WHITE : C_DIM, M_MPSPAWN);
            s_cpy(l->txt, TR("Spawnpunkt", "Spawn point"));
            if (isMpLevel() && g_mpCount) { s_cpy(l->val, "< "); catDec(l->val, (u32)g_mpSpawn); s_cat(l->val, "/"); catDec(l->val, (u32)g_mpCount); s_cat(l->val, "  "); s_cat(l->val, g_mpNames[g_mpSpawn - 1]); s_cat(l->val, " >"); }
            else s_cpy(l->val, isMpLevel() ? TR("(klicken)", "(click)") : TR("(nur auf MP-Karte)", "(MP map only)"));
        }
        g_rowC++; pageHint(TR("Klick / Enter = Level starten", "Click / Enter = start level"), C_GREY);
    } else if (pg == PG_SPAWN_N || pg == PG_SPAWN_B) {
        for (i = pg == PG_SPAWN_N ? 0 : SPAWN_BIG_FIRST; i < (pg == PG_SPAWN_N ? SPAWN_BIG_FIRST : NSPAWN); i++) s_cpy(pageLine(C_WHITE, ACT_SPAWN + i)->txt, spawnLabel(i));
        pageHint(TR("Klick / Enter = vor dir spawnen (experimentell)", "Click / Enter = spawn in front of you (experimental)"), C_GREY);
    } else if (pg >= PG_ITEM_HP && pg <= PG_ITEM_MISC) {
        for (i = 0; i < NITEMT; i++) if (g_itemTypes[i].cat == pg - PG_ITEM_HP) s_cpy(pageLine(C_WHITE, ACT_ITEM + i)->txt, itemTypeLabel(i));
        pageHint(TR("Klick / Enter = vor dir spawnen (experimentell)", "Click / Enter = spawn in front of you (experimental)"), C_GREY);
    } else if (pg == PG_FIGHT) {
        g_rowC++; pageHint(TR("Schwierigkeit: Gegnermengen aendern sich erst im naechsten Level", "Difficulty: the numbers of enemies change with the next level"), C_GREY);
    } else if (pg == PG_BOXES) {
        g_rowC++;
        pageHint(TR("Gewaehlter Gegner = tuerkise Boxen (ESP muss an sein)", "Selected type = cyan boxes (ESP must be on)"), C_GREY);
        pageHint(TR("Regler: ziehen, oder Links-/Rechtsklick auf den Namen = +/-", "Sliders: drag, or left/right click on the name = +/-"), C_GREY);
    } else if (pg >= PG_KEYS && pg <= PG_KEYS_B) {
        if (pg == PG_KEYS) g_rowC++;
        for (i = 0; i < NBIND; i++) if (g_bind[i].page == pg) addKeyLine(g_bind[i].id);
        if (pg == PG_KEYS) { g_rowC++; addItemLine(M_KEYRESET); }
        g_rowC++;
        pageHint(TR("Klick / Enter, dann Taste oder Maustaste 3-5 (auch mit Shift/Strg)", "Click / Enter, then a key or mouse button 3-5 (also with Shift/Ctrl)"), C_GREY);
        pageHint(TR("Esc = Abbruch  |  Rechtsklick = Taste entfernen", "Esc = cancel  |  right click = remove key"), C_GREY);
        pageHint(TR("! = Taste hat schon eine andere Funktion", "! = key already does something else"), C_ORANGE);
    } else if (pg == PG_PROFILES) {
        char k[40];
        levelKey(k);
        g_rowC++;
        l = pageLine(0x00C0C0C0, ACT_NONE); s_cpy(l->txt, TR("Dieses Level", "This level")); s_cpy(l->val, TR("Profil ", "Profile "));
        if (levelProfile()) catDec(l->val, (u32)levelProfile()); else s_cpy(l->val, "-");
        s_cpy(l->key, k);
        l = pageLine(0x00C0C0C0, ACT_NONE); s_cpy(l->txt, TR("Spielstart", "Game start")); s_cpy(l->val, TR("Profil ", "Profile "));
        if (g_profStart) catDec(l->val, (u32)g_profStart); else s_cpy(l->val, "-");
        g_rowC++;
        pageHint(TR("Gespeichert werden God, Munition, Power-ups, Schaden, Tempo,", "Saved: god, ammo, power-ups, damage, speed, jump height,"), C_GREY);
        pageHint(TR("Sprunghoehe, ESP mit Reichweiten und Aimbot", "ESP with ranges and aimbot"), C_GREY);
    }

    /* message + keys */
    l = addL(PN_FULL, MENU_ROWS - 2, 0x0080FFFF, ACT_NONE); s_cpy(l->txt, g_msg); clip(l->txt, MENU_COLS - 2);
    l = addL(PN_FULL, MENU_ROWS - 1, C_GREY, ACT_NONE); t = l->txt;
    s_cpy(t, TR("Pfeile + Enter", "Arrows + Enter"));
    if (g_bkey[KB_CATPREV] || g_bkey[KB_CATNEXT]) {
        char k[32];
        s_cat(t, "  |  "); keyName(g_bkey[KB_CATPREV], k); s_cat(t, k); s_cat(t, " / "); keyName(g_bkey[KB_CATNEXT], k); s_cat(t, k); s_cat(t, TR(" = Kategorie", " = category"));
    }
    if (g_bkey[KB_BACK]) { char k[32]; s_cat(t, "  |  "); keyName(g_bkey[KB_BACK], k); s_cat(t, k); s_cat(t, TR(" = zurueck", " = back")); }
    s_cat(t, TR("  |  Esc = zu", "  |  Esc = close"));
    clip(t, MENU_COLS - 2);

    /* selection: follows the mouse when it moves, otherwise it stays; a new page starts on its first line */
    if (g_curX != g_selX || g_curY != g_selY) {
        g_selX = g_curX; g_selY = g_curY;
        if (hovPane == PN_PAGE && g_dragAct < 0) for (i = 0; i < g_nl; i++) if (g_ln[i].pane == PN_PAGE && g_ln[i].act == hovAct) { setSel(hovAct); break; }
    }
    for (i = 0; i < g_nl; i++) {
        if (g_ln[i].act == ACT_NONE) continue;
        if (g_ln[i].pane == PN_SIDE && hovPane == PN_SIDE && g_ln[i].act == hovAct) g_ln[i].col = C_YELLOW;
        if (g_ln[i].pane == PN_PAGE && g_ln[i].act == g_sel) sel = i;
    }
    for (i = 0; i < g_nl && sel < 0; i++) if (g_ln[i].pane == PN_PAGE && g_ln[i].act != ACT_NONE && g_ln[i].act != ACT_BACK) sel = i;
    if (sel >= 0) { if (g_ln[sel].act != g_sel) setSel(g_ln[sel].act); g_ln[sel].col = C_YELLOW; }
}

/* level statistics, two lines; a line without sensible values is left out */
static void cat2(char* d, u32 v) { if (v < 10) s_cat(d, "0"); catDec(d, v); }
static void catOf(char* d, const char* name, u32 a, u32 b) { s_cat(d, name); catDec(d, a); s_cat(d, "/"); catDec(d, b); }
static void hudStats(const u8* p) {
    const u8* st = statsObj();
    LevelStat q;
    float t;
    char* l;
    if (!st) return;
    if (levelTime(st, &t)) {
        u32 s = (u32)t;
        l = addLine(0x00C0C0C0);
        s_cpy(l, TR("Zeit ", "Time ")); catDec(l, s / 3600); s_cat(l, ":"); cat2(l, s / 60 % 60); s_cat(l, ":"); cat2(l, s % 60);
        catFlt(l, TR("  Tempo ", "  Speed "), g_runSpeed); s_cat(l, " m/s");
    }
    if (levelStat(st, p, &q)) {
        l = addLine(0x00C0C0C0);
        catOf(l, "Kills ", (u32)q.kill[0], (u32)q.kill[1]);
        catOf(l, TR("  Geheimnisse ", "  Secrets "), (u32)q.secret[0], (u32)q.secret[1]);
        catOf(l, "  Gold ", (u32)q.gold[0], (u32)q.gold[1]);
    }
}
/* compact HUD: only what is switched on */
static void buildHud(void) {
    char hx[64];
    char* l;
    int i;
    u8* p = player();
    g_nl = 0;
    s_cpy(addLine(C_YELLOW), TITLE);
    if (!g_showHud) return;
    s_cpy(addLine(C_GREY), TR("Aktiv:", "Active:"));
    for (i = 0; i < M_COUNT; i++) {
        const Item* it = &g_items[i];
        if ((it->type != T_TOGGLE && it->type != T_CYCLE && it->type != T_SLIDER) || it->page == PG_PROFILES || it->page == PG_SETUP || !itemActive(i)) continue;
        if (i == M_ENEMYCNT || i == M_STATS || i == M_DIFF || i == M_RADARITEMS || i == M_SECFOUND || i == M_WAVEBIG || i == M_WAVESUP) continue;      /* own line below; mere options */
        l = addLine(0x0000FF00);
        s_cpy(l, itemLabel(i));
        itemValue(i, hx);
        if (hx[0] && it->type != T_TOGGLE) { s_cat(l, " "); s_cat(l, hx); }
        itemKeyText(i, hx);
        if (hx[0]) { padTo(l, 34); s_cat(l, hx); }
    }
    if (p) {
        l = addLine(0x00C0C0C0);
        catFlt(l, "HP ", F(p, PLR_HEALTH_OFS)); catFlt(l, TR("  Ruest. ", "  Armor "), F(p, PLR_ARMOR_OFS)); catFlt(l, "  Gold ", F(p, PLR_GOLD_OFS));
        l = addLine(0x00C0C0C0); s_cpy(l, TR("Schwierigkeit: ", "Difficulty: ")); s_cat(l, difficultyName());
        if (g_enemyCnt) {
            l = addLine(0x00C0C0C0); s_cpy(l, TR("Gegner: ", "Enemies: "));
            if (g_npcAlive < 0) s_cat(l, "-"); else catDec(l, (u32)g_npcAlive);
            if (g_npcAlive > 0) { s_cat(l, " ("); catDec(l, (u32)g_nearDist); s_cat(l, " m)"); }
        }
        if (g_hudStats) hudStats(p);
    }
    if (g_esp || g_aimMode) {
        l = addLine(0x004040FF); s_cpy(l, "ESP: "); catDec(l, (u32)g_espCount);
        s_cat(l, g_haveCam ? TR(" Gegner", " enemies") : TR(" (keine Kamera)", " (no camera)"));
    }
    if (posCur()) {
        const float* v = posCur()->pos;
        l = addLine(0x00C0C0C0);
        s_cpy(l, TR("Gesp. Pos ", "Saved pos ")); catDec(l, (u32)g_posSlot);
        catFlt(l, ": ", v[0]); catFlt(l, " / ", v[1]); catFlt(l, " / ", v[2]);
    }
    l = addLine(C_GREY); keyName(g_bkey[KB_MENU], l); s_cat(l, TR(" Menue", " menu"));
    s_cpy(addLine(0x0080FFFF), g_msg);
}

/* text pieces of a line: k = 0 name, 1 value, 2 right-aligned column; returns the text column, -1 = nothing to draw */
static int lineSeg(const MLine* l, int k, const char** s, u32* c) {
    int right = l->pane == PN_SIDE ? SB_COL + SB_LEN : PG_COL + PG_LEN;
    *s = k == 0 ? l->txt : k == 1 ? l->val : l->key;
    *c = k == 0 ? l->col : k == 1 ? l->vcol : l->kcol;
    if (!(*s)[0]) return -1;
    if (k == 0) return l->pane == PN_PAGE ? PG_COL : !g_mouseMenu ? 0 : SB_COL;
    if (k == 1) return l->sl ? SLV_COL : VAL_COL;
    return right - s_len(*s);
}

/* panel size, position and click areas; cw/rowH = character cell, pad = border, gap = space above and below the page area */
typedef struct { int x, y, w, h, x0, body, foot; } Panel;
static void hudPlace(int bw, int bh, int* bx, int* by);
static void layout(int cw, int rowH, int pad, int gap, Panel* q) {
    int i;
    g_rowH = rowH;
    if (g_mouseMenu) {
        q->w = MENU_COLS * cw + 2 * pad; q->h = MENU_ROWS * rowH + 2 * gap + 2 * pad;
        q->x = (g_surfW - q->w) / 2; q->y = (g_surfH - q->h) / 2;
    } else {
        int len, max = 0;
        for (i = 0; i < g_nl; i++) { len = s_len(g_ln[i].txt); if (len > max) max = len; }
        q->w = max * cw + 2 * pad; q->h = g_nl * rowH + 2 * (pad - 4);
        hudPlace(q->w, q->h, &q->x, &q->y);
    }
    if (q->x < 0) q->x = 0;
    if (q->y < 0) q->y = 0;
    q->x0 = q->x + pad;
    q->body = q->y + pad + 2 * rowH + gap;
    q->foot = q->body + MENU_BODY * rowH + gap;
    for (i = 0; i < g_nl; i++) {
        MLine* l = &g_ln[i];
        if (!g_mouseMenu) { l->y = q->y + pad - 4 + i * rowH; l->x0 = l->x1 = 0; continue; }
        l->y = l->pane != PN_FULL ? q->body + l->row * rowH : l->row < 2 ? q->y + pad + l->row * rowH : q->foot + (l->row - (MENU_ROWS - 2)) * rowH;
        l->x0 = l->pane == PN_PAGE ? q->x0 + (PG_COL - 1) * cw : q->x;
        l->x1 = l->pane == PN_SIDE ? q->x0 + (PG_COL - 2) * cw : q->x + q->w;
    }
    g_barX0 = q->x0 + VAL_COL * cw; g_barX1 = g_barX0 + (SL_LEN - 1) * cw;
    g_nLinesDrawn = g_nl;
}

#define MAXBV 1536
static void bvQuad(int x0, int y0, int x1, int y1, u32 c) { addQuadV(g_bv, &g_nbv, MAXBV, (float)x0, (float)y0, (float)x1, (float)y1, c); }
/* panel, bars and text of the menu / compact HUD for the GPU path */
static void panelGeometry(void) {
    Panel q;
    int i, k, cw = g_mouseMenu ? g_cwBig : g_cw, px = g_bigPx, right, sx;
    const char* s; u32 c;
    if (g_mouseMenu) layout(cw, px + px / 8, px * 2 / 3, px / 2, &q); else layout(cw, 16, 10, 0, &q);
    if (!g_nl) return;
    bvQuad(q.x, q.y, q.x + q.w, q.y + q.h, g_mouseMenu ? 0xE6101820 : 0xB0101820);
    if (g_mouseMenu) {
        int th = px / 12, gap = px / 2;
        if (th < 1) th = 1;
        right = q.x0 + (PG_COL + PG_LEN) * cw; sx = q.x0 + (PG_COL - 2) * cw;
        bvQuad(q.x, q.y, q.x + q.w, q.y + 2 * th, 0xFFE0A030);
        bvQuad(q.x, q.body - gap / 2, sx, q.foot - gap / 2, 0x90060A10);
        bvQuad(q.x, q.body - gap / 2 - th, q.x + q.w, q.body - gap / 2, 0xFF405870);
        bvQuad(q.x, q.foot - gap / 2, q.x + q.w, q.foot - gap / 2 + th, 0xFF405870);
        for (i = 0; i < g_nl; i++) {
            MLine* l = &g_ln[i];
            int yc = l->y + g_rowH / 2;
            if (l->pane == PN_SIDE && l->act == ACT_CAT + pageCat(g_menuPage)) {
                bvQuad(q.x, l->y, sx, l->y + g_rowH, 0xFF2C4A66);
                bvQuad(q.x, l->y, q.x + 3 * th, l->y + g_rowH, 0xFFE0A030);
            }
            if (l->pane == PN_PAGE && l->act != ACT_NONE && l->act == g_sel) bvQuad(l->x0, l->y, right + cw / 2, l->y + g_rowH, 0xFF263E56);
            if (l->head) bvQuad(q.x0 + (PG_COL + s_len(l->txt) + 1) * cw, yc, right, yc + th, 0xFF405870);
            if (l->sl) {                                         /* slider: track, fill, knob */
                int xk = g_barX0 + (int)((float)(g_barX1 - g_barX0) * l->frac + 0.5f), h = px / 7, kw = px / 5, kh = px * 2 / 5;
                bvQuad(g_barX0, yc - h, g_barX1, yc + h, 0xFF505860);
                bvQuad(g_barX0, yc - h, xk, yc + h, g_dragAct == l->act ? 0xFFFFD040 : 0xFF30C050);
                bvQuad(xk - kw, yc - kh, xk + kw, yc + kh, 0xFFFFFFFF);
            }
        }
    }
    g_bigText = g_mouseMenu;
    for (i = 0; i < g_nl; i++) for (k = 0; k < 3; k++) {
        int col = lineSeg(&g_ln[i], k, &s, &c);
        if (col >= 0) qTextS((float)(q.x0 + col * cw), (float)g_ln[i].y, s, c);
    }
    g_bigText = 0;
}

/* ---- overview geometry (GPU path only): everything goes into g_tv, one draw call; text in the menu font ---- */
static void addTriV(float x0, float y0, float x1, float y1, float x2, float y2, u32 c) {
    Vtx* v = &g_tv[g_ntv];
    int k;
    if (g_ntv + 3 > MAXTV) return;
    v[0].x = x0; v[0].y = y0; v[1].x = x1; v[1].y = y1; v[2].x = x2; v[2].y = y2;
    for (k = 0; k < 3; k++) { v[k].z = 0; v[k].rhw = 1; v[k].c = c; }
    g_ntv += 3;
}
static void addQuadT(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, u32 c) {      /* corners in order around it */
    addTriV(x0, y0, x1, y1, x2, y2, c); addTriV(x0, y0, x2, y2, x3, y3, c);
}
/* triangle with its tip in direction (dx, dy): tip t px in front of (x, y), base b px behind it, half width w */
static void addTipV(float x, float y, float dx, float dy, float t, float b, float w, u32 c) {
    addTriV(x + dx * t, y + dy * t, x - dx * b - dy * w, y - dy * b + dx * w, x - dx * b + dy * w, y - dy * b - dx * w, c);
}

/* view direction in the horizontal plane as unit vectors (x, z): f = ahead, r = to the right in the picture.
   Taken from the axes "forward" and "up" of the VIEW matrix together, so it also works when looking straight up or down. */
static int viewAxes(float* f, float* r) {
    float s = g_proj[11] < 0 ? -1.0f : 1.0f, l;
    f[0] = s * (g_view[5] * g_view[2] - g_view[6] * g_view[1]);
    f[1] = s * (g_view[5] * g_view[10] - g_view[6] * g_view[9]);
    l = f_sqrt(f[0] * f[0] + f[1] * f[1]);
    if (l < 0.001f) return 0;
    f[0] /= l; f[1] /= l;
    l = (g_view[0] * f[1] - g_view[8] * f[0]) * g_proj[0];
    if (l < 0) { r[0] = -f[1]; r[1] = f[0]; } else { r[0] = f[1]; r[1] = -f[0]; }
    return 1;
}

static void radarGeometry(const float* pm) {
    static const float oc[8][2] = { { 1, 0 }, { 0.7071f, 0.7071f }, { 0, 1 }, { -0.7071f, 0.7071f }, { -1, 0 }, { -0.7071f, -0.7071f }, { 0, -1 }, { 0.7071f, -0.7071f } };
    static int hudH;                     /* height of the compact HUD (not drawn while the menu is open) */
    float f[2], r[2], rad = (float)g_surfH * g_radarSize / 200.0f, gap = (float)g_surfH / 50.0f, rim, dot, sc, cx, cy, a;
    int i, k, kind;
    if (!viewAxes(f, r)) return;
    if (!g_mouseMenu) { Panel q; layout(g_cw, 16, 10, 0, &q); hudH = q.h; }
    cx = g_radarPos & 1 ? gap + rad : (float)g_surfW - gap - rad;
    cy = gap + rad + (g_hudPos == (g_radarPos ^ 2) ? (float)hudH : 0);                   /* same corner: next to the HUD */
    if (cy > (float)g_surfH - gap - rad) cy = (float)g_surfH - gap - rad;
    if (g_radarPos >= 2) cy = (float)g_surfH - cy;
    rim = rad * 0.02f; if (rim < 1.5f) rim = 1.5f;
    dot = rad * 0.035f; if (dot < 2.0f) dot = 2.0f;
    for (i = 0; i < 48; i++) {
        float a0 = (float)i * (2 * PI_F / 48), a1 = (float)((i + 1) % 48) * (2 * PI_F / 48), c0 = f_cos(a0), s0 = f_sin(a0), c1 = f_cos(a1), s1 = f_sin(a1), n = rad - rim;
        addTriV(cx, cy, cx + n * c0, cy + n * s0, cx + n * c1, cy + n * s1, 0x98101820);
        addQuadT(cx + n * c0, cy + n * s0, cx + rad * c0, cy + rad * s0, cx + rad * c1, cy + rad * s1, cx + n * c1, cy + n * s1, 0xE0607890);
    }
    a = f_atan2(1.0f, g_proj[0] < 0 ? -g_proj[0] : g_proj[0]);                           /* half the horizontal field of view */
    for (i = -1; i <= 1; i += 2) {
        float x = (float)i * f_sin(a), y = -f_cos(a), n = rad - rim, w = rad * 0.005f;
        if (w < 0.5f) w = 0.5f;
        addQuadT(cx - y * w, cy + x * w, cx + x * n - y * w, cy + y * n + x * w, cx + x * n + y * w, cy + y * n - x * w, cx + y * w, cy - x * w, 0x90A0B8C8);
    }
    sc = (rad - rim - 1.6f * dot) / g_radarRange;                                       /* marks at the edge of the range stay inside the rim */
    for (kind = MK_KINDS - 1; kind >= 0; kind--) for (i = 0; i < g_nMk; i++) {
        const Mark* m = &g_mk[i];
        float dx = m->pos[0] - pm[12], dy = m->pos[1] - pm[13], dz = m->pos[2] - pm[14], x, y, d = kind == MK_NPC ? dot : dot * 0.75f;
        if (m->kind != kind) continue;
        x = dx * dx + dz * dz;
        if (x > g_radarRange * g_radarRange) {
            if (kind != MK_SECRET) continue;
            x = g_radarRange / f_sqrt(x); dx *= x; dz *= x;                              /* secrets out of range: at the rim */
        }
        x = cx + (dx * r[0] + dz * r[1]) * sc; y = cy - (dx * f[0] + dz * f[1]) * sc;
        if (kind == MK_SECRET) { d = dot * 1.4f; addQuadT(x, y - d, x + d, y, x, y + d, x - d, y, m->c); }
        else if (dy > 3.0f || dy < -3.0f) addTipV(x, y, 0, dy > 0 ? -1.0f : 1.0f, d * 1.5f, d * 0.9f, d * 1.3f, m->c);           /* higher / lower */
        else for (k = 1; k < 7; k++) addTriV(x + d, y, x + d * oc[k][0], y + d * oc[k][1], x + d * oc[k + 1][0], y + d * oc[k + 1][1], m->c);
    }
    addTipV(cx, cy, 0, -1, dot * 2.3f, dot * 1.8f, dot * 1.7f, 0xFF000000);
    addTipV(cx, cy, 0, -1, dot * 1.6f, dot * 1.2f, dot * 1.1f, 0xFFFFFFFF);
}

/* the nearest living enemy is not in the picture: arrow around the centre, up = ahead, right = right, down = behind */
static void arrowGeometry(const float* pm) {
    float f[2], r[2], dx = g_nearPos[0] - pm[12], dz = g_nearPos[2] - pm[14], x, y, l, s = (float)g_surfH * 0.019f, rad = (float)g_surfH * 0.12f, cx, cy;
    char t[24];
    int i;
    if (g_npcAlive <= 0 || g_nearSeen || !viewAxes(f, r)) return;
    x = dx * r[0] + dz * r[1]; y = -(dx * f[0] + dz * f[1]);
    l = f_sqrt(x * x + y * y);
    if (l < 0.01f) { x = 0; y = -1; } else { x /= l; y /= l; }
    cx = (float)g_surfW * 0.5f + x * rad; cy = (float)g_surfH * 0.5f + y * rad;
    for (i = 0; i < 2; i++) {                                                            /* black outline, then red: tip, two corners, notch */
        float k = i ? s : s * 1.4f, w = k * 0.62f, tx = cx + x * k, ty = cy + y * k, bx = cx - x * k * 0.65f, by = cy - y * k * 0.65f, nx = cx - x * k * 0.3f, ny = cy - y * k * 0.3f;
        addTriV(tx, ty, bx - y * w, by + x * w, nx, ny, i ? 0xFFFF3030 : 0xFF000000);
        addTriV(tx, ty, nx, ny, bx + y * w, by - x * w, i ? 0xFFFF3030 : 0xFF000000);
    }
    s_dec(t, (u32)g_nearDist); s_cat(t, " m");
    dx = (float)(s_len(t) * g_cwBig); dz = (float)g_bigPx;                               /* size of the text; it starts just outside the arrow */
    l = s * 1.4f + (float)g_bigPx * 0.3f + (x < 0 ? -x : x) * dx * 0.5f + (y < 0 ? -y : y) * dz * 0.5f;
    qTextS((float)(int)(cx + x * l - dx * 0.5f), (float)(int)(cy + y * l - (float)g_bigCell * 0.5f), t, 0x004040FF);
}

/* state of the arena waves at the top of the screen */
static void waveGeometry(void) {
    char t[64];
    float w, h = (float)(g_bigPx + g_bigPx / 8), pad = (float)(g_bigPx / 2), x, y = (float)(g_surfH / 20);
    if (!waveText(t)) return;
    w = (float)(s_len(t) * g_cwBig); x = (float)(int)(((float)g_surfW - w) * 0.5f);
    addQuadT(x - pad, y - pad * 0.5f, x + w + pad, y - pad * 0.5f, x + w + pad, y + h + pad * 0.5f, x - pad, y + h + pad * 0.5f, 0xC0101820);
    qTextS(x, y, t, C_HEAD);
}

/* nothing of this while a menu of the game is open */
static void overviewGeometry(void) {
    u8* p = player();
    float* pm;
    if (!g_haveCam || !p || !(pm = nodeMatrix(p)) || inGameMenu()) return;
    g_bigText = 1;
    if (g_radar) radarGeometry(pm);
    if (g_arrow) arrowGeometry(pm);
    waveGeometry();
    g_bigText = 0;
}

static void drawOverlayInner(void* surf);
/* compact HUD position (mouse menu is always centred) */
static void hudPlace(int bw, int bh, int* bx, int* by) {
    int right = !(g_hudPos & 1);
    *bx = right ? g_surfW - bw - 4 : 4;
    *by = g_hudPos < 2 ? g_surfH - bh - 4 : g_hudPos < 4 ? 4 : (g_surfH - bh) / 2;
}
static void drawOverlay(void* surf) { drawOverlayInner(surf); if (g_trace) { logEv("  Bild fertig", (u32)g_trace); g_trace--; } if (g_xfTrace) { logEv(" --- Bild Ende", (u32)g_xfTrace); g_xfTrace--; } }
static void drawOverlayInner(void* surf) {
    void** vt = *(void***)surf;
    void* dc = NULL;
    void* oldFont;
    char hx[32];
    u32 desc[31];
    int i;

    /* surface size */
    for (i = 0; i < 31; i++) desc[i] = 0;
    desc[0] = 124;
    if (((PFN_GetSurfDesc)vt[22])(surf, desc) == 0 && desc[2] && desc[3]) { g_surfH = (int)desc[2]; g_surfW = (int)desc[3]; }
    if (g_mouseMenu) buildMenu(); else buildHud();

    /* GPU path: everything (boxes, panel, text, labels, cursor) in one D3D pass */
    g_nlv = g_ntv = g_nqv = g_nbv = g_ncv = 0;
    if (g_nSec) secretGeometry();
    if (g_esp || g_espItems || g_aimMode) espGeometry();
    g_nlvEsp = g_nlv;
    if (g_mouseMenu || g_arrow || g_waveOn || !g_bigPx) g_bigWant = menuPx();
    if (g_devFrame) { if (g_trace) logEv("  buildFont", NOVAL); buildFont(); }
    if (g_trace) logEv(g_devFrame ? "  D3D-Pfad" : "  Ersatz-Pfad (kein Device)", NOVAL);
    if (g_devFrame && g_fontTex) {
        g_qMax = MAXQ_LBL;
        for (i = 0; i < g_nSec; i++) {                                 /* secrets: above the centre */
            const Secret* s = &g_sec[i];
            char t[32];
            if (!s->on) continue;
            s_cpy(t, TR("Geheimnis ", "Secret ")); catDec(t, (u32)s->dist); s_cat(t, "m");
            qTextS((float)(s->x - s_len(t) * g_cw / 2), (float)(s->y - g_surfH / 90 - 20), t, s->found ? 0x00A0A0A0 : 0x00FFD070);
        }
        if (g_esp || g_espItems) for (i = 0; i < g_nt; i++) {          /* labels */
            Target* tg = &g_t[i];
            char t[64];
            t[0] = 0;
            if (tg->item ? !g_espItems : !g_esp) continue;
            if (!tg->item && g_rangeNpc < 999.0f && tg->dist > g_rangeNpc) continue;
            if (tg->name[0]) { s_cpy(t, tg->name); s_cat(t, " "); }
            if (!tg->item) { s_flt(hx, tg->hp); s_cat(t, hx); s_cat(t, " "); }
            s_dec(hx, (u32)tg->dist); s_cat(t, hx); s_cat(t, "m");
            qTextS((float)(tg->x - tg->w / 2), (float)(tg->y - tg->h - 17), t, tg->vis == 0 ? 0x00A0A0A0 : tg->item ? 0x0000FFFF : !tg->alive ? 0x00707070 : 0x004040FF);
        }
        g_nqvEsp = g_nqv; g_qMax = MAXQ;
        overviewGeometry();
        g_nqvOver = g_nqv;
        panelGeometry();
        if (g_mouseMenu) cursorGeometry();
        d3dFlushAll();
        return;
    }
    /* fallback (no D3D device this frame / font texture failed): boxes via D3D if possible, text via system-memory blits */
    d3dFlush();

    /* 2) text into our system-memory surface, then one keyed blit */
    if (!g_font) g_font = CreateFontA(-15, 0, 0, 0, 700, 0, 0, 0, 0, 0, 0, 3 /*NONANTIALIASED*/, 0x31, "Consolas");
    ensureSurfaces();
    if (!g_txt) return;
    {
        Panel q;
        int k;
        const char* s;
        u32 bg = g_key, white = 0xFFFFFF, c;
        layout(8, 16, 10, 8, &q);
        if (q.w > TXT_W) q.w = TXT_W;
        if (q.h > TXT_H) q.h = TXT_H;
        {                                      /* opaque dark panel (menu and compact HUD): any non-key colour works */
            u32 d2[31];
            for (k = 0; k < 31; k++) d2[k] = 0;
            d2[0] = 124;
            ((PFN_GetSurfDesc)(*(void***)g_txt)[22])(g_txt, d2);
            bg = ((d2[22] / 0xFF) * 0x10 & d2[22]) | ((d2[23] / 0xFF) * 0x18 & d2[23]) | ((d2[24] / 0xFF) * 0x20 & d2[24]);
            if (bg == g_key || bg == 0) bg = d2[24] & (d2[24] >> 2);
            white = d2[22] | d2[23] | d2[24];
        }
        fillSurf(g_txt, 0, 0, q.w, q.h, bg);
        if (g_mouseMenu) for (i = 0; i < g_nl; i++) if (g_ln[i].sl) {      /* slider: thin track, thick fill */
            int y = g_ln[i].y - q.y + 8, x0 = g_barX0 - q.x, x1 = g_barX1 - q.x, xk = x0 + (int)((float)(x1 - x0) * g_ln[i].frac + 0.5f);
            fillSurf(g_txt, x0, y, x1, y + 1, white);
            if (xk > x0) fillSurf(g_txt, x0, y - 3, xk, y + 4, white);
        }
        if (((PFN_GetDC)(*(void***)g_txt)[17])(g_txt, &dc) != 0 || !dc) return;
        oldFont = SelectObject(dc, g_font);
        SetBkMode(dc, 1 /*TRANSPARENT*/);
        for (i = 0; i < g_nl; i++) for (k = 0; k < 3; k++) {
            int col = lineSeg(&g_ln[i], k, &s, &c);
            if (col >= 0) drawLine(dc, 10 + col * 8, g_ln[i].y - q.y, s, c);
        }
        SelectObject(dc, oldFont);
        ((PFN_ReleaseDC)(*(void***)g_txt)[26])(g_txt, dc);
        blitKeyed(surf, g_txt, 0, 0, q.w, q.h, q.x, q.y);
    }

    /* 3) ESP labels, 4) mouse cursor */
    if (g_esp || g_espItems) drawLabels(surf);
    if (g_mouseMenu && g_cur) blitKeyed(surf, g_cur, 0, 0, 16, 24, g_curX, g_curY);
}

/* ================================================================ */
/* DirectDraw hooks                                                  */
typedef HRESULT (WINAPI *PFN_IsLost)(void*);
static int surfaceOk(void* a, void* b) {
    static int wasLost = -1, hadFocus = -1;
    int lost = 0, foc = gameHasFocus();
    if (a && ((PFN_IsLost)(*(void***)a)[24])(a) != 0) lost = 1;
    if (b && ((PFN_IsLost)(*(void***)b)[24])(b) != 0) lost = 1;
    if (foc != hadFocus) { hadFocus = foc; logEv(foc ? "Fenster hat Fokus" : "Fenster ohne Fokus", NOVAL); }
    if (lost != wasLost) { wasLost = lost; logEv(lost ? "Flaechen verloren - Overlay pausiert" : "Flaechen ok", NOVAL); }
    return !lost;
}

static HRESULT WINAPI h_Blt(void* This, void* dstRect, void* src, void* srcRect, u32 flags, void* fx) {
    if (g_trace && This == g_primary) logEv("Present (Blt) nach Neuaufbau", (u32)g_trace);
    if (This == g_primary && src && surfaceOk(This, src)) {
        if (g_trace) logEv(" frameTick", NOVAL);
        frameTick();
        if (!g_photo) {
            if (g_trace) logEv(" collectTargets", NOVAL);
            collectTargets(src); aimbot();
            if (g_trace) logEv(" drawOverlay", NOVAL);
            drawOverlay(src);
            if (g_trace) logEv(" Overlay fertig", NOVAL);
        }
        g_nViews = 0; g_nProj = 0; g_devFrame = NULL;
    }
    {
        HRESULT hr = o_Blt(This, dstRect, src, srcRect, flags, fx);
        if (g_trace && This == g_primary) logEv(" Blt des Spiels hr", (u32)hr);
        return hr;
    }
}

static HRESULT WINAPI h_BltFast(void* This, u32 x, u32 y, void* src, void* srcRect, u32 trans) {
    if (This == g_primary && src && surfaceOk(This, src)) { frameTick(); if (!g_photo) { collectTargets(src); aimbot(); drawOverlay(src); } g_nViews = 0; g_nProj = 0; g_devFrame = NULL; }
    return o_BltFast(This, x, y, src, srcRect, trans);
}

static HRESULT WINAPI h_Flip(void* This, void* target, u32 flags) {
    u32 caps[4] = { 0x4 /*DDSCAPS_BACKBUFFER*/, 0, 0, 0 };
    void* bb = NULL;
    void** vt = *(void***)This;
    if (surfaceOk(This, NULL)) {
        frameTick();
        if (!g_photo && ((PFN_GetAttached)vt[12])(This, caps, &bb) == 0 && bb) {
            if (surfaceOk(This, bb)) { collectTargets(bb); aimbot(); drawOverlay(bb); }
            ((PFN_Release)(*(void***)bb)[2])(bb);
        }
    }
    g_nViews = 0; g_nProj = 0; g_devFrame = NULL;
    return o_Flip(This, target, flags);
}

static HRESULT WINAPI h_CreateSurface(void* This, void* desc, void** out, void* outer) {
    HRESULT hr = o_CreateSurface(This, desc, out, outer);
    if (hr == 0 && out && *out) {
        u32 caps = *(u32*)((u8*)desc + 0x68);       /* DDSURFACEDESC2.ddsCaps.dwCaps */
        if (caps & 0x200 /*DDSCAPS_PRIMARYSURFACE*/) { g_primary = *out; logEv("Primary-Flaeche erstellt", (u32)*out); }
        if (!g_surfHooked) {
            void** vt = *(void***)*out;
            g_surfHooked = 1;
            patchSlot(vt, 5,  (void*)h_Blt,     (void**)&o_Blt);
            patchSlot(vt, 7,  (void*)h_BltFast, (void**)&o_BltFast);
            patchSlot(vt, 11, (void*)h_Flip,    (void**)&o_Flip);
        }
    }
    return hr;
}

/* ================================================================ */
/* exports                                                           */
/* ---- forwards.inc (generated) ---- */
/* auto-generated: pass-through exports to the real ddraw.dll */
void* p_AcquireDDThreadLock;
void* p_CompleteCreateSysmemSurface;
void* p_D3DParseUnknownCommand;
void* p_DDGetAttachedSurfaceLcl;
void* p_DDInternalLock;
void* p_DDInternalUnlock;
void* p_DSoundHelp;
void* p_DirectDrawCreate;
void* p_DirectDrawCreateClipper;
void* p_DirectDrawEnumerateExA;
void* p_DirectDrawEnumerateExW;
void* p_DirectDrawEnumerateW;
void* p_DllCanUnloadNow;
void* p_DllGetClassObject;
void* p_GetDDSurfaceLocal;
void* p_GetOLEThunkData;
void* p_GetSurfaceFromDC;
void* p_RegisterSpecialCase;
void* p_ReleaseDDThreadLock;
void* p_SetAppCompatData;
__asm__(".globl _fw_AcquireDDThreadLock\n_fw_AcquireDDThreadLock:\n\tjmp *_p_AcquireDDThreadLock\n");
__asm__(".globl _fw_CompleteCreateSysmemSurface\n_fw_CompleteCreateSysmemSurface:\n\tjmp *_p_CompleteCreateSysmemSurface\n");
__asm__(".globl _fw_D3DParseUnknownCommand\n_fw_D3DParseUnknownCommand:\n\tjmp *_p_D3DParseUnknownCommand\n");
__asm__(".globl _fw_DDGetAttachedSurfaceLcl\n_fw_DDGetAttachedSurfaceLcl:\n\tjmp *_p_DDGetAttachedSurfaceLcl\n");
__asm__(".globl _fw_DDInternalLock\n_fw_DDInternalLock:\n\tjmp *_p_DDInternalLock\n");
__asm__(".globl _fw_DDInternalUnlock\n_fw_DDInternalUnlock:\n\tjmp *_p_DDInternalUnlock\n");
__asm__(".globl _fw_DSoundHelp\n_fw_DSoundHelp:\n\tjmp *_p_DSoundHelp\n");
__asm__(".globl _fw_DirectDrawCreate\n_fw_DirectDrawCreate:\n\tjmp *_p_DirectDrawCreate\n");
__asm__(".globl _fw_DirectDrawCreateClipper\n_fw_DirectDrawCreateClipper:\n\tjmp *_p_DirectDrawCreateClipper\n");
__asm__(".globl _fw_DirectDrawEnumerateExA\n_fw_DirectDrawEnumerateExA:\n\tjmp *_p_DirectDrawEnumerateExA\n");
__asm__(".globl _fw_DirectDrawEnumerateExW\n_fw_DirectDrawEnumerateExW:\n\tjmp *_p_DirectDrawEnumerateExW\n");
__asm__(".globl _fw_DirectDrawEnumerateW\n_fw_DirectDrawEnumerateW:\n\tjmp *_p_DirectDrawEnumerateW\n");
__asm__(".globl _fw_DllCanUnloadNow\n_fw_DllCanUnloadNow:\n\tjmp *_p_DllCanUnloadNow\n");
__asm__(".globl _fw_DllGetClassObject\n_fw_DllGetClassObject:\n\tjmp *_p_DllGetClassObject\n");
__asm__(".globl _fw_GetDDSurfaceLocal\n_fw_GetDDSurfaceLocal:\n\tjmp *_p_GetDDSurfaceLocal\n");
__asm__(".globl _fw_GetOLEThunkData\n_fw_GetOLEThunkData:\n\tjmp *_p_GetOLEThunkData\n");
__asm__(".globl _fw_GetSurfaceFromDC\n_fw_GetSurfaceFromDC:\n\tjmp *_p_GetSurfaceFromDC\n");
__asm__(".globl _fw_RegisterSpecialCase\n_fw_RegisterSpecialCase:\n\tjmp *_p_RegisterSpecialCase\n");
__asm__(".globl _fw_ReleaseDDThreadLock\n_fw_ReleaseDDThreadLock:\n\tjmp *_p_ReleaseDDThreadLock\n");
__asm__(".globl _fw_SetAppCompatData\n_fw_SetAppCompatData:\n\tjmp *_p_SetAppCompatData\n");
static void resolveForwards(void* h) {
    p_AcquireDDThreadLock = GetProcAddress(h, "AcquireDDThreadLock");
    p_CompleteCreateSysmemSurface = GetProcAddress(h, "CompleteCreateSysmemSurface");
    p_D3DParseUnknownCommand = GetProcAddress(h, "D3DParseUnknownCommand");
    p_DDGetAttachedSurfaceLcl = GetProcAddress(h, "DDGetAttachedSurfaceLcl");
    p_DDInternalLock = GetProcAddress(h, "DDInternalLock");
    p_DDInternalUnlock = GetProcAddress(h, "DDInternalUnlock");
    p_DSoundHelp = GetProcAddress(h, "DSoundHelp");
    p_DirectDrawCreate = GetProcAddress(h, "DirectDrawCreate");
    p_DirectDrawCreateClipper = GetProcAddress(h, "DirectDrawCreateClipper");
    p_DirectDrawEnumerateExA = GetProcAddress(h, "DirectDrawEnumerateExA");
    p_DirectDrawEnumerateExW = GetProcAddress(h, "DirectDrawEnumerateExW");
    p_DirectDrawEnumerateW = GetProcAddress(h, "DirectDrawEnumerateW");
    p_DllCanUnloadNow = GetProcAddress(h, "DllCanUnloadNow");
    p_DllGetClassObject = GetProcAddress(h, "DllGetClassObject");
    p_GetDDSurfaceLocal = GetProcAddress(h, "GetDDSurfaceLocal");
    p_GetOLEThunkData = GetProcAddress(h, "GetOLEThunkData");
    p_GetSurfaceFromDC = GetProcAddress(h, "GetSurfaceFromDC");
    p_RegisterSpecialCase = GetProcAddress(h, "RegisterSpecialCase");
    p_ReleaseDDThreadLock = GetProcAddress(h, "ReleaseDDThreadLock");
    p_SetAppCompatData = GetProcAddress(h, "SetAppCompatData");
}
/* ---- end forwards.inc ---- */

static int loadReal(void) {
    char path[300];
    u32 n;
    if (g_realDD) return 1;
    n = GetSystemDirectoryA(path, 260);
    if (!n) return 0;
    path[n] = 0;
    s_cat(path, "\\ddraw.dll");
    g_realDD = LoadLibraryA(path);
    if (!g_realDD) return 0;
    o_DDCreateEx = (PFN_DDCreateEx)GetProcAddress(g_realDD, "DirectDrawCreateEx");
    o_DDEnumA    = (PFN_DDEnumA)GetProcAddress(g_realDD, "DirectDrawEnumerateA");
    resolveForwards(g_realDD);
    return 1;
}

HRESULT WINAPI DirectDrawCreateEx(void* guid, void** dd, void* iid, void* outer) {
    HRESULT hr;
    static int ddHooked;
    if (!loadReal() || !o_DDCreateEx) return 0x80004005;
    if (!o_DICreateW) hookDInputIAT();             /* second chance */
    hr = o_DDCreateEx(guid, dd, iid, outer);
    logEv("DirectDrawCreateEx hr", (u32)hr);
    if (hr == 0 && dd && *dd) {
        if (g_dd && g_dd != *dd) {                 /* new DirectDraw object: forget our objects of the old one */
            logEv("Neues DirectDraw-Objekt - eigene Flaechen verworfen", NOVAL);
            g_fontTex = NULL; g_fontDD = NULL; g_fontFail = 0;
            g_txt = g_lbl = g_cur = NULL; g_offFail = 0;
        }
        g_dd = *dd;
    }
    if (hr == 0 && dd && *dd && !ddHooked) {
        ddHooked = 1;
        patchSlot(*(void***)*dd, 6, (void*)h_CreateSurface, (void**)&o_CreateSurface);
        patchSlot(*(void***)*dd, 0, (void*)h_DDQueryInterface, (void**)&o_DDQueryInterface);
    } else if (hr == 0 && dd && *dd) {
        /* apphelp.dll writes its own hooks into the shared vtable on every create and so removes ours.
           Renew only if the slot holds the saved original again: if another hook (graphics mod) sits on
           top of ours, patching again would make the two call each other forever. */
        void** vt = *(void***)*dd;
        int again = 0;
        if (vt[6] == (void*)o_CreateSurface)    { patchSlot(vt, 6, (void*)h_CreateSurface, (void**)&o_CreateSurface); again = 1; }
        if (vt[0] == (void*)o_DDQueryInterface) { patchSlot(vt, 0, (void*)h_DDQueryInterface, (void**)&o_DDQueryInterface); again = 1; }
        if (again) logEv("DirectDraw-Hooks waren entfernt - neu gesetzt", NOVAL);
    }
    return hr;
}

HRESULT WINAPI DirectDrawEnumerateA(void* cb, void* ctx) {
    if (!loadReal() || !o_DDEnumA) return 0x80004005;
    return o_DDEnumA(cb, ctx);
}

BOOL WINAPI DllMain(void* inst, u32 reason, void* res) {
    (void)res;
    if (reason == 1) { DisableThreadLibraryCalls(inst); CreateDirectoryA(WRT_DIR, NULL); loadReal(); hookDInputIAT(); logEv("Trainer v2.25 geladen", NOVAL); patchSavePicture(); }
    return 1;
}

/* ---- exports.def ----
LIBRARY ddraw
EXPORTS
DirectDrawCreateEx = _DirectDrawCreateEx@16
DirectDrawEnumerateA = _DirectDrawEnumerateA@8
AcquireDDThreadLock = fw_AcquireDDThreadLock
CompleteCreateSysmemSurface = fw_CompleteCreateSysmemSurface
D3DParseUnknownCommand = fw_D3DParseUnknownCommand
DDGetAttachedSurfaceLcl = fw_DDGetAttachedSurfaceLcl
DDInternalLock = fw_DDInternalLock
DDInternalUnlock = fw_DDInternalUnlock
DSoundHelp = fw_DSoundHelp
DirectDrawCreate = fw_DirectDrawCreate
DirectDrawCreateClipper = fw_DirectDrawCreateClipper
DirectDrawEnumerateExA = fw_DirectDrawEnumerateExA
DirectDrawEnumerateExW = fw_DirectDrawEnumerateExW
DirectDrawEnumerateW = fw_DirectDrawEnumerateW
DllCanUnloadNow = fw_DllCanUnloadNow
DllGetClassObject = fw_DllGetClassObject
GetDDSurfaceLocal = fw_GetDDSurfaceLocal
GetOLEThunkData = fw_GetOLEThunkData
GetSurfaceFromDC = fw_GetSurfaceFromDC
RegisterSpecialCase = fw_RegisterSpecialCase
ReleaseDDThreadLock = fw_ReleaseDDThreadLock
SetAppCompatData = fw_SetAppCompatData
*/
