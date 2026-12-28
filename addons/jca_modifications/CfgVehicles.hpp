class CfgVehicles {
	class Launcher_Base_F;

	class GVAR(Weapon_launch_M72_base_F): Launcher_Base_F {
		author = "$STR_aet_author";
		editorCategory = "EdCat_Weapons";
		editorSubcategory = "EdSubcat_Launchers";
		vehicleClass = "WeaponsSecondary";
	};

	class GVAR(Weapon_launch_M72_black_F): GVAR(Weapon_launch_M72_base_F) {
		scope = 2;
		scopeCurator = 2;
		displayName = "[AET] M72A7 (Black)";
		class TransportWeapons {
			class GVAR(launch_M72_black_F) {
				weapon = QGVAR(launch_M72_black_F);
				count = 1;
			};
		};
	};

	class GVAR(Weapon_launch_M72_olive_F): GVAR(Weapon_launch_M72_base_F) {
		scope = 2;
		scopeCurator = 2;
		displayName = "[AET] M72A7 (Olive)";
		class TransportWeapons {
			class GVAR(launch_M72_olive_F) {
				weapon = QGVAR(launch_M72_olive_F);
				count = 1;
			};
		};
	};

	class GVAR(Weapon_launch_M72_sand_F): GVAR(Weapon_launch_M72_base_F) {
		scope = 2;
		scopeCurator = 2;
		displayName = "[AET] M72A7 (Sand)";
		class TransportWeapons {
			class GVAR(launch_M72_sand_F) {
				weapon = QGVAR(launch_M72_sand_F);
				count = 1;
			};
		};
	};
};
