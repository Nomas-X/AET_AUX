class CfgFunctions
{
    class ADDON
    {
        class COMPONENT
        {
            file = PATH_TO_FUNC;

            class postInit { postInit = 1; };

            // Public: call these from missions
            class play {};
            class stop {};

            // Internal
            class clientPlay {};
            class getTrackInfo {};
            class dialog {};
        };
    };
};
