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
		requiredAddons[] = {"cba_main", "cba_disposable", "ace_main", "ace_nlaw", "ace_disposable", QPVAR(main), "A3_Weapons_F_Launchers_NLAW", "A3_Supplies_F_Enoch_Bags"};

		// Optional. If this is 1, if any of requiredAddons[] entry is missing in your game the entire config will be ignored and return no error (but in rpt) so useful to make a compat Mod (Since Arma 3 2.14)
		skipWhenMissingDependencies = 1;

		// List of objects (CfgVehicles classes) contained in the addon. Important also for Zeus content (units and groups)
		units[] = {QGVAR(B_RadioBag_01_black_F), QGVAR(B_RadioBag_01_digi_F), QGVAR(B_RadioBag_01_eaf_F), QGVAR(B_RadioBag_01_ghex_F), QGVAR(B_RadioBag_01_hex_F), QGVAR(B_RadioBag_01_mtp_F), QGVAR(B_RadioBag_01_oucamo_F), QGVAR(B_RadioBag_01_tropic_F), QGVAR(B_RadioBag_01_wdl_F)};

		// List of weapons (CfgWeapons classes) contained in the addon.
		weapons[] = {"aet_launch_NLAW_V_F", "aet_launch_NLAW_V_SU_F", "aet_launch_NLAW_V_SU_ready_F", "aet_launch_NLAW_V_SU_used_F"};

		magazines[] = {"aet_NLAW_V_F", "aet_NLAW_V_SU_F"};
	};
};

class CBA_DisposableLaunchers {
	aet_launch_NLAW_V_SU_ready_F[] = {"aet_launch_NLAW_V_SU_F", "aet_launch_NLAW_V_SU_used_F"};
};

#include "CfgMagazines.hpp"
#include "CfgMagazineWells.hpp"
#include "CfgVehicles.hpp"
#include "CfgWeapons.hpp"
