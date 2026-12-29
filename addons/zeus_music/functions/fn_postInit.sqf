#include "../script_component.hpp"

/*
Description:
    Removes leaving players from their session (server) and adds the Zeus entry points (clients).
    The variables, events, setting and keybind are in XEH_preInit.

Arguments:
    N/A

Return Value:
    <Nil>

Example:
    [] call AET_zeus_music_fnc_postInit;
*/

if (isServer) then {
    addMissionEventHandler ["PlayerDisconnected", {
        params ["", "_uid"];

        { _x set ["uids", (_x get "uids") - [_uid]]; } forEach GVAR(sessions);
        GVAR(sessions) = GVAR(sessions) select { (_x get "uids") isNotEqualTo [] };
        publicVariable QGVAR(sessions);
    }];
};

if (hasInterface) then {
    ["AET", "Music Player", { ["open"] call FUNC(dialog) }, ""] call zen_custom_modules_fnc_register;

    private _action = [QGVAR(openPlayer), "Music Player", "", { ["open"] call FUNC(dialog) }, { true }] call zen_context_menu_fnc_createAction;
    [_action, [], 0] call zen_context_menu_fnc_addAction;
};
