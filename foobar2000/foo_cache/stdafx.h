#ifdef __cplusplus
#include <helpers/foobar2000+atl.h>
#include "paths.h"
#include <optional>

#endif

#ifdef __OBJC__
#include <Cocoa/Cocoa.h>
#endif

using String = pfc::string8;

template<typename T>
using Nullable = std::optional<T>;