#include "../script_component.hpp"

/*
Description:
    PUBLIC. Plays a track for a set of players and registers it, so it shows up in every Zeus' Now Playing list
    and can be stopped from there. Players who already hear a track are moved over to this one.

    Runs on the server and does nothing on other machines, so it is safe in triggers and init.sqf, which run
    everywhere. From code that only runs on one client (e.g. addAction), remoteExec it to the server (2).

Arguments:
    0: CfgMusic class, from the mission or a mod <STRING>
    1: Units to play it for, AI is ignored <ARRAY of OBJECTs>
    2: Fade in, seconds <NUMBER> (default: 0)
    3: Fade out, seconds. Used when the track is stopped or replaced, not at its natural end <NUMBER> (default: 0)
    4: Position in the track to start from, seconds <NUMBER> (default: 0)

Return Value:
    Session id for AET_zeus_music_fnc_stop (nil when not on the server) <NUMBER>

Example:
    bossMusic = ["LeadTrack01_F", allPlayers, 3, 5] call AET_zeus_music_fnc_play;
    ["LeadTrack01_F", units myGroup] call AET_zeus_music_fnc_play;
    ["LeadTrack01_F", [player], 3, 5] remoteExec ["AET_zeus_music_fnc_play", 2];
*/

params ["_class", "_units", ["_fadeIn", 0], ["_fadeOut", 0], ["_offset", 0]];

if (!isServer) exitWith {};

private _id = GVAR(nextId);
GVAR(nextId) = _id + 1;

private _players = _units select { isPlayer _x };
if (_players isEqualTo []) exitWith { _id };

// A player hears one track at a time, so take these players out of their current sessions
private _uids = _players apply { getPlayerUID _x };
{ _x set ["uids", (_x get "uids") - _uids]; } forEach GVAR(sessions);
GVAR(sessions) = GVAR(sessions) select { (_x get "uids") isNotEqualTo [] };

private _track = [_class] call FUNC(getTrackInfo);
private _duration = _track get "duration";

GVAR(sessions) pushBack createHashMapFromArray [
    ["id", _id],
    ["title", _track get "title"],
    ["duration", _duration],
    ["startTime", CBA_missionTime - _offset],
    ["uids", _uids]
];
publicVariable QGVAR(sessions);

[QGVAR(clientPlay), [_class, _offset, _fadeIn, _fadeOut, _duration], _players] call CBA_fnc_targetEvent;

// Take the session off the list when the track ends. Without a known duration it stays until stopped.
if (_duration > 0) then {
    [{
        params ["_id"];
        GVAR(sessions) = GVAR(sessions) select { (_x get "id") != _id };
        publicVariable QGVAR(sessions);
    }, [_id], _duration - _offset] call CBA_fnc_waitAndExecute;
};

_id
