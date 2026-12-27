#include "../script_component.hpp"

[
    QSET(fadeTime),
    "SLIDER",
    ["Fade Length", "How many seconds tracks you play from the music player take to fade in and out when the Fade option is ticked."],
    ["AET Zeus Music", "Zeus Music"],
    [0.5, 10, 3, 1],
    1,
    {},
    false
] call CBA_fnc_addSetting;

if (isServer) then {
    // Tracks that are playing now, oldest first, see fn_play. Sent to all clients when it changes.
    GVAR(sessions) = [];
    GVAR(nextId) = 0;

    [QGVAR(play), { _this call FUNC(play) }] call CBA_fnc_addEventHandler;
    [QGVAR(stop), { _this call FUNC(stop) }] call CBA_fnc_addEventHandler;
};

if (hasInterface) then {
    // The live track on this client, see fn_clientPlay
    GVAR(live) = createHashMapFromArray [["class", ""], ["startTime", 0], ["endTime", 0], ["fadeOut", 0]];
    GVAR(playCount) = 0;

    [QGVAR(clientPlay), { _this call FUNC(clientPlay) }] call CBA_fnc_addEventHandler;

    // Only Zeuses see who played what
    [QGVAR(log), {
        params ["_text"];
        if (!isNull getAssignedCuratorLogic player) then { systemChat format ["[Music] %1", _text]; };
    }] call CBA_fnc_addEventHandler;

    [
        "AET Zeus Music",
        QGVAR(openPlayer),
        ["Open Zeus Music Player", "Opens the Zeus music player while in the Zeus interface."],
        {
            // Returning false leaves the key to whatever else uses it: outside of Zeus, and while typing in the Zeus search box
            if (isNull curatorCamera) exitWith { false };
            if (missionNamespace getVariable ["RscDisplayCurator_search", false]) exitWith { false };

            ["open"] call FUNC(dialog);
            true
        },
        "",
        [0, [false, false, false]],
        false
    ] call CBA_fnc_addKeybind;
};
