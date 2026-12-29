#include "script_component.hpp"

class CfgPatches {
	class ADDON {

        // Meta information for editor
		name = ADDON_NAME;

        author = "$STR_aet_author";
        authors[] = {"Nomas / Redwan S. [AET]", "Esmeray [AET]"};

        url = "$STR_aet_URL";

		VERSION_CONFIG;

        // Addon Specific Information
        // Minimum compatible version. When the game's version is lower, pop-up warning will appear when launching the game.
        requiredVersion = 2.02;

        // Required addons, used for setting load order.
        // NIArms (workshop 2595680138) must load first so its magazines exist when this patch runs.
        requiredAddons[] = {QPVAR(main),"cba_main","ace_hearing","hlcweapons_M134"};

		// Optional. If this is 1, if any of requiredAddons[] entry is missing in your game the entire config will be ignored and return no error (but in rpt) so useful to make a compat Mod (Since Arma 3 2.14)
		skipWhenMissingDependencies = 1;

        // List of objects (CfgVehicles classes) contained in the addon. Important also for Zeus content (units and groups)
        units[] = {};

        // List of weapons (CfgWeapons classes) contained in the addon.
        weapons[] = {};

	};
};

class CfgMagazines {
	class 1000Rnd_65x39_Belt_Tracer_Red;
	class hlc_500rnd_762x51_Belt: 1000Rnd_65x39_Belt_Tracer_Red {
		ace_hearing_maxLoudness = 0.08;
	};
	class hlc_500rnd_762x51_Cinematic: 1000Rnd_65x39_Belt_Tracer_Red {
		ace_hearing_maxLoudness = 0.08;
	};
};
