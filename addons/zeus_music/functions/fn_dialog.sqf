#include "../script_component.hpp"
#include "\z\aet\addons\zeus_music\ui\defines.hpp"

/*
Description:
    Everything the music player dialog does. Runs on the Zeus' client.

    Tracks are referred to by their lowercase class name throughout (list data, favorites, recently played).
    Display variables:
        selected                  picked track, "" for none
        targets                   UIDs of the ticked players
        sortColumn, sortAscending -1 until a header is clicked
        previewing                a preview is playing right now
        previewStart              diag_tickTime at which the preview would have been at 0:00
        previewUsed               a preview has replaced the Zeus' own live music
        seeking                   the slider was dragged and the preview has not jumped there yet

Arguments:
    0: Mode, see the switch <STRING>
    1: Arguments of that mode <ARRAY> (default: [])

Return Value:
    <Nil>

Example:
    ["open"] call AET_zeus_music_fnc_dialog;
*/

params ["_mode", ["_params", []]];

private _display = uiNamespace getVariable [QGVAR(display), displayNull];
private _viewCombo = _display displayCtrl IDC_VIEW;
private _searchEdit = _display displayCtrl IDC_SEARCH;
private _themeCombo = _display displayCtrl IDC_THEME;
private _sourceCombo = _display displayCtrl IDC_SOURCE;
private _library = _display displayCtrl IDC_LIBRARY;
private _targetTree = _display displayCtrl IDC_TARGETS;
private _slider = _display displayCtrl IDC_SLIDER;
private _fadeCheckbox = _display displayCtrl IDC_FADE;

private _fnc_formatTime = {
    params ["_seconds"];
    [_seconds, "MM:SS"] call BIS_fnc_secondsToString
};

private _fnc_formatDuration = {
    params ["_duration"];
    if (_duration == 0) exitWith { "--:--" };
    [_duration] call _fnc_formatTime
};

// "BLUFOR (11)", or "MULTIPLE (14)" across sides
private _fnc_playersLabel = {
    params ["_uids"];

    private _players = allPlayers select { (getPlayerUID _x) in _uids };
    private _sides = [];
    { _sides pushBackUnique (side group _x); } forEach _players;

    private _sideName = "MULTIPLE";
    if (count _sides == 1) then { _sideName = toUpper ((_sides select 0) call BIS_fnc_sideName); };

    format ["%1 (%2)", _sideName, count _players]
};

private _fnc_startPreview = {
    params ["_position"];

    playMusic [_display getVariable "selected", _position];
    0 fadeMusic 1;
    _slider sliderSetPosition _position;

    _display setVariable ["previewStart", diag_tickTime - _position];
    _display setVariable ["previewing", true];
    _display setVariable ["previewUsed", true];
    _display setVariable ["seeking", false];
};

// Gives the Zeus' own music back after a preview: the live track where it would be by now, or silence
private _fnc_endPreview = {
    if !(_display getVariable "previewUsed") exitWith {};

    playMusic "";
    if (CBA_missionTime < (GVAR(live) get "endTime")) then {
        playMusic [GVAR(live) get "class", CBA_missionTime - (GVAR(live) get "startTime")];
    };
    0 fadeMusic 1;

    _display setVariable ["previewing", false];
    _display setVariable ["previewUsed", false];
};

private _fnc_setTargets = {
    params ["_targets"];

    _display setVariable ["targets", _targets];

    // Every entry holds the UIDs of the players under it, and is ticked when all of them are
    {
        private _uids = (_targetTree tvData _x) splitString ",";
        private _ticked = (_uids - _targets) isEqualTo [];

        _targetTree tvSetPictureRight [_x, [TREE_UNCHECKED, TREE_CHECKED] select _ticked];
        _targetTree tvSetColor [_x, [[1, 1, 1, 1], [0.55, 1, 0.55, 1]] select _ticked];
    } forEach (_display getVariable "treePaths");

    private _count = count _targets;
    (_display displayCtrl IDC_TARGET_COUNT) ctrlSetText format ["%1 %2", _count, ["players", "player"] select (_count == 1)];
};

