class O_NVGoggles_grn_F;

// Normal + TI, no NVG
class GVAR(evg_ti): O_NVGoggles_grn_F {
    author = "Tiny [AET]";
    scope = 2;
    scopeArsenal = 2;
    displayName = "EVG (TI)";
    visionMode[] = {"Normal", "TI"};
    thermalMode[] = {4};
};

// Normal + NVG + TI
class GVAR(evg_ti_nvg): O_NVGoggles_grn_F {
    author = "Tiny [AET]";
    scope = 2;
    scopeArsenal = 2;
    displayName = "EVG (TI, NVG)";
    visionMode[] = {"Normal", "NVG", "TI"};
    thermalMode[] = {4};
};
