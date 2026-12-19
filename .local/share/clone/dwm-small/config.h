/* See LICENSE file for copyright and license details. */

/* Helper macros for spawning commands */
#define SHCMD(cmd)                                                             \
  {                                                                            \
    .v = (const char *[]) { "/bin/sh", "-c", cmd, NULL }                       \
  }
#define CMD(...)                                                               \
  {                                                                            \
    .v = (const char *[]) { __VA_ARGS__, NULL }                                \
  }

/* appearance */
static const unsigned int borderpx = 1; /* border pixel of windows */
static const unsigned int snap = 32;       /* snap pixel */
static const int swallowfloating =
    0; /* 1 means swallow floating windows by default */
static const char autostartblocksh[] = "autostart_blocking.sh";
static const char autostartsh[] = "autostart.sh";
static const char dwmdir[] = "dwm";
static const char localshare[] = ".local/share";
static const int showbar = 1; /* 0 means no bar */
static const int topbar = 1; /* 0 means bottom bar */
#define ICONSIZE 20   /* icon size */
#define ICONSPACING 5 /* space between icon and title */
/* Status is to be shown on: -1 (all monitors), 0 (a specific monitor by index),
 * 'A' (active monitor) */
static const int statusmon = 'A';
static const unsigned int systrayspacing = 2; /* systray spacing */
static const int showsystray = 1;             /* 0 means no systray */

/* Indicators: see patch/bar_indicators.h for options */
static int tagindicatortype = INDICATOR_TOP_LEFT_SQUARE;
static int tiledindicatortype = INDICATOR_NONE;
static int floatindicatortype = INDICATOR_TOP_LEFT_SQUARE;
static const char *fonts[] = {"monospace:size=10"};
static const char dmenufont[] = "monospace:size=10";

static char c000000[] = "#000000"; // placeholder value

static char normfgcolor[] = "#bbbbbb";
static char normbgcolor[] = "#222222";
static char normbordercolor[] = "#444444";
static char normfloatcolor[] = "#db8fd9";

static char selfgcolor[] = "#eeeeee";
static char selbgcolor[] = "#005577";
static char selbordercolor[] = "#005577";
static char selfloatcolor[] = "#005577";

static char titlenormfgcolor[] = "#bbbbbb";
static char titlenormbgcolor[] = "#222222";
static char titlenormbordercolor[] = "#444444";
static char titlenormfloatcolor[] = "#db8fd9";

static char titleselfgcolor[] = "#eeeeee";
static char titleselbgcolor[] = "#005577";
static char titleselbordercolor[] = "#005577";
static char titleselfloatcolor[] = "#005577";

static char tagsnormfgcolor[] = "#bbbbbb";
static char tagsnormbgcolor[] = "#222222";
static char tagsnormbordercolor[] = "#444444";
static char tagsnormfloatcolor[] = "#db8fd9";

static char tagsselfgcolor[] = "#eeeeee";
static char tagsselbgcolor[] = "#005577";
static char tagsselbordercolor[] = "#005577";
static char tagsselfloatcolor[] = "#005577";

static char hidnormfgcolor[] = "#005577";
static char hidselfgcolor[] = "#227799";
static char hidnormbgcolor[] = "#222222";
static char hidselbgcolor[] = "#222222";

static char urgfgcolor[] = "#bbbbbb";
static char urgbgcolor[] = "#222222";
static char urgbordercolor[] = "#ff0000";
static char urgfloatcolor[] = "#db8fd9";

