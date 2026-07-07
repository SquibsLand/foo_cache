#include "stdafx.h"

namespace {
    // Sample initquit implementation. See also: initquit class documentation in relevant header.
    class myinitquit : public initquit {
    public:
        void on_init() {
            console::print("Caching: on_init()");
        }
        void on_quit() {
            console::print("Caching: on_quit()");
        }
    };

    FB2K_SERVICE_FACTORY( myinitquit );

} // namespace
