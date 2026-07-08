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

pfc::string8 path_to_cache(pfc::string8 path) {
	const pfc::string8 cache_dir = get_cache_directory();

	return "TODO";
}

pfc::string8 cache_input::find_cache(metadb_handle_ptr handle, bool* exists)
{
	pfc::string8 filename;
	filename = handle->get_path();

	return cache_input::find_cache(filename, exists);
}

pfc::string8 cache_input::find_cache(pfc::string8 path, bool* exists)
{
	return "TODO";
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
		result = input_entry::g_open(whatFor, file::ptr(), REDIRECT_PATH, logger, aborter, true);
	}
	else {
		result = input_entry::g_open(whatFor, hint, path, logger, aborter, true);
	}

	return result;
}

static service_factory_single_t<cache_input> g_cache_input_factory;