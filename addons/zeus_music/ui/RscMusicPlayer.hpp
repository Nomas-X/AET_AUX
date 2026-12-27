#include "defines.hpp"

// Config values that are expressions have to be strings so the game evaluates them when it loads the config
#define CX(n) QUOTE(GX(n))
#define CY(n) QUOTE(GY(n))
#define CW(n) QUOTE(GW(n))
#define CH(n) QUOTE(GH(n))

// One colour for each kind of control
#define BACKDROP_COLOR {0.12, 0.12, 0.12, 0.97}
#define PANEL_COLOR {0.04, 0.04, 0.04, 1}
#define FIELD_COLOR {0, 0, 0, 1}
#define HEADING_COLOR {0.07, 0.07, 0.07, 1}
#define BUTTON_COLOR {0.22, 0.22, 0.22, 1}
#define BUTTON_HOVER_COLOR {0.35, 0.35, 0.35, 1}
#define BUTTON_DISABLED_COLOR {0.17, 0.17, 0.17, 1}
#define NO_COLOR {0, 0, 0, 0}

// Base classes from the game's own UI config
class RscText;
class RscButton;
class RscEdit;
class RscCombo;
class RscListNBox;
class RscTree;
class RscCheckBox;
class RscXSliderH;
class RscControlsGroup {
    class VScrollbar;
    class HScrollbar;
};

class GVAR(Text): RscText {
    sizeEx = CH(0.75);
};

// Lists and the target tree have no background of their own, these panels are behind them
class GVAR(Panel): GVAR(Text) {
    colorBackground[] = PANEL_COLOR;
};

class GVAR(Heading): GVAR(Text) {
    h = CH(1);
    colorBackground[] = HEADING_COLOR;
};

class GVAR(Combo): RscCombo {
    h = CH(1);
    sizeEx = CH(0.75);
    colorBackground[] = FIELD_COLOR;
};

class GVAR(Button): RscButton {
    sizeEx = CH(0.75);
    colorBackground[] = BUTTON_COLOR;
    colorBackgroundActive[] = BUTTON_HOVER_COLOR;
    colorBackgroundDisabled[] = BUTTON_DISABLED_COLOR;
    colorFocused[] = BUTTON_COLOR;
};

// Layout: 38 x 21.35 grid cells. The library is 28.4 wide (x 0.3 - 28.7), the targets panel 8.6 wide (x 29.1 - 37.7).
// The track row (y 13.4) and preview row (y 15.25) are taller than the other rows; their text and checkbox
// controls are 1 cell high and centered inside the row, the buttons and background panels fill it. The track row,
// preview row and Now Playing are 0.3 apart.
class GVAR(RscMusicPlayer) {
    idd = -1;
    movingEnable = 0;
    enableSimulation = 1;
    // findDisplay does not find a display yet while it is loading, so it is kept in a variable
    onLoad = QUOTE(uiNamespace setVariable [ARR_2('GVAR(display)',_this select 0)]; ['onLoad'] call FUNC(dialog));
    onUnload = QUOTE(['onUnload'] call FUNC(dialog));

    // Not in controls: a text control that comes first there is not drawn
    class controlsBackground {
        class Backdrop: GVAR(Text) {
            idc = -1;
            x = CX(0);
            y = CY(0);
            w = CW(38);
            h = CH(21.35);
            colorBackground[] = BACKDROP_COLOR;
        };
        class Title: GVAR(Text) {
            idc = -1;
            text = "CUSTOM MUSIC PLAYER";
            x = CX(0);
            y = CY(0);
            w = CW(38);
            h = CH(1);
            colorBackground[] = {0.77, 0.51, 0.08, 1};
        };
    };

    class controls {
        // ------------------------------------------------------------------ frame
        class Close: GVAR(Button) {
            idc = -1;
            text = "X";
            x = CX(36.4);
            y = CY(0);
            w = CW(1.6);
            h = CH(1);
            onButtonClick = "(ctrlParent (_this select 0)) closeDisplay 2";
        };

        // ------------------------------------------------------------------ library filters
        class View: GVAR(Combo) {
            idc = IDC_VIEW;
            x = CX(0.3);
            y = CY(1.2);
            w = CW(4.6);
        };
        class Search: RscEdit {
            idc = IDC_SEARCH;
            x = CX(5);
            y = CY(1.2);
            w = CW(11);
            h = CH(1);
            sizeEx = CH(0.75);
            colorBackground[] = FIELD_COLOR;
            onKeyUp = QUOTE(['refreshLibrary'] call FUNC(dialog));
        };
        class Theme: GVAR(Combo) {
            idc = IDC_THEME;
            x = CX(16.1);
            y = CY(1.2);
            w = CW(6);
        };
        class Source: GVAR(Combo) {
            idc = IDC_SOURCE;
            x = CX(22.2);
            y = CY(1.2);
            w = CW(6.5);
        };

