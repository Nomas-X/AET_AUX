#include "\a3\ui_f\hpp\defineCommonGrids.inc"

#define IDC_VIEW 1000
#define IDC_SEARCH 1001
#define IDC_THEME 1002
#define IDC_SOURCE 1003

// The five column headers use this and the next four
#define IDC_HEADERS 1010
#define IDC_LIBRARY 1020

#define IDC_TARGETS 1032
#define IDC_TARGET_COUNT 1033

#define IDC_TRACK_TITLE 1040
#define IDC_FAVORITE 1041
#define IDC_PREVIEW_TOGGLE 1042
#define IDC_SLIDER 1044
#define IDC_TIME 1045
#define IDC_PLAY 1046
#define IDC_PLAY_FROM 1047
#define IDC_FADE 1048

#define IDC_NOW_PLAYING 1050
#define IDC_NOW_PLAYING_EMPTY 1051

// How many recently played tracks to remember
#define RECENT_MAX 20

// Layout. The dialog is 38 x 21.35 grid cells (of the 40 x 25 grid), centered on the screen.
#define GW(n) ((n) * GUI_GRID_CENTER_W)
#define GH(n) ((n) * GUI_GRID_CENTER_H)
#define DLG_X (GUI_GRID_CENTER_X + 1 * GUI_GRID_CENTER_W)
#define DLG_Y (GUI_GRID_CENTER_Y + 1 * GUI_GRID_CENTER_H)
#define GX(n) (DLG_X + GW(n))
#define GY(n) (DLG_Y + GH(n))

// Checkbox pictures used in the target tree
#define TREE_CHECKED "\a3\ui_f\data\gui\rsccommon\rsccheckbox\checkbox_checked_ca.paa"
#define TREE_UNCHECKED "\a3\ui_f\data\gui\rsccommon\rsccheckbox\checkbox_unchecked_ca.paa"
