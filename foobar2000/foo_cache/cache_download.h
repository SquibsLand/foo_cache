#pragma once
#include <SDK/foobar2000.h>
#include "cached_item.h"
#include <filesystem>

namespace Downloader {

	enum ItemStatus {
		Succeeded,
		Excluded,
		Failed,
		Exists
	};
	void download_to_cache(metadb_handle_list_cref p_data);
	bool confirm_download(metadb_handle_list_cref p_data);
}