switch (_mode) do {
    // ---------------------------------------------------------------- opening and closing
    case "open": {
        (findDisplay 312) createDisplay QGVAR(RscMusicPlayer);
    };

    case "onLoad": {
        _display setVariable ["selected", ""];
        _display setVariable ["sortColumn", -1];
        _display setVariable ["sortAscending", true];
        _display setVariable ["previewing", false];
        _display setVariable ["previewUsed", false];
        _display setVariable ["seeking", false];
        _display setVariable ["shownSessions", []];
        _display setVariable ["sessionRows", []];

        // Reading every track's config is slow, so it is done once per mission
        if (isNil QGVAR(tracks)) then {
            GVAR(tracks) = createHashMap;
            {
                private _class = configName _x;
                GVAR(tracks) set [toLower _class, [_class] call FUNC(getTrackInfo)];
            } forEach (("true" configClasses (configFile >> "CfgMusic")) + ("true" configClasses (missionConfigFile >> "CfgMusic")));
        };

        // Filters
        private _themes = [];
        private _sources = [];
        {
            _themes pushBackUnique (_y get "theme");
            _sources pushBackUnique (_y get "source");
        } forEach GVAR(tracks);
        _themes sort true;
        _sources sort true;

        { _viewCombo lbAdd _x; } forEach ["All tracks", "Favorites", "Recently played"];
        { _themeCombo lbAdd _x; } forEach (["Any theme"] + _themes);
        { _sourceCombo lbAdd _x; } forEach (["Any source"] + _sources);

        // The change event is added after the first selection, so filling these in does not redraw the list
        {
            _x lbSetCurSel 0;
            _x ctrlAddEventHandler ["LBSelChanged", { ["refreshLibrary"] call FUNC(dialog) }];
        } forEach [_viewCombo, _themeCombo, _sourceCombo];

        _slider ctrlEnable false;
        _fadeCheckbox cbSetChecked (profileNamespace getVariable [QGVAR(fade), false]);

        // Target tree: side > group > player
        private _treePaths = [];
        private _players = allPlayers - entities "HeadlessClient_F";

        private _fnc_addEntry = {
            params ["_parentPath", "_text", "_entryPlayers"];

            private _path = _parentPath + [_targetTree tvAdd [_parentPath, _text]];
            _targetTree tvSetData [_path, (_entryPlayers apply { getPlayerUID _x }) joinString ","];
            _treePaths pushBack _path;
            _path
        };

        {
            private _side = _x;
            private _sidePlayers = _players select { (side group _x) == _side };
            if (_sidePlayers isEqualTo []) then { continue };

            private _sideName = _side call BIS_fnc_sideName;
            if (_side == sideLogic) then { _sideName = "Zeus / Other"; };
            private _sidePath = [[], _sideName, _sidePlayers] call _fnc_addEntry;

            private _groups = [];
            { _groups pushBackUnique (group _x); } forEach _sidePlayers;

            {
                private _group = _x;
                private _groupPlayers = _sidePlayers select { (group _x) == _group };
                private _groupPath = [_sidePath, groupId _group, _groupPlayers] call _fnc_addEntry;

                { [_groupPath, name _x, [_x]] call _fnc_addEntry; } forEach _groupPlayers;
            } forEach _groups;
        } forEach [west, east, independent, civilian, sideLogic];

        tvExpandAll _targetTree;
        _display setVariable ["treePaths", _treePaths];
        [[]] call _fnc_setTargets;

        ["refreshLibrary"] call FUNC(dialog);
        ["tick"] call FUNC(dialog);

        [{
            params ["_display", "_handle"];
            if (isNull _display) exitWith { [_handle] call CBA_fnc_removePerFrameHandler; };
            ["tick"] call FUNC(dialog);
        }, 0.25, _display] call CBA_fnc_addPerFrameHandler;
    };

    case "onUnload": {
        call _fnc_endPreview;
        profileNamespace setVariable [QGVAR(fade), cbChecked _fadeCheckbox];
        saveProfileNamespace;
    };

    // ---------------------------------------------------------------- library
    case "refreshLibrary": {
        private _view = lbCurSel _viewCombo;
        private _search = toLower ctrlText _searchEdit;
        private _theme = _themeCombo lbText (lbCurSel _themeCombo);
        private _source = _sourceCombo lbText (lbCurSel _sourceCombo);
        private _anyTheme = (lbCurSel _themeCombo) == 0;
        private _anySource = (lbCurSel _sourceCombo) == 0;
        private _sortColumn = _display getVariable "sortColumn";
        private _favorites = profileNamespace getVariable [QGVAR(favorites), []];

        private _classes = switch (_view) do {
            case 1: { _favorites };
            case 2: { profileNamespace getVariable [QGVAR(recent), []] };
            default { keys GVAR(tracks) };
        };

        // [sort key, class]
        private _rows = [];
        {
            // Favorites and recent tracks can come from a mod or mission that is not loaded now
            if !(_x in GVAR(tracks)) then { continue };

            private _track = GVAR(tracks) get _x;
            private _title = _track get "title";
            if (!_anyTheme && { (_track get "theme") != _theme }) then { continue };
            if (!_anySource && { (_track get "source") != _source }) then { continue };

            private _searchText = toLower format ["%1 %2 %3", _title, _x, _track get "source"];
            if (_search != "" && { !(_search in _searchText) }) then { continue };

            private _sortKey = switch (_sortColumn) do {
                case 0: { format ["%1 %2", parseNumber !(_x in _favorites), toLower _title] };
                case 2: { _track get "duration" };
                case 3: { toLower format ["%1 %2", _track get "theme", _title] };
                case 4: { toLower format ["%1 %2", _track get "source", _title] };
                default { toLower _title };
            };
            _rows pushBack [_sortKey, _x];
        } forEach _classes;

        // Recently played stays newest first until a header is clicked
        if (_view != 2 || _sortColumn != -1) then {
            _rows sort (_display getVariable "sortAscending");
        };

        lnbClear _library;
        {
            _x params ["", "_class"];
            private _track = GVAR(tracks) get _class;
            private _isFavorite = _class in _favorites;

            private _row = _library lnbAddRow [
                ["", "*"] select _isFavorite,
                _track get "title",
                [_track get "duration"] call _fnc_formatDuration,
                _track get "theme",
                _track get "source"
            ];
            _library lnbSetData [[_row, 0], _class];
            if (_isFavorite) then { _library lnbSetColor [[_row, 0], [1, 0.8, 0.2, 1]]; };
        } forEach _rows;

        private _selected = _display getVariable "selected";
        private _selectedRow = _rows findIf { (_x select 1) == _selected };
        if (_selectedRow != -1) then { _library lnbSetCurSelRow _selectedRow; };
    };

    case "sortLibrary": {
        _params params ["_column"];

        // Clicking the sorted column again reverses it
        private _ascending = true;
        if (_column == (_display getVariable "sortColumn")) then {
            _ascending = !(_display getVariable "sortAscending");
        };
        _display setVariable ["sortColumn", _column];
        _display setVariable ["sortAscending", _ascending];

        {
            private _arrow = "";
            if (_forEachIndex == _column) then { _arrow = [" v", " ^"] select _ascending; };
            (_display displayCtrl (IDC_HEADERS + _forEachIndex)) ctrlSetText (_x + _arrow);
        } forEach ["*", "Title", "Dur", "Theme", "Source"];

        ["refreshLibrary"] call FUNC(dialog);
    };

    case "selectTrack": {
        _params params ["", "_row"];
        if (_row == -1) exitWith {};

        // Redrawing the list selects the same track again, which must not restart the preview
        private _class = _library lnbData [_row, 0];
        if (_class == (_display getVariable "selected")) exitWith {};
        _display setVariable ["selected", _class];

        private _track = GVAR(tracks) get _class;
        private _duration = _track get "duration";
        (_display displayCtrl IDC_TRACK_TITLE) ctrlSetText (_track get "title");

        // With an unknown length the slider only shows progress, over ten minutes
        _slider sliderSetRange [0, [600, _duration] select (_duration > 0)];
        _slider ctrlEnable (_duration > 0);

        [0] call _fnc_startPreview;
    };

    case "toggleFavorite": {
        private _selected = _display getVariable "selected";
        private _favorites = profileNamespace getVariable [QGVAR(favorites), []];

        if (_selected in _favorites) then {
            _favorites = _favorites - [_selected];
        } else {
            _favorites = _favorites + [_selected];
        };
        profileNamespace setVariable [QGVAR(favorites), _favorites];

        ["refreshLibrary"] call FUNC(dialog);
    };

    // ---------------------------------------------------------------- targets
    case "clickTarget": {
        _params params ["", "_path"];

        // Clearing the selection below raises this event again
        if (_path isEqualTo [] || { _path isEqualTo [-1] }) exitWith {};

        private _targets = _display getVariable "targets";
        private _uids = (_targetTree tvData _path) splitString ",";
        private _missing = _uids - _targets;

        if (_missing isEqualTo []) then {
            [_targets - _uids] call _fnc_setTargets;
        } else {
            [_targets + _missing] call _fnc_setTargets;
        };

        // Lets the same entry be clicked again
        _targetTree tvSetCurSel [-1];
    };

    // Ticks every player, or nobody if everyone is ticked already
    case "targetEveryone": {
        private _everyone = [];
        for "_i" from 0 to ((_targetTree tvCount []) - 1) do {
            _everyone append ((_targetTree tvData [_i]) splitString ",");
        };

        if ((_everyone - (_display getVariable "targets")) isEqualTo []) then { _everyone = []; };
        [_everyone] call _fnc_setTargets;
    };

    // Replaces the ticks with the players in the Zeus selection, including vehicle crews
    case "targetSelection": {
        curatorSelected params ["_objects", "_groups"];

        private _units = [];
        { _units append (crew _x); } forEach _objects;
        { _units append (units _x); } forEach _groups;

        private _uids = [];
        { _uids pushBackUnique (getPlayerUID _x); } forEach (_units select { isPlayer _x });

        if (_uids isEqualTo []) exitWith { systemChat "[Music] No players in the current Zeus selection."; };
        [_uids] call _fnc_setTargets;
    };

    // ---------------------------------------------------------------- playing
    case "togglePreview": {
        if (_display getVariable "previewing") exitWith {
            playMusic "";
            _display setVariable ["previewing", false];
        };

        private _duration = (GVAR(tracks) get (_display getVariable "selected")) get "duration";
        private _position = sliderPosition _slider;
        if (_duration > 0 && { _position > _duration - 1 }) then { _position = 0; };
        [_position] call _fnc_startPreview;
    };

    case "play": {
        _params params ["_fromSlider"];

        private _selected = _display getVariable "selected";
        private _uids = _display getVariable "targets";
        private _players = allPlayers select { (getPlayerUID _x) in _uids };
        private _position = [0, sliderPosition _slider] select _fromSlider;
        private _fade = [0, SET(fadeTime)] select (cbChecked _fadeCheckbox);

        // First, so the preview does not fight a live track that is aimed at this Zeus too
        call _fnc_endPreview;

        [QGVAR(play), [_selected, _players, _fade, _fade, _position]] call CBA_fnc_serverEvent;

        private _title = (GVAR(tracks) get _selected) get "title";
        [QGVAR(log), [format ["%1 played %2 for %3", name player, _title, [_uids] call _fnc_playersLabel]]] call CBA_fnc_globalEvent;

        private _recent = [_selected] + ((profileNamespace getVariable [QGVAR(recent), []]) - [_selected]);
        profileNamespace setVariable [QGVAR(recent), _recent select [0, RECENT_MAX]];
    };

    case "stop": {
        _params params ["_session"];

        [QGVAR(stop), [_session get "id"]] call CBA_fnc_serverEvent;

        private _label = [_session get "uids"] call _fnc_playersLabel;
        [QGVAR(log), [format ["%1 stopped %2 for %3", name player, _session get "title", _label]]] call CBA_fnc_globalEvent;
    };

    // ---------------------------------------------------------------- four times a second
    case "tick": {
        private _selected = _display getVariable "selected";
        private _hasTrack = _selected != "";
        private _hasTargets = (_display getVariable "targets") isNotEqualTo [];
        private _duration = 0;
        if (_hasTrack) then { _duration = (GVAR(tracks) get _selected) get "duration"; };

        // Preview progress. A dragged slider takes effect when the mouse button is let go.
        if (_display getVariable "previewing") then {
            if (_display getVariable "seeking") then {
                if (inputMouse 0 == 0) then { [sliderPosition _slider] call _fnc_startPreview; };
            } else {
                private _elapsed = diag_tickTime - (_display getVariable "previewStart");
                _slider sliderSetPosition _elapsed;
                if (_duration > 0 && { _elapsed >= _duration }) then { _display setVariable ["previewing", false]; };
            };
        };

        // Texts and buttons
        private _position = [sliderPosition _slider] call _fnc_formatTime;
        (_display displayCtrl IDC_TIME) ctrlSetText format ["%1 / %2", _position, [_duration] call _fnc_formatDuration];

        private _toggle = _display displayCtrl IDC_PREVIEW_TOGGLE;
        _toggle ctrlEnable _hasTrack;
        _toggle ctrlSetText (["PLAY FOR MYSELF", "PAUSE"] select (_display getVariable "previewing"));

        private _favorite = _display displayCtrl IDC_FAVORITE;
        private _isFavorite = _selected in (profileNamespace getVariable [QGVAR(favorites), []]);
        _favorite ctrlEnable _hasTrack;
        _favorite ctrlSetText (["ADD FAVORITE", "REMOVE FAVORITE"] select _isFavorite);

        private _playFrom = _display displayCtrl IDC_PLAY_FROM;
        (_display displayCtrl IDC_PLAY) ctrlEnable (_hasTrack && _hasTargets);
        _playFrom ctrlEnable (_hasTrack && _hasTargets && { sliderPosition _slider >= 1 });
        _playFrom ctrlSetText format ["PLAY FROM %1", _position];

        // Now Playing: the rows are made again when the sessions change. Not set until something has played.
        private _sessions = missionNamespace getVariable [QGVAR(sessions), []];
        private _sessionIds = _sessions apply { _x get "id" };

        if (_sessionIds isNotEqualTo (_display getVariable "shownSessions")) then {
            { { ctrlDelete _x; } forEach _x; } forEach (_display getVariable "sessionRows");

            private _rowsGroup = _display displayCtrl IDC_NOW_PLAYING;
            private _rows = [];
            {
                private _y = GH(_forEachIndex);
                private _title = _display ctrlCreate ["RscText", -1, _rowsGroup];
                private _label = _display ctrlCreate ["RscText", -1, _rowsGroup];
                private _time = _display ctrlCreate ["RscText", -1, _rowsGroup];
                private _stop = _display ctrlCreate [QGVAR(Button), -1, _rowsGroup];

                _title ctrlSetPosition [0, _y, GW(17), GH(1)];
                _label ctrlSetPosition [GW(17.2), _y, GW(9), GH(1)];
                _time ctrlSetPosition [GW(26.4), _y, GW(5.2), GH(1)];
                _stop ctrlSetPosition [GW(31.8), _y, GW(4.2), GH(1)];

                _title ctrlSetText (_x get "title");
                _stop ctrlSetText "STOP";
                _stop setVariable ["session", _x];
                _stop ctrlAddEventHandler ["ButtonClick", {
                    params ["_button"];
                    ["stop", [_button getVariable "session"]] call FUNC(dialog);
                }];

                private _row = [_title, _label, _time, _stop];
                {
                    _x ctrlSetFontHeight GH(0.75);
                    _x ctrlCommit 0;
                } forEach _row;
                _rows pushBack _row;
            } forEach _sessions;

            _display setVariable ["shownSessions", _sessionIds];
            _display setVariable ["sessionRows", _rows];
            (_display displayCtrl IDC_NOW_PLAYING_EMPTY) ctrlShow (_sessions isEqualTo []);
        };

        {
            private _session = _sessions select _forEachIndex;
            _x params ["", "_label", "_time"];

            private _elapsed = [CBA_missionTime - (_session get "startTime")] call _fnc_formatTime;
            _label ctrlSetText ([_session get "uids"] call _fnc_playersLabel);
            _time ctrlSetText format ["%1 / %2", _elapsed, [_session get "duration"] call _fnc_formatDuration];
        } forEach (_display getVariable "sessionRows");
    };
};
