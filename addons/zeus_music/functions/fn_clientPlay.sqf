#include "../script_component.hpp"

/*
Description:
    Fades out the live track this client is hearing, then starts the new one. Local effect only.
    Internal: runs through the clientPlay event sent by fn_play and fn_stop, which keep the session list right.

Arguments:
    0: CfgMusic class, "" to only stop the current track <STRING>
    1: Position in the track to start from, seconds <NUMBER>
    2: Fade in, seconds <NUMBER>
    3: Fade out for when this track is later stopped or replaced, seconds <NUMBER>
    4: Track duration, 0 if unknown <NUMBER>

Return Value:
    <Nil>

Example:
    ["LeadTrack01_F", 0, 3, 5, 96] call AET_zeus_music_fnc_clientPlay;
*/

params ["_class", "_offset", "_fadeIn", "_fadeOut", "_duration"];

// The old track sets the fade out, unless it has already ended
private _oldFadeOut = 0;
if (CBA_missionTime < (GVAR(live) get "endTime")) then {
    _oldFadeOut = GVAR(live) get "fadeOut";
};

GVAR(playCount) = GVAR(playCount) + 1;
_oldFadeOut fadeMusic 0;

[{
    params ["_playCount", "_class", "_offset", "_fadeIn", "_fadeOut", "_duration"];

    // Another play or stop arrived during the fade out
    if (_playCount != GVAR(playCount)) exitWith {};

    private _startTime = CBA_missionTime - _offset;
    private _endTime = [1e10, _startTime + _duration] select (_duration > 0);

    // Kept so the dialog can bring this track back after a preview
    GVAR(live) = createHashMapFromArray [
        ["class", _class],
        ["startTime", _startTime],
        ["endTime", _endTime],
        ["fadeOut", _fadeOut]
    ];

    0 fadeMusic 0;
    playMusic [_class, _offset];
    _fadeIn fadeMusic 1;
}, [GVAR(playCount), _class, _offset, _fadeIn, _fadeOut, _duration], _oldFadeOut] call CBA_fnc_waitAndExecute;
