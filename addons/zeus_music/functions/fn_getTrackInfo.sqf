#include "../script_component.hpp"

/*
Description:
    Reads what the music player shows about a CfgMusic class. The mission's CfgMusic wins over the game's.
    Source is "Mission" for description.ext tracks, otherwise the name of the mod that added the track.

Arguments:
    0: CfgMusic class <STRING>

Return Value:
    "title", "duration" (0 if unknown), "theme" and "source" <HASHMAP>

Example:
    ["LeadTrack01_F"] call AET_zeus_music_fnc_getTrackInfo;
*/

params ["_class"];

private _config = missionConfigFile >> "CfgMusic" >> _class;
private _isMission = isClass _config;
if (!_isMission) then { _config = configFile >> "CfgMusic" >> _class; };

private _title = getText (_config >> "name");
if (_title == "") then { _title = _class; };

private _musicClass = getText (_config >> "musicClass");
private _theme = getText (configFile >> "CfgMusicClasses" >> _musicClass >> "displayName");
if (_theme == "") then { _theme = ["-", _musicClass] select (_musicClass != ""); };

private _source = "Mission";
if (!_isMission) then {
    // Go by the addon that defined the track first: mods like CBA change vanilla tracks and would show up otherwise
    private _addon = (configSourceAddonList _config) select 0;
    private _mod = configSourceMod (configFile >> "CfgPatches" >> _addon);
    // Base game addons have no mod
    _source = "Arma 3";
    if (_mod != "") then { _source = (modParams [_mod, ["name"]]) select 0; };
};

createHashMapFromArray [
    ["title", _title],
    ["duration", getNumber (_config >> "duration")],
    ["theme", _theme],
    ["source", _source]
]