static const unsigned int baralpha = 0xd0;
static const unsigned int borderalpha = OPAQUE;
static const unsigned int alphas[][3] = {
    /*                       fg      bg        border     */
    [SchemeNorm] = {OPAQUE, baralpha, borderalpha},
    [SchemeSel] = {OPAQUE, baralpha, borderalpha},
    [SchemeTitleNorm] = {OPAQUE, baralpha, borderalpha},
    [SchemeTitleSel] = {OPAQUE, baralpha, borderalpha},
    [SchemeTagsNorm] = {OPAQUE, baralpha, borderalpha},
    [SchemeTagsSel] = {OPAQUE, baralpha, borderalpha},
    [SchemeHidNorm] = {OPAQUE, baralpha, borderalpha},
    [SchemeHidSel] = {OPAQUE, baralpha, borderalpha},
    [SchemeUrg] = {OPAQUE, baralpha, borderalpha},
};

static char *colors[][ColCount] = {
    /*                       fg                bg                border float */
    [SchemeNorm] = {normfgcolor, normbgcolor, normbordercolor, normfloatcolor},
    [SchemeSel] = {selfgcolor, selbgcolor, selbordercolor, selfloatcolor},
    [SchemeTitleNorm] = {titlenormfgcolor, titlenormbgcolor,
                         titlenormbordercolor, titlenormfloatcolor},
    [SchemeTitleSel] = {titleselfgcolor, titleselbgcolor, titleselbordercolor,
                        titleselfloatcolor},
    [SchemeTagsNorm] = {tagsnormfgcolor, tagsnormbgcolor, tagsnormbordercolor,
                        tagsnormfloatcolor},
    [SchemeTagsSel] = {tagsselfgcolor, tagsselbgcolor, tagsselbordercolor,
                       tagsselfloatcolor},
    [SchemeHidNorm] = {hidnormfgcolor, hidnormbgcolor, c000000, c000000},
    [SchemeHidSel] = {hidselfgcolor, hidselbgcolor, c000000, c000000},
    [SchemeUrg] = {urgfgcolor, urgbgcolor, urgbordercolor, urgfloatcolor},
};

const char *spcmd1[] = {"kitty",   "--class", "spterm",
                        "--title", "spterm",  NULL};
static Sp scratchpads[] = {
    /* name          cmd  */
    {"spterm", spcmd1},
};

/* Tags
 * In a traditional dwm the number of tags in use can be changed simply by
 * changing the number of strings in the tags array. This build does things a
 * bit different which has some added benefits. If you need to change the number
 * of tags here then change the NUMTAGS macro in dwm.c.
 *
 * Examples:
 *
 *  1) static char *tagicons[][NUMTAGS*2] = {
 *         [DEFAULT_TAGS] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "A",
 * "B", "C", "D", "E", "F", "G", "H", "I" },
 *     }
 *
 *  2) static char *tagicons[][1] = {
 *         [DEFAULT_TAGS] = { "•" },
 *     }
 *
 * The first example would result in the tags on the first monitor to be 1
 * through 9, while the tags for the second monitor would be named A through I.
 * A third monitor would start again at 1 through 9 while the tags on a fourth
 * monitor would also be named A through I. Note the tags count of NUMTAGS*2 in
 * the array initialiser which defines how many tag text / icon exists in the
 * array. This can be changed to *3 to add separate icons for a third monitor.
 *
 * For the second example each tag would be represented as a bullet point. Both
 * cases work the same from a technical standpoint - the icon index is derived
 * from the tag index and the monitor index. If the icon index is is greater
 * than the number of tag icons then it will wrap around until it an icon
 * matches. Similarly if there are two tag icons then it would alternate between
 * them. This works seamlessly with alternative tags and alttagsdecoration
 * patches.
 */
static char *tagicons[][NUMTAGS] =
    {
        [DEFAULT_TAGS] = {"1", "2", "3", "4", "5", "6", "7", "8", "9"},
        [ALTERNATIVE_TAGS] = {"", "", "󰈦", "", "", "", "",
                              "", ""},
        [ALT_TAGS_DECORATION] = {"<1>", "<2>", "<3>", "<4>", "<5>", "<6>",
                                 "<7>", "<8>", "<9>"},
    };

