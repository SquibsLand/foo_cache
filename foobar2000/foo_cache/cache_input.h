#pragma once

#include <SDK/foobar2000.h>
#include "cached_item.h"

class cache_input : public input_entry_v3 {
	// Base Methods
	bool is_our_content_type(const char* p_content_type) override;
	bool is_our_path(const char* p_path, const char* p_extension) override;
	unsigned get_flags() override { return input_entry::flag_redirect; }

	void get_extended_data(service_ptr_t<file> p_filehint, const playable_location& p_location, const GUID& p_guid, mem_block_container& p_out, abort_callback& p_abort) override {
		p_out.reset();
	};


	// V3 Methods
	service_ptr open_v3(const GUID& whatFor, file::ptr hint, const char* path, event_logger::ptr logger, abort_callback& aborter) override;

	

	// V2 Methods
	GUID get_guid() override {
		//{fb6ac5a4-04ed-4497-99ff-89e67a99f0c9}
		return { 0xfb6ac5a4, 0x04ed, 0x4497, {0x99, 0xff, 0x89, 0xe6, 0x7a, 0x99, 0xf0, 0xc9 } };
	};

	const char* get_name() { return "cache_input - caching  redirect"; };
	GUID get_preferences_guid() override { return pfc::guid_null; };
	bool is_low_merit() override { return false; };

	Nullable<CachedItem> find_cache(metadb_handle_ptr handle);
	Nullable<CachedItem> find_cache(const String path);

	String get_path(const String path);

	pfc::string8 path_to_cache(pfc::string8 path);

};