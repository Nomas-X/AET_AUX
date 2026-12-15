class CfgWeapons {
	class Launcher_Base_F;

	// External declaration of the vanilla PCML (ACE patches it, see config.cpp); only the nested classes we inherit are listed.
	class launch_NLAW_F: Launcher_Base_F {
		class WeaponSlotsInfo;
		class OpticsModes {
			class optic;
		};
		class Single;
		class Overfly;
	};

	class aet_launch_NLAW_V_F: launch_NLAW_F {
		author = "$STR_aet_author";
		scope = 2;
		scopeArsenal = 2;
		displayName = "NLAW (V, MU)";

		// --- undo ace_disposable: normal reloadable launcher, not a CBA disposable tube -----------------------------
		// (CBA's disposable system is keyed by baseWeapon / the CBA_DisposableLaunchers registry; this class is in neither.)
		baseWeapon = "aet_launch_NLAW_V_F";
		magazines[] = {"aet_NLAW_V_F"};
		magazineWell[] = {"aet_NLAW_V"};
		reloadMagazineSound[] = {"A3\Sounds_F\arsenal\weapons\Launchers\NLAW\Reload_NLAW.wss", 1, 1, 10};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100; // vanilla launcher mass; the missile (magazine) adds its own 80
		};

		// --- undo ace_nlaw ------------------------------------------------------------------------------------------
		canLock = 2;            // vanilla: always locks. ACE sets 1, which is disabled since Arma 3 1.58 (= no lock)
		ace_nlaw_enabled = 0;   // ACE's "NLAW Track Target" key checks this on the held weapon
		class OpticsModes: OpticsModes {
			class optic: optic {
				distanceZoomMin = 300; // vanilla; ACE zeroes these
				distanceZoomMax = 300;
			};
		};
		class Single: Single {
			ace_missileGuidance_attackProfile = ""; // ACE: ace_nlaw_directAttack
		};
		class Overfly: Overfly {
			ace_missileGuidance_attackProfile = ""; // ACE: ace_nlaw_overflyTopAttack
		};

		// Everything else - model, sounds, lock sounds/delay, weaponLockSystem, modes (Single / Overfly Top Attack),
		// ACE overpressure (backblast) - is inherited from launch_NLAW_F.
	};

	// =================================================================================================================
	// NLAW (V) - single-use version, handled by CBA's disposable launcher system exactly like ACE's own NLAW.
	// Three classes (registered in CBA_DisposableLaunchers in config.cpp):
	//   aet_launch_NLAW_V_SU_F        "normal" - what you pick in the arsenal / carry. Fake magazine, so it can't be reloaded.
	//   aet_launch_NLAW_V_SU_ready_F  "loaded" - the real missile is in it. CBA swaps to this one when a loaded tube is used,
	//                                 and its fired handler turns it into the used tube after the shot.
	//   aet_launch_NLAW_V_SU_used_F   "used"   - empty tube. CBA drops it (CBA setting "drop used launcher").
	// All three inherit aet_launch_NLAW_V_F, so the vanilla lock-on / ACE tracking undo is shared.
	// =================================================================================================================
	class aet_launch_NLAW_V_SU_F: aet_launch_NLAW_V_F {
		displayName = "NLAW (V)";
		baseWeapon = "aet_launch_NLAW_V_SU_F";
		magazines[] = {"CBA_FakeLauncherMagazine"};
		magazineWell[] = {};
		magazineReloadTime = 0.1;
		reloadMagazineSound[] = {"", 1, 1};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 180; // launcher 100 + missile 80 (CBA checks that normal = loaded + magazine)
		};
	};

	class aet_launch_NLAW_V_SU_ready_F: aet_launch_NLAW_V_F {
		scope = 1;
		scopeArsenal = 1;
		displayName = "NLAW (V)";
		baseWeapon = "aet_launch_NLAW_V_SU_F";
		magazines[] = {"aet_NLAW_V_SU_F"};
		magazineWell[] = {};
		class EventHandlers {
			fired = "call CBA_fnc_firedDisposable"; // required: swaps in the used tube after the shot
		};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100;
		};
	};

	class aet_launch_NLAW_V_SU_used_F: aet_launch_NLAW_V_F {
		scope = 1;
		scopeArsenal = 1;
		displayName = "NLAW (V) Used Tube";
		descriptionShort = "Spent single-use launcher";
		baseWeapon = "aet_launch_NLAW_V_SU_used_F";
		weaponPoolAvailable = 0;
		magazines[] = {"CBA_FakeLauncherMagazine"};
		magazineWell[] = {};
		magazineReloadTime = 0.1;
		reloadMagazineSound[] = {"", 1, 1};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100;
		};
	};
};