/* There are two options when it comes to per-client rules:
 *  - a typical struct table or
 *  - using the RULE macro
 *
 * A traditional struct table looks like this:
 *    // class      instance  title  wintype  tags mask  isfloating  monitor
 *    { "Gimp",     NULL,     NULL,  NULL,    1 << 4,    0,          -1 },
 *    { "Firefox",  NULL,     NULL,  NULL,    1 << 7,    0,          -1 },
 *
 * The RULE macro has the default values set for each field allowing you to only
 * specify the values that are relevant for your rule, e.g.
 *
 *    RULE(.class = "Gimp", .tags = 1 << 4)
 *    RULE(.class = "Firefox", .tags = 1 << 7)
 *
 * Refer to the Rule struct definition for the list of available fields
 * depending on the patches you enable.
 */
static const Rule rules[] = {
    /* xprop(1):
     *	WM_CLASS(STRING) = instance, class
     *	WM_NAME(STRING) = title
     *	WM_WINDOW_ROLE(STRING) = role
     *	_NET_WM_WINDOW_TYPE(ATOM) = wintype
     */
    RULE(.wintype = WTYPE "DIALOG", .isfloating = 1)
    RULE(.wintype = WTYPE "UTILITY", .isfloating = 1)
    RULE(.wintype = WTYPE "TOOLBAR", .isfloating = 1)
    RULE(.wintype = WTYPE "SPLASH", .isfloating = 1)
    RULE(.class = "kitty", .isterminal = 1)
    RULE(.class = "Gimp", .tags = 1 << 4)
    RULE(.class = "Firefox", .tags = 1 << 7)
    RULE(.class = "PacketTracer", .isfloating=1)
    RULE(.class = "io.github.Faugus.faugus-launcher", .isfloating = 1)
                                RULE(.instance = "spterm", .tags = SPTAG(0),
                                     .isfloating = 1)
};

/* Bar rules allow you to configure what is shown where on the bar, as well as
 * introducing your own bar modules.
 *
 *    monitor:
 *      -1  show on all monitors
 *       0  show on monitor 0
 *      'A' show on active monitor (i.e. focused / selected) (or just -1 for
 * active?) bar - bar index, 0 is default, 1 is extrabar alignment - how the
 * module is aligned compared to other modules widthfunc, drawfunc, clickfunc -
 * providing bar module width, draw and click functions name - does nothing,
 * intended for visual clue and for logging / debugging
 */
static const BarRule barrules[] = {
/* monitor   bar    alignment         widthfunc                 drawfunc
 * clickfunc                hoverfunc                name */
    {-1, 0, BAR_ALIGN_LEFT, width_tags, draw_tags, click_tags, hover_tags,
     "tags"},
    {0, 0, BAR_ALIGN_RIGHT, width_systray, draw_systray, click_systray, NULL,
     "systray"},
    {-1, 0, BAR_ALIGN_LEFT, width_ltsymbol, draw_ltsymbol, click_ltsymbol, NULL,
     "layout"},
    {statusmon, 0, BAR_ALIGN_RIGHT, width_status, draw_status, click_status,
     NULL, "status"},
    {-1, 0, BAR_ALIGN_NONE, width_wintitle, draw_wintitle, click_wintitle, NULL,
     "wintitle"},
       // BAR_WINTITLE_PATCH
};

/* layout(s) */
static const float mfact = 0.55; /* factor of master area size [0.05..0.95] */
static const int nmaster = 1;    /* number of clients in master area */
static const int resizehints =
    0; /* 1 means respect size hints in tiled resizals */
static const int lockfullscreen =
    1; /* 1 will force focus on the fullscreen window */
static const int refreshrate =
    120; /* refresh rate (per second) for client move/resize */

#define FORCE_VSPLIT 1

static const Layout layouts[] = {
/* symbol     arrange function */
    {"[]=", tile}, /* first entry is default */
    {":::", gaplessgrid},
    {"###", nrowgrid},
    {"><>", NULL}, /* no layout function means floating behavior */
};

