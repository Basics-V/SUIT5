// libRPM
#include "RPM_DllApi.h"

// SUIT5/src
#include "Lib.hpp"
#include "Util.hpp"

namespace Suit5 {
    namespace Init {
        void DllMain(RPM_DLLAPI_DLLMAIN_PARAMS) {
            Util::Critical::Enter();
            switch (reason) {
                case rpm::MODULE_LOAD: {
                    Lib::Init_(mgr);
                    break;
                }
                case rpm::MODULE_UNLOAD: {
                    Lib::Free_();
                    break;
                }
            }
            Util::Critical::Exit();
        }
    }

    RPM_DLLAPI_DLLMAIN_DECLARE {
        Init::DllMain(mgr, module, reason);
        return rpm::DllMainReturnCode::OK;
    }
};
