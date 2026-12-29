class CfgWeapons {
	class Launcher_Base_F;
	class launch_NLAW_F: Launcher_Base_F {
		class WeaponSlotsInfo;
		class OpticsModes {
			class optic;
		};
		class Single;
		class Overfly;
	};

	class aet_launch_NLAW_V_base_F: launch_NLAW_F {
		author = "$STR_aet_author";
		scope = 0;
		scopeArsenal = 0;
		canLock = 2;
		ace_nlaw_enabled = 0;
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100;
		};
		class OpticsModes: OpticsModes {
			class optic: optic {
				distanceZoomMin = 300;
				distanceZoomMax = 300;
			};
		};
		class Single: Single {
			ace_missileGuidance_attackProfile = "";
		};
		class Overfly: Overfly {
			ace_missileGuidance_attackProfile = "";
		};
	};

	class aet_launch_NLAW_V_F: aet_launch_NLAW_V_base_F {
		scope = 2;
		scopeArsenal = 2;
		displayName = "[AET] NLAW (V, MU)";
		baseWeapon = "aet_launch_NLAW_V_F";
		magazines[] = {"aet_NLAW_V_F"};
		magazineWell[] = {"aet_NLAW_V"};
		reloadMagazineSound[] = {"A3\Sounds_F\arsenal\weapons\Launchers\NLAW\Reload_NLAW.wss", 1, 1, 10};
	};

	class aet_launch_NLAW_V_SU_F: aet_launch_NLAW_V_base_F {
		scope = 2;
		scopeArsenal = 2;
		displayName = "[AET] NLAW (V)";
		baseWeapon = "aet_launch_NLAW_V_SU_F";
		magazines[] = {"CBA_FakeLauncherMagazine"};
		magazineWell[] = {};
		magazineReloadTime = 0.1;
		reloadMagazineSound[] = {"", 1, 1};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 180;
		};
	};
	class aet_launch_NLAW_V_SU_ready_F: aet_launch_NLAW_V_SU_F {
		scope = 1;
		scopeArsenal = 1;
		magazines[] = {"aet_NLAW_V_SU_F"};
		class EventHandlers {
			fired = "call CBA_fnc_firedDisposable";
		};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100;
		};
	};
	class aet_launch_NLAW_V_SU_used_F: aet_launch_NLAW_V_SU_F {
		scope = 1;
		scopeArsenal = 1;
		displayName = "[AET] NLAW (V) Used Tube";
		descriptionShort = "Spent single-use launcher";
		baseWeapon = "aet_launch_NLAW_V_SU_used_F";
		weaponPoolAvailable = 0;
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 100;
		};
	};
};