        // ------------------------------------------------------------------ library
        // Header buttons follow the list's columns: 1.2 / 14.6 / 2.4 / 3.6 / 6.6 cells
        // Dur, Theme and Source are left aligned and sit 0.2 further left, so they start where their column's text does
        class HeadFav: GVAR(Button) {
            idc = __EVAL(IDC_HEADERS + 0);
            text = "*";
            x = CX(0.3);
            y = CY(2.3);
            w = CW(1.2);
            h = CH(1);
            onButtonClick = QUOTE([ARR_2('sortLibrary',[0])] call FUNC(dialog));
        };
        class HeadTitle: GVAR(Button) {
            idc = __EVAL(IDC_HEADERS + 1);
            text = "Title";
            x = CX(1.5);
            y = CY(2.3);
            w = CW(14.4);
            h = CH(1);
            onButtonClick = QUOTE([ARR_2('sortLibrary',[1])] call FUNC(dialog));
        };
        class HeadDuration: GVAR(Button) {
            idc = __EVAL(IDC_HEADERS + 2);
            text = "Dur";
            style = 0;
            x = CX(15.9);
            y = CY(2.3);
            w = CW(2.4);
            h = CH(1);
            onButtonClick = QUOTE([ARR_2('sortLibrary',[2])] call FUNC(dialog));
        };
        class HeadTheme: GVAR(Button) {
            idc = __EVAL(IDC_HEADERS + 3);
            text = "Theme";
            style = 0;
            x = CX(18.3);
            y = CY(2.3);
            w = CW(3.6);
            h = CH(1);
            onButtonClick = QUOTE([ARR_2('sortLibrary',[3])] call FUNC(dialog));
        };
        class HeadSource: GVAR(Button) {
            idc = __EVAL(IDC_HEADERS + 4);
            text = "Source";
            style = 0;
            x = CX(21.9);
            y = CY(2.3);
            w = CW(6.8);
            h = CH(1);
            onButtonClick = QUOTE([ARR_2('sortLibrary',[4])] call FUNC(dialog));
        };
        class LibraryPanel: GVAR(Panel) {
            idc = -1;
            x = CX(0.3);
            y = CY(3.4);
            w = CW(28.4);
            h = CH(9.7);
        };
        class Library: RscListNBox {
            idc = IDC_LIBRARY;
            x = CX(0.3);
            y = CY(3.4);
            w = CW(28.4);
            h = CH(9.7);
            sizeEx = CH(0.7);
            columns[] = {0, 0.0423, 0.5563, 0.6408, 0.7676};
            colorBackground[] = NO_COLOR;
            onLBSelChanged = QUOTE([ARR_2('selectTrack',_this)] call FUNC(dialog));
        };

        // ------------------------------------------------------------------ targets
        class TargetsTitle: GVAR(Heading) {
            idc = -1;
            text = "TARGETS";
            x = CX(29.1);
            y = CY(1.2);
            w = CW(8.6);
        };
        class TargetEveryone: GVAR(Button) {
            idc = -1;
            text = "EVERYONE";
            x = CX(29.1);
            y = CY(2.3);
            w = CW(4.2);
            h = CH(1);
            onButtonClick = QUOTE(['targetEveryone'] call FUNC(dialog));
        };
        class TargetZeusSel: GVAR(Button) {
            idc = -1;
            text = "ZEUS SEL";
            x = CX(33.5);
            y = CY(2.3);
            w = CW(4.2);
            h = CH(1);
            tooltip = "Tick the players in your current Zeus selection (units, vehicle crews and groups).";
            onButtonClick = QUOTE(['targetSelection'] call FUNC(dialog));
        };
        class TargetsPanel: GVAR(Panel) {
            idc = -1;
            x = CX(29.1);
            y = CY(3.4);
            w = CW(8.6);
            h = CH(8.7);
        };
        class Targets: RscTree {
            idc = IDC_TARGETS;
            x = CX(29.1);
            y = CY(3.4);
            w = CW(8.6);
            h = CH(8.7);
            sizeEx = CH(0.7);
            colorBackground[] = NO_COLOR;
            onTreeSelChanged = QUOTE([ARR_2('clickTarget',_this)] call FUNC(dialog));
        };
        class TargetCount: GVAR(Text) {
            idc = IDC_TARGET_COUNT;
            text = "";
            x = CX(29.1);
            y = CY(12.2);
            w = CW(8.6);
            h = CH(0.9);
            sizeEx = CH(0.65);
        };

