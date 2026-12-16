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
		requiredVersion = 2.16;

		// Required addons, used for setting load order.
		requiredAddons[] = {QPVAR(main), "cba_main", "cba_disposable", "Weapons_F_JCA_M72", "Weapons_F_JCA_M72_Launchers_M72"};

		// Optional. If this is 1, if any of requiredAddons[] entry is missing in your game the entire config will be ignored and return no error (but in rpt) so useful to make a compat Mod (Since Arma 3 2.14)
		skipWhenMissingDependencies = 1;

		// List of objects (CfgVehicles classes) contained in the addon. Important also for Zeus content (units and groups)
		units[] = {QGVAR(Weapon_launch_M72_black_F), QGVAR(Weapon_launch_M72_olive_F), QGVAR(Weapon_launch_M72_sand_F)};

		// List of weapons (CfgWeapons classes) contained in the addon.
		weapons[] = {QGVAR(launch_M72_black_F), QGVAR(launch_M72_black_primed_F), QGVAR(launch_M72_black_expended_F), QGVAR(launch_M72_olive_F), QGVAR(launch_M72_olive_primed_F), QGVAR(launch_M72_olive_expended_F), QGVAR(launch_M72_sand_F), QGVAR(launch_M72_sand_primed_F), QGVAR(launch_M72_sand_expended_F)};

		magazines[] = {QGVAR(M72_HEAT_F)};
	};
};

class CBA_DisposableLaunchers {
	GVAR(launch_M72_black_primed_F)[] = {QGVAR(launch_M72_black_F), QGVAR(launch_M72_black_expended_F)};
	GVAR(launch_M72_olive_primed_F)[] = {QGVAR(launch_M72_olive_F), QGVAR(launch_M72_olive_expended_F)};
	GVAR(launch_M72_sand_primed_F)[] = {QGVAR(launch_M72_sand_F), QGVAR(launch_M72_sand_expended_F)};
};

#include "CfgAmmo.hpp"
#include "CfgMagazines.hpp"
#include "CfgMagazineWells.hpp"
#include "CfgVehicles.hpp"
#include "CfgWeapons.hpp"
