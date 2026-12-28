class CfgWeapons {
	class Launcher_Base_F;
	class JCA_launch_M72_base_F: Launcher_Base_F {
		class WeaponSlotsInfo;
	};

	class GVAR(launch_M72_base_F): JCA_launch_M72_base_F {
		author = "$STR_aet_author";
		scope = 0;
		magazineReloadTime = 0.1;
		magazineWell[] = {};
	};

	class GVAR(launch_M72_black_F): GVAR(launch_M72_base_F) {
		scope = 2;
		displayName = "[AET] M72A7 (Black)";
		picture = "\weapons_f_JCA_M72\Launchers\M72\data\UI\Icon_launch_LAW_black_F_CA.paa";
		baseWeapon = QGVAR(launch_M72_black_F);
		hiddenSelectionsTextures[] = {"weapons_f_JCA_M72\Launchers\M72\data\Launch_M72_black_CO.paa"};
	};
	class GVAR(launch_M72_black_primed_F): GVAR(launch_M72_black_F) {
		scope = 1;
		scopeArsenal = 1;
		magazines[] = {QGVAR(M72_HEAT_F)};
		magazineWell[] = {QGVAR(M72)};
		class EventHandlers {
			fired = "call CBA_fnc_firedDisposable";
		};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};
	class GVAR(launch_M72_black_expended_F): GVAR(launch_M72_black_F) {
		scope = 1;
		scopeArsenal = 1;
		displayName = "[AET] M72A7 (Black) [Expended]";
		baseWeapon = QGVAR(launch_M72_black_expended_F);
		weaponPoolAvailable = 0;
		model = "weapons_f_JCA_M72\Launchers\M72\launch_M72_expended_F.p3d";
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};

	class GVAR(launch_M72_olive_F): GVAR(launch_M72_base_F) {
		scope = 2;
		displayName = "[AET] M72A7 (Olive)";
		picture = "\weapons_f_JCA_M72\Launchers\M72\data\UI\Icon_launch_LAW_olive_F_CA.paa";
		baseWeapon = QGVAR(launch_M72_olive_F);
		hiddenSelectionsTextures[] = {"weapons_f_JCA_M72\Launchers\M72\data\Launch_M72_olive_CO.paa"};
	};
	class GVAR(launch_M72_olive_primed_F): GVAR(launch_M72_olive_F) {
		scope = 1;
		scopeArsenal = 1;
		magazines[] = {QGVAR(M72_HEAT_F)};
		magazineWell[] = {QGVAR(M72)};
		class EventHandlers {
			fired = "call CBA_fnc_firedDisposable";
		};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};
	class GVAR(launch_M72_olive_expended_F): GVAR(launch_M72_olive_F) {
		scope = 1;
		scopeArsenal = 1;
		displayName = "[AET] M72A7 (Olive) [Expended]";
		baseWeapon = QGVAR(launch_M72_olive_expended_F);
		weaponPoolAvailable = 0;
		model = "weapons_f_JCA_M72\Launchers\M72\launch_M72_expended_F.p3d";
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};

	class GVAR(launch_M72_sand_F): GVAR(launch_M72_base_F) {
		scope = 2;
		displayName = "[AET] M72A7 (Sand)";
		picture = "\weapons_f_JCA_M72\Launchers\M72\data\UI\Icon_launch_LAW_sand_F_CA.paa";
		baseWeapon = QGVAR(launch_M72_sand_F);
		hiddenSelectionsTextures[] = {"weapons_f_JCA_M72\Launchers\M72\data\Launch_M72_sand_CO.paa"};
	};
	class GVAR(launch_M72_sand_primed_F): GVAR(launch_M72_sand_F) {
		scope = 1;
		scopeArsenal = 1;
		magazines[] = {QGVAR(M72_HEAT_F)};
		magazineWell[] = {QGVAR(M72)};
		class EventHandlers {
			fired = "call CBA_fnc_firedDisposable";
		};
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};
	class GVAR(launch_M72_sand_expended_F): GVAR(launch_M72_sand_F) {
		scope = 1;
		scopeArsenal = 1;
		displayName = "[AET] M72A7 (Sand) [Expended]";
		baseWeapon = QGVAR(launch_M72_sand_expended_F);
		weaponPoolAvailable = 0;
		model = "weapons_f_JCA_M72\Launchers\M72\launch_M72_expended_F.p3d";
		class WeaponSlotsInfo: WeaponSlotsInfo {
			mass = 20;
		};
	};
};
