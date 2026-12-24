#include "script_component.hpp"

// One patch entry per JCA M72 source. Each entry only loads when its own JCA addon is present,
// and each one makes this addon load after that source (load order).
class CfgPatches {
	class ADDON {

		name = ADDON_NAME;

        author = "$STR_aet_author";
        authors[] = {"Nomas / Redwan S. [AET]", "Esmeray [AET]"};

        url = "$STR_aet_URL";

		VERSION_CONFIG;

        // Addon Specific Information
        // Minimum compatible version. When the game's version is lower, pop-up warning will appear when launching the game.
        requiredVersion = 2.02;

        // Required addons, used for setting load order.
        requiredAddons[] = {QPVAR(main),"cba_main","Weapons_F_JCA_IA"};

		// Optional. If this is 1, if any of requiredAddons[] entry is missing in your game the entire config will be ignored and return no error (but in rpt) so useful to make a compat Mod (Since Arma 3 2.14)
		skipWhenMissingDependencies = 1;

        // List of objects (CfgVehicles classes) contained in the addon. Important also for Zeus content (units and groups)
        units[] = {};

        // List of weapons (CfgWeapons classes) contained in the addon.
        weapons[] = {};

	};

	// Standalone JCA - M72A7 version of the M72 (weapons_f_JCA_M72, workshop 3510375032)
	class ADDON_standalone {
        name = ADDON_NAME;
        author = "$STR_aet_author";
        authors[] = {"Nomas / Redwan S. [AET]", "Esmeray [AET]"};
        url = "$STR_aet_URL";
		VERSION_CONFIG;
        requiredVersion = 2.02;
        requiredAddons[] = {QPVAR(main),"cba_main","Weapons_F_JCA_M72"};
		skipWhenMissingDependencies = 1;
        units[] = {};
        weapons[] = {};
	};
};

#include "CfgAmmo.hpp"
