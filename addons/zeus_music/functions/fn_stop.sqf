#include "../script_component.hpp"

/*
Description:
    PUBLIC. Stops a track started with AET_zeus_music_fnc_play, using the fade out it was started with.
    Does nothing if the track has already ended. Runs on the server and does nothing on other machines.

Arguments:
    0: Session id returned by AET_zeus_music_fnc_play <NUMBER>

Return Value:
    <Nil>

Example:
    [bossMusic] call AET_zeus_music_fnc_stop;
*/

params ["_id"];

if (!isServer) exitWith {};

private _index = GVAR(sessions) findIf { (_x get "id") == _id };
if (_index == -1) exitWith {};

private _session = GVAR(sessions) deleteAt _index;
publicVariable QGVAR(sessions);

private _uids = _session get "uids";
private _players = allPlayers select { (getPlayerUID _x) in _uids };

// An empty class stops the music
[QGVAR(clientPlay), ["", 0, 0, 0, 0], _players] call CBA_fnc_targetEvent;
