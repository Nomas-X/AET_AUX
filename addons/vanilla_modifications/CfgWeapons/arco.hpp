class ItemCore;
class optic_Arco: ItemCore {
    class ItemInfo;
};
class ACE_optic_Arco_2D: optic_Arco {
    class ItemInfo;
};

class GVAR(arco_ti): ACE_optic_Arco_2D {
    author = "Tiny [AET]";
    scope = 2;
    scopeArsenal = 2;
    displayName = "ELCAN SpecterOS Thermal (Black)";
    model = "\A3\Weapons_F\Acc\acco_arco_blk_F.p3d";
    picture = "\a3\Weapons_F_Exp\Acc\Data\UI\icon_optic_Arco_blk_F_ca.paa";

    // Reticle size is inherited from ACE, which sizes it for 4x.

    class ItemInfo: ItemInfo {
        class OpticsModes {
            // Fixed 4x (0.25 / 4), 2D, Normal then TI (palette 4)
            class ARCO2scope {
                opticsID = 2;
                useModelOptics = 1;
                opticsPPEffects[] = {"OpticsRadialBlur1", "OpticsBlur1"};
                opticsFlare = 1;
                opticsDisablePeripherialVision = 1;
                opticsZoomMin = 0.0625;
                opticsZoomMax = 0.0625;
                opticsZoomInit = 0.0625;
                memoryPointCamera = "opticView";
                visionMode[] = {"Normal", "TI"};
                thermalMode[] = {4};
                distanceZoomMin = 300;
                distanceZoomMax = 300;
                cameraDir = "";
            };

            // Backup red dot, unchanged from the vanilla ELCAN
            class ARCO2collimator {
                opticsID = 1;
                useModelOptics = 0;
                opticsPPEffects[] = {"Default"};
                opticsFlare = 0;
                opticsDisablePeripherialVision = 0;
                opticsZoomMin = 0.25;
                opticsZoomMax = 1.25;
                opticsZoomInit = 0.75;
                memoryPointCamera = "eye";
                visionMode[] = {};
                distanceZoomMin = 200;
                distanceZoomMax = 200;
                cameraDir = "";
            };
        };
    };
};