/* key definitions */
#define MODKEY Mod4Mask
#define TAGKEYS(KEY, TAG)                                                      \
  {MODKEY, KEY, view, {.ui = 1 << TAG}},                                       \
      {MODKEY | ControlMask, KEY, toggleview, {.ui = 1 << TAG}},               \
      {MODKEY | ShiftMask, KEY, tag, {.ui = 1 << TAG}},                        \
      {MODKEY | ControlMask | ShiftMask, KEY, toggletag, {.ui = 1 << TAG}},

/* commands */
static char dmenumon[2] =
    "0"; /* component of dmenucmd, manipulated in spawn() */
static const char *dmenucmd[] = {"dmenu_run",
                                 "-m",
                                 dmenumon,
                                 "-fn",
                                 dmenufont,
                                 "-nb",
                                 normbgcolor,
                                 "-nf",
                                 normfgcolor,
                                 "-sb",
                                 selbgcolor,
                                 "-sf",
                                 selfgcolor,
                                 NULL};
static const char *termcmd[] = {"kitty", NULL};
static const char *browsercmd[] = {"brave", NULL};
static const char *filemanagercmd[] = {"nautilus", NULL};
static const char *passwordmanagercmd[] = {"keepassxc", NULL};

/*
 * Xresources preferences to load at startup.
 *
 *     Name                      Type       Address
 *    ------------------------------------------------
 *     "nmaster"                 INTEGER    &nmaster
 *     "mfact"                   FLOAT      &mfact
 *     "color1"                  STRING     &color1
 *
 * In the Xresources file setting resources shoud be prefixed with "dwm.", e.g.
 *
 *    dwm.nmaster: 1
 *    dwm.mfact: 0.50
 *    dwm.color1: #FA6EFA
 *
 * Note that the const qualifier must be removed from the variables if you plan
 * on overriding them with values from Xresources. While resources can be
 * reloaded using the xrdb function some changes may only take effect following
 * a restart.
 */
ResourcePref resources[] = {
    /* Resource name            Type       Address                */
    {"normfgcolor", STRING, &normfgcolor},
    {"normbgcolor", STRING, &normbgcolor},
    {"normbordercolor", STRING, &normbordercolor},
    {"normfloatcolor", STRING, &normfloatcolor},
    {"selfgcolor", STRING, &selfgcolor},
    {"selbgcolor", STRING, &selbgcolor},
    {"selbordercolor", STRING, &selbordercolor},
    {"selfloatcolor", STRING, &selfloatcolor},
    {"titlenormfgcolor", STRING, &titlenormfgcolor},
    {"titlenormbgcolor", STRING, &titlenormbgcolor},
    {"titlenormbordercolor", STRING, &titlenormbordercolor},
    {"titlenormfloatcolor", STRING, &titlenormfloatcolor},
    {"titleselfgcolor", STRING, &titleselfgcolor},
    {"titleselbgcolor", STRING, &titleselbgcolor},
    {"titleselbordercolor", STRING, &titleselbordercolor},
    {"titleselfloatcolor", STRING, &titleselfloatcolor},
    {"tagsnormfgcolor", STRING, &tagsnormfgcolor},
    {"tagsnormbgcolor", STRING, &tagsnormbgcolor},
    {"tagsnormbordercolor", STRING, &tagsnormbordercolor},
    {"tagsnormfloatcolor", STRING, &tagsnormfloatcolor},
    {"tagsselfgcolor", STRING, &tagsselfgcolor},
    {"tagsselbgcolor", STRING, &tagsselbgcolor},
    {"tagsselbordercolor", STRING, &tagsselbordercolor},
    {"tagsselfloatcolor", STRING, &tagsselfloatcolor},
    {"hidnormfgcolor", STRING, &hidnormfgcolor},
    {"hidnormbgcolor", STRING, &hidnormbgcolor},
    {"hidselfgcolor", STRING, &hidselfgcolor},
    {"hidselbgcolor", STRING, &hidselbgcolor},
    {"urgfgcolor", STRING, &urgfgcolor},
    {"urgbgcolor", STRING, &urgbgcolor},
    {"urgbordercolor", STRING, &urgbordercolor},
    {"urgfloatcolor", STRING, &urgfloatcolor},
};

