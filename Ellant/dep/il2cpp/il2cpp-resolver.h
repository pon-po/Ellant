#pragma once

#include "../src/defines.h"
#include "il2cpp-api-types.h"

namespace il2cpp
{
#define DO_API(r, n, p)           inline r (*n) p = nullptr;
#define DO_API_NO_RETURN(r, n, p) inline r (*n) p = nullptr;
#include "il2cpp-api-functions.h"
#undef DO_API
#undef DO_API_NO_RETURN

    inline bool init( )
    {
        const lm_module_t* module = memory::game_assembly( );
        if ( !module || !module->base )
            return false;

        const HMODULE hmod = reinterpret_cast< HMODULE >( module->base );

        int total    = 0;
        int resolved = 0;

#define DO_API(r, n, p)                                                          \
    do {                                                                         \
        ++total;                                                                 \
        n = reinterpret_cast< decltype( n ) >( ::GetProcAddress( hmod, #n ) );   \
        if ( n )                                                                 \
            ++resolved;                                                          \
        else                                                                     \
            LOG( "[il2cpp] missing export: %s", #n );                            \
    } while ( 0 )
#define DO_API_NO_RETURN(r, n, p) DO_API(r, n, p)
#include "il2cpp-api-functions.h"
#undef DO_API
#undef DO_API_NO_RETURN

        LOG( "[il2cpp] exports resolved %d/%d", resolved, total );
        return resolved > 0;
    }

}
