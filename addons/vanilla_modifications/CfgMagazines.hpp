class CfgMagazines {
	class NLAW_F;

	class aet_NLAW_V_base_F: NLAW_F {
		author = "$STR_aet_author";
		scope = 0;
		scopeArsenal = 0;
		ammo = "M_NLAW_AT_F";
	};
	class aet_NLAW_V_F: aet_NLAW_V_base_F {
		scope = 2;
		scopeArsenal = 2;
		displayName = "[AET] NLAW (V, MU) Missile";
		descriptionShort = "Type: AT missile, vanilla lock-on<br />Used in: NLAW (V, MU)";
	};
	class aet_NLAW_V_SU_F: aet_NLAW_V_base_F {
		scope = 1;
		scopeArsenal = 1;
		displayName = "[AET] NLAW (V) Missile";
		descriptionShort = "Type: AT missile, vanilla lock-on, single-use<br />Used in: NLAW (V)";
	};
};