#include <X11/XF86keysym.h>

static const Key keys[] = {
/* modifier                     key            function                argument
 */

    // APPS
    {MODKEY, XK_Return, spawn, {.v = termcmd}},
    {MODKEY, XK_d, spawn, {.v = dmenucmd}},
    {MODKEY, XK_w, spawn, {.v = browsercmd}},
    {MODKEY, XK_e, spawn, {.v = filemanagercmd}},
    {MODKEY, XK_r, spawn, {.v = passwordmanagercmd}},

    {MODKEY, XK_b, togglebar, {0}},
    {MODKEY | ControlMask, XK_space, focusmaster, {0}},
    {MODKEY, XK_j, focusstack, {.i = +1}},
    {MODKEY, XK_k, focusstack, {.i = -1}},
    /* System */
    {0, XF86XK_MonBrightnessDown, spawn, SHCMD("brightnessctl set 5%-")},
    {0, XF86XK_MonBrightnessUp, spawn, SHCMD("brightnessctl set 5%+")},
    {0, XF86XK_AudioMute, spawn,
     SHCMD("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle"
           )},
    {0, XF86XK_AudioRaiseVolume, spawn,
     SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%+"
           )},
    {0, XF86XK_AudioLowerVolume, spawn,
     SHCMD("wpctl set-volume @DEFAULT_AUDIO_SINK@ 3%-"
           )},
    {0, XF86XK_AudioPlay, spawn,
     SHCMD("playerctl play-pause")},
    {0, XF86XK_AudioPause, spawn,
     SHCMD("playerctl pause")},
    {0, XF86XK_AudioStop, spawn,
     SHCMD("playerctl stop")},
    {0, XF86XK_AudioNext, spawn,
     SHCMD("playerctl next")},
    {0, XF86XK_AudioPrev, spawn,
     SHCMD("playerctl previous")},

    {MODKEY, XK_x, spawn, SHCMD("xset r rate 250 50 && setxkbmap -option ctrl:nocaps && xcape -e 'Control_L=Escape'")},

    // MultiMonitor Stuffs
    { MODKEY,                       XK_Tab,  focusmon,       {.i = -1 } },
    // { MODKEY,                       XK_period, focusmon,       {.i = +1 } },
    // { MODKEY|ShiftMask,             XK_comma,  tagmon,         {.i = +1 } },
    { MODKEY|ShiftMask,             XK_Tab, tagmon,         {.i = -1 } },

    // SEARCH QUERY
    {MODKEY, XK_t, spawn, SHCMD("dmenu_query chatgpt")},
    {MODKEY, XK_y, spawn, SHCMD("dmenu_query youtube")},
    {MODKEY, XK_g, spawn, SHCMD("dmenu_query google")},

    {MODKEY | ShiftMask, XK_j, setmfact, {.f = -0.05}},
    {MODKEY | ShiftMask, XK_k, setmfact, {.f = +0.05}},

    {MODKEY, XK_v, spawn, SHCMD("sxcs --color-none --mag-filters square -oq")},

    {MODKEY, XK_s, spawn, SHCMD("screenshot full")},
    {MODKEY | ShiftMask, XK_s, spawn,
     SHCMD("screenshot select")},

    {MODKEY, XK_m, spawn,
     SHCMD("spotify-adblock")},