        // ------------------------------------------------------------------ selected track + live play buttons (row y 13.4, h 1.55)
        // Right aligned: Favorite, PLAY FROM, PLAY (most used button furthest right). PLAY FROM and PLAY are the same size.
        class TrackTitleBackground: GVAR(Text) {
            idc = -1;
            x = CX(0.3);
            y = CY(13.4);
            w = CW(20);
            h = CH(1.55);
            colorBackground[] = FIELD_COLOR;
        };
        class TrackTitle: GVAR(Text) {
            idc = IDC_TRACK_TITLE;
            text = "Select a track";
            x = CX(0.3);
            y = CY(13.675);
            w = CW(20);
            h = CH(1);
        };
        class Favorite: GVAR(Button) {
            idc = IDC_FAVORITE;
            text = "ADD FAVORITE";
            x = CX(20.5);
            y = CY(13.4);
            w = CW(5.2);
            h = CH(1.55);
            onButtonClick = QUOTE(['toggleFavorite'] call FUNC(dialog));
        };
        class PlayFrom: GVAR(Button) {
            idc = IDC_PLAY_FROM;
            text = "PLAY FROM 00:00";
            x = CX(25.9);
            y = CY(13.4);
            w = CW(5.8);
            h = CH(1.55);
            onButtonClick = QUOTE([ARR_2('play',[true])] call FUNC(dialog));
        };
        class Play: GVAR(Button) {
            idc = IDC_PLAY;
            text = "PLAY";
            x = CX(31.9);
            y = CY(13.4);
            w = CW(5.8);
            h = CH(1.55);
            onButtonClick = QUOTE([ARR_2('play',[false])] call FUNC(dialog));
        };

        // ------------------------------------------------------------------ preview (only the Zeus hears this) (row y 15.25, h 1.4)
        class PreviewToggle: GVAR(Button) {
            idc = IDC_PREVIEW_TOGGLE;
            text = "PLAY FOR MYSELF";
            x = CX(0.3);
            y = CY(15.25);
            w = CW(5.2);
            h = CH(1.4);
            tooltip = "Tracks preview as soon as you pick them (only you hear this). Drag the slider to jump around.";
            onButtonClick = QUOTE(['togglePreview'] call FUNC(dialog));
        };
        class Slider: RscXSliderH {
            idc = IDC_SLIDER;
            x = CX(5.7);
            y = CY(15.35);
            w = CW(22.3);
            h = CH(1.2);
            sliderRange[] = {0, 1};
            sliderPosition = 0;
            lineSize = 1;
            pageSize = 10;
            onSliderPosChanged = "(ctrlParent (_this select 0)) setVariable ['seeking', true]";
        };
        class Time: GVAR(Text) {
            idc = IDC_TIME;
            text = "00:00 / --:--";
            style = 1;
            x = CX(28.2);
            y = CY(15.45);
            w = CW(4.6);
            h = CH(1);
        };
        class Fade: RscCheckBox {
            idc = IDC_FADE;
            x = CX(33);
            y = CY(15.45);
            w = CW(1);
            h = CH(1);
        };
        class FadeText: GVAR(Text) {
            idc = -1;
            text = "FADE IN / OUT";
            x = CX(34.1);
            y = CY(15.45);
            w = CW(3.6);
            h = CH(1);
        };

        // ------------------------------------------------------------------ now playing (room for 3 sessions, usually 2 are playing)
        class NowPlayingTitle: GVAR(Heading) {
            idc = -1;
            text = "NOW PLAYING";
            x = CX(0.3);
            y = CY(16.95);
            w = CW(37.4);
        };
        class NowPlayingPanel: GVAR(Panel) {
            idc = -1;
            x = CX(0.3);
            y = CY(18.05);
            w = CW(37.4);
            h = CH(3);
        };
        class NowPlayingEmpty: GVAR(Text) {
            idc = IDC_NOW_PLAYING_EMPTY;
            text = "Nothing playing";
            x = CX(0.3);
            y = CY(18.05);
            w = CW(37.4);
            h = CH(1);
            colorText[] = {1, 1, 1, 0.5};
        };
        // Scrollbars are hidden by zeroing the inherited scrollbar sizes (the mouse wheel still scrolls if 4+ are playing)
        class NowPlaying: RscControlsGroup {
            idc = IDC_NOW_PLAYING;
            x = CX(0.3);
            y = CY(18.05);
            w = CW(37.4);
            h = CH(3);

            class VScrollbar: VScrollbar {
                width = 0;
            };
            class HScrollbar: HScrollbar {
                height = 0;
            };

            class controls {};
        };
    };
};
