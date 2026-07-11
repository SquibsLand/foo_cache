#include "stdafx.h"

namespace Paths {
	String getComponentProfile() {
		String path = core_api::get_profile_path();
		if (!path.is_empty() && path[path.length() - 1] != '\\')
			path << "\\";
		path << "foo_cache\\";
		return path;
	}

	String getCacheDirectory() {
		return getComponentProfile() << "caching\\";
	}

	String getCacheDatabase() {
		return getComponentProfile() << "cache.sqlite";
	}

	String joinPath(String base, String relative) {
		String result = base;

		// Convert forward slashes in the relative path
		String rel = relative;
		for (t_size i = 0; i < rel.length(); i++)
		{
			if (rel[i] == '/')
				rel.set_char(i, '\\');
		}

		// Ensure exactly one separator
		if (result.length() > 0 && result[result.length() - 1] != '\\')
			result += "\\";

		while (rel.length() > 0 && rel[0] == '\\')
			rel.remove_chars(0, 1);

		result += rel;

		return toLocal(result);
	}
	
	String toLocal(pfc::string path) {
		return filesystem::g_get_native_path(path);
	}
}