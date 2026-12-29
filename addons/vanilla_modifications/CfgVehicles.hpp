class CfgVehicles {
	class Bag_Base;
	class B_RadioBag_01_base_F: Bag_Base {};

	class GVAR(B_RadioBag_01_base_F): B_RadioBag_01_base_F {
		author = "$STR_aet_author";
		maximumLoad = 240;
	};

	class GVAR(B_RadioBag_01_black_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Black)";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_black_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\Supplies_F_Enoch\Bags\Data\B_RadioBag_01_black_CO.paa"};
	};

	class GVAR(B_RadioBag_01_digi_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Digital) [AAF]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_digi_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_AAF_CO.paa"};
	};

	class GVAR(B_RadioBag_01_eaf_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Geometric) [LDF]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_eaf_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_EAF_CO.paa"};
	};

	class GVAR(B_RadioBag_01_ghex_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Green Hex) [CSAT]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_hex_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_gHex_CO.paa"};
	};

	class GVAR(B_RadioBag_01_hex_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Hex) [CSAT]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_hex_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_Hex_CO.paa"};
	};

	class GVAR(B_RadioBag_01_mtp_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (MTP) [NATO]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_mtp_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\b_radiobag_01_mtp_co.paa"};
	};

	class GVAR(B_RadioBag_01_oucamo_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Urban) [CSAT]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_oucamo_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_urban_CO.paa"};
	};

	class GVAR(B_RadioBag_01_tropic_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Tropic) [NATO]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_tropic_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_tropic_CO.paa"};
	};

	class GVAR(B_RadioBag_01_wdl_F): GVAR(B_RadioBag_01_base_F) {
		scope = 2;
		displayName = "[AET] Radio Pack (Woodland) [NATO]";
		picture = "\a3\Supplies_F_Enoch\Bags\Data\UI\icon_B_RadioBag_01_wdl_F_ca.paa";
		hiddenSelectionsTextures[] = {"a3\supplies_f_enoch\bags\data\B_RadioBag_01_WDL_CO.paa"};
	};

	class GVAR(B_RadioBag_01_eaf_FAK_F): GVAR(B_RadioBag_01_eaf_F) {
		scope = 1;
		class TransportItems {
			class _xx_FirstAidKit {
				name = "FirstAidKit";
				count = 2;
			};
		};
	};

	class GVAR(B_RadioBag_01_wdl_FAK_F): GVAR(B_RadioBag_01_wdl_F) {
		scope = 1;
		class TransportItems {
			class _xx_FirstAidKit {
				name = "FirstAidKit";
				count = 2;
			};
		};
	};
};
