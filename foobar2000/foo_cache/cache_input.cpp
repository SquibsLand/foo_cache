#include "stdafx.h"
#include "cache_input.h"

static const char* REDIRECT_PATH = "D:\\temp.mp3";

bool cache_input::is_our_content_type(const char* p_content_type) {
	// TODO: Update with proper logic
	return true;
}

bool cache_input::is_our_path(const char* p_path, const char* p_extension) {
	// TODO: Update with proper logic
	return true;
}

service_ptr cache_input::open_v3(const GUID& whatFor, file::ptr hint, const char* path, event_logger::ptr logger, abort_callback& aborter) {
	auto result = input_entry::g_open(whatFor, file::ptr(), REDIRECT_PATH, logger, aborter, true);

	return result;
}

static service_factory_single_t<cache_input> g_cache_input_factory;