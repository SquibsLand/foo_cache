#include "stdafx.h"
#include "cache_input.h"
#include "preferences.h"

static const char* REDIRECT_PATH = "D:\\temp.mp3";


static bool check_with_config() {
	bool enabled = is_caching_enabled();

	return enabled;
}

static bool use_cached() {
	return check_with_config();
}

String path_to_cache(String path) {
	const String cache_dir = get_cache_directory();

	return "TODO";
}

Nullable<CachedItem> cache_input::find_cache(metadb_handle_ptr handle)
{
	String filename;
	filename = handle->get_path();

	return cache_input::find_cache(filename);
}

Nullable<CachedItem> cache_input::find_cache(const String path)
{
	Nullable<CachedItem> cached = CachedItem::fromPath(path);
	if (cached.has_value()) {
		return cached;
	}
	return std::nullopt;
	
}

String cache_input::get_path(const String path) {
	Nullable<CachedItem> item = find_cache(path);
	if (item.has_value()) {
		CachedItem cache = item.value();
		return cache.getPath();
	}
	console::info("Cache not found, assuming file has not been cached");
	return path;

}

bool cache_input::is_our_content_type(const char* p_content_type) {

	return true;
}

bool cache_input::is_our_path(const char* p_path, const char* p_extension) {

	return true;
}

service_ptr cache_input::open_v3(const GUID& whatFor, file::ptr hint, const char* path, event_logger::ptr logger, abort_callback& aborter) {
	service_ptr result;
	if (use_cached()) {
		console::info("Caching is enabled, attempting to find cache file");
		
		result = input_entry::g_open(whatFor, file::ptr(), get_path(path), logger, aborter, true);
	}
	else {
		result = input_entry::g_open(whatFor, hint, path, logger, aborter, true);
	}

	return result;
}

static service_factory_single_t<cache_input> g_cache_input_factory;