// { MODKEY,                       XK_i,          incnmaster,             {.i =
// +1 } }, { MODKEY,                       XK_d,          incnmaster, {.i = -1 }
// },
    {MODKEY, XK_space, zoom, {0}},
  //  {MODKEY, XK_Tab, view, {0}},
    {MODKEY | ShiftMask,
     XK_h,
     shifttag,
     {.i = -1}}, // note keybinding conflict with focusadjacenttag tagtoleft
    {MODKEY | ShiftMask,
     XK_l,
     shifttag,
     {.i = +1}}, // note keybinding conflict with focusadjacenttag tagtoright
    {MODKEY, XK_h, shiftview, {.i = -1}},
    {MODKEY, XK_l, shiftview, {.i = +1}},
    {MODKEY, XK_q, killclient, {0}},
    {MODKEY | ShiftMask, XK_q, quit, {0}},
    {MODKEY | ControlMask | ShiftMask, XK_q, quit, {1}},
    {MODKEY | ShiftMask, XK_F5, xrdb, {.v = NULL}},
// { MODKEY,                       XK_t,          setlayout,              {.v =
// &layouts[0]} }, { MODKEY,                       XK_y,          setlayout, {.v
// = &layouts[1]} }, { MODKEY,                       XK_u,          setlayout,
// {.v = &layouts[2]} },
    // { MODKEY,                       XK_space,      setlayout, {0} },
    {MODKEY | ShiftMask, XK_space, togglefloating, {0}},
    {MODKEY, XK_a, togglescratch, {.ui = 0}},
    {MODKEY | ControlMask, XK_a, setscratch, {.ui = 0}},
    {MODKEY | ShiftMask, XK_a, removescratch, {.ui = 0}},
    {MODKEY, XK_f, togglefullscreen, {0}},
    {MODKEY | ShiftMask, XK_v, togglesticky, {0}},
    {MODKEY, XK_0, view, {.ui = ~SPTAGMASK}},
    {MODKEY | ShiftMask, XK_0, tag, {.ui = ~SPTAGMASK}},
// { MODKEY,                       XK_comma,      focusmon,               {.i =
// -1 } }, { MODKEY,                       XK_period,     focusmon, {.i = +1 }
// }, { MODKEY|ShiftMask,             XK_comma,      tagmon,                 {.i
// = -1 } }, { MODKEY|ShiftMask,             XK_period,     tagmon, {.i = +1 }
// },
    {MODKEY, XK_n, togglealttag, {0}},
    {MODKEY, XK_comma, cyclelayout, {.i = -1}},
    {MODKEY, XK_period, cyclelayout, {.i = +1}},
    TAGKEYS(XK_1, 0) TAGKEYS(XK_2, 1) TAGKEYS(XK_3, 2) TAGKEYS(XK_4, 3)
        TAGKEYS(XK_5, 4) TAGKEYS(XK_6, 5) TAGKEYS(XK_7, 6) TAGKEYS(XK_8, 7)
            TAGKEYS(XK_9, 8)};

/* button definitions */
/* click can be ClkTagBar, ClkLtSymbol, ClkStatusText, ClkWinTitle,
 * ClkClientWin, or ClkRootWin */
static const Button buttons[] = {
/* click                event mask           button          function argument
 */
    {ClkLtSymbol, 0, Button1, setlayout, {0}},
    {ClkLtSymbol, 0, Button3, setlayout, {.v = &layouts[2]}},
    {ClkWinTitle, 0, Button2, zoom, {0}},
    {ClkStatusText, 0, Button2, spawn, {.v = termcmd}},
    {ClkClientWin, MODKEY, Button1, movemouse, {0}},
    {ClkClientWin, MODKEY, Button2, togglefloating, {0}},
    {ClkClientWin, MODKEY, Button3, resizemouse, {0}},
    {ClkTagBar, 0, Button1, view, {0}},
    {ClkTagBar, 0, Button3, toggleview, {0}},
    {ClkTagBar, MODKEY, Button1, tag, {0}},
    {ClkTagBar, MODKEY, Button3, toggletag, {0}},
};

