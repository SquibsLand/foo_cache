#pragma once
#include "stdafx.h"

namespace Paths {
	String getComponentProfile();
	String getCacheDirectory();
	String getCacheDatabase();

	String joinPath(String base, String relative);
	String toLocal(pfc::string path);
}