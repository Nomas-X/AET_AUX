#include "script_component.hpp"

class CfgPatches {
    class ADDON {
        name = ADDON_NAME;
        author = "$STR_aet_author";
        authors[] = {"Tiny [AET]"};
        url = "$STR_aet_URL";
        VERSION_CONFIG;
        requiredVersion = 2.16;
        requiredAddons[] = {"cba_main", QPVAR(main), "A3_Weapons_F_Enoch", "A3_Weapons_F_Exp", "cba_jr", "cba_optics", "ace_optics"};
        skipWhenMissingDependencies = 1;
        units[] = {};
        weapons[] = {
            QGVAR(evg_ti),
            QGVAR(evg_ti_nvg),
            QGVAR(arco_ti),
            QGVAR(mos_ti)
        };
    };
};

#include "CfgWeapons.hpp"
#include "CfgJointRails.hpp"
