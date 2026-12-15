class CfgMagazines {
	class NLAW_F;

	class aet_NLAW_V_F: NLAW_F {
		author = "$STR_aet_author";
		scope = 2;
		scopeArsenal = 2;
		displayName = "NLAW (V, MU) Missile";
		descriptionShort = "Type: AT missile, vanilla lock-on<br />Used in: NLAW (V, MU)";

		// Vanilla PCML missile. ACE3 repoints NLAW_F at ACE_NLAW (PLOS guidance); this one deliberately does not.
		ammo = "M_NLAW_AT_F";
	};

	// Missile of the single-use NLAW (V). Separate from aet_NLAW_V_F on purpose: CBA maps each magazine to ONE
	// "loaded" disposable launcher and swaps magazines found in cargo for that launcher, so sharing aet_NLAW_V_F
	// would turn every reloadable NLAW (V, MU) missile into a single-use tube. Hidden (scope 1); the tube is what you pick.
	class aet_NLAW_V_SU_F: aet_NLAW_V_F {
		scope = 1;
		scopeArsenal = 1;
		displayName = "NLAW (V) Missile";
		descriptionShort = "Type: AT missile, vanilla lock-on, single-use<br />Used in: NLAW (V)";
	};
};
