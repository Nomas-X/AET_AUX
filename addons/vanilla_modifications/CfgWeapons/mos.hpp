class InventoryOpticsItem_Base_F;
class optic_SOS: ItemCore {
    class ItemInfo: InventoryOpticsItem_Base_F {
        class OpticsModes {
            class Snip;
            class Iron;
        };
    };
};
class ACE_optic_SOS_2D: optic_SOS {
    class ItemInfo: ItemInfo {
        class OpticsModes: OpticsModes {
            class Snip;
            class Iron;
        };
    };
};

class GVAR(mos_ti): ACE_optic_SOS_2D {
    author = "Tiny [AET]";
    scope = 2;
    scopeArsenal = 2;
    displayName = "MOS Thermal";

    class ItemInfo: ItemInfo {
        class OpticsModes: OpticsModes {
            class Snip: Snip {
                visionMode[] = {"Normal", "TI"};
                thermalMode[] = {4};
            };
            class Iron: Iron {};
        };
    };
};
