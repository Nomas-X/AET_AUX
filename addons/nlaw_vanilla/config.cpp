#include "script_component.hpp"

// NLAW (V) - a second PCML that keeps the VANILLA lock-on, even with ACE3 loaded.
//
// What ACE3 does to the vanilla PCML (3.21.4):
//   ace_nlaw       -> launch_NLAW_F gets ace_nlaw_enabled = 1 and canLock = 1 (no vanilla lock), the NLAW_F magazine
//                     is switched to the ACE_NLAW ammo (PLOS "track target" guidance), optic distanceZoom set to 0.
//   ace_disposable -> launch_NLAW_F becomes a CBA disposable tube (fake magazine, baseWeapon, mass, no reload sound).
// Nothing is done to the vanilla ammo M_NLAW_AT_F itself, so this addon adds a launcher + magazine of its own that
// fire M_NLAW_AT_F and undo the launcher-side ACE changes.
class CfgPatches {
	class ADDON {

		name = ADDON_NAME;

		author = "$STR_aet_author";
		authors[] = {"Nomas / Redwan S. [AET]", "Esmeray [AET]"};

		url = "$STR_aet_URL";

		VERSION_CONFIG;

		// Addon Specific Information
		// Minimum compatible version. When the game's version is lower, pop-up warning will appear when launching the game.
		requiredVersion = 2.16;

		// Required addons, used for setting load order.
		// ACE3 (ace_nlaw + ace_disposable) is required: this addon exists to undo what they do to the PCML, and must load after them.
		requiredAddons[] = {"cba_main", "cba_disposable", "ace_main", "ace_nlaw", "ace_disposable", QPVAR(main), "A3_Weapons_F_Launchers_NLAW"};

		// Without ACE3 (or CBA) this whole addon is skipped silently (RPT note only, no "missing addon" pop-up). Arma 3 2.14+.
		skipWhenMissingDependencies = 1;

		// List of objects (CfgVehicles classes) contained in the addon. Important also for Zeus content (units and groups)
		units[] = {};

		// List of weapons (CfgWeapons classes) contained in the addon.
		weapons[] = {"aet_launch_NLAW_V_F", "aet_launch_NLAW_V_SU_F", "aet_launch_NLAW_V_SU_ready_F", "aet_launch_NLAW_V_SU_used_F"};

		// List of magazines (CfgMagazines classes) contained in the addon.
		magazines[] = {"aet_NLAW_V_F", "aet_NLAW_V_SU_F"};

	};
};

// CBA disposable launchers: <loaded launcher>[] = {<normal launcher>, <used launcher>}  (same layout ACE uses for its NLAW)
class CBA_DisposableLaunchers {
	aet_launch_NLAW_V_SU_ready_F[] = {"aet_launch_NLAW_V_SU_F", "aet_launch_NLAW_V_SU_used_F"};
};

#include "CfgMagazines.hpp"
#include "CfgMagazineWells.hpp"
#include "CfgWeapons.hpp"
