#include "stdafx.h"
#include "database.h"
namespace {
    // Sample initquit implementation. See also: initquit class documentation in relevant header.
    class myinitquit : public initquit {
    public:
        void on_init() {
            console::print("Caching: on_init()");
            pfc::string8 profile_directory = Paths::toLocal(Paths::getComponentProfile());

            if (!filesystem::g_exists(profile_directory, fb2k::noAbort)) {
                filesystem::g_create_directory(profile_directory, fb2k::noAbort);
            }
            bool database_state = CacheDatabase::init();
            if (database_state) {
                console::formatter() << "Connected to database at " << Paths::getCacheDatabase();
            }
            else {
                console::formatter() << "Failed to connect to database at " << Paths::getCacheDatabase();
            }
        }
        void on_quit() {
            console::print("Caching: on_quit()");
            CacheDatabase::close();
        }
    };

    FB2K_SERVICE_FACTORY( myinitquit );

} // namespace
