#pragma once
#include <SDK/foobar2000.h>

namespace Downloader {

	enum ItemStatus {
		Sucessed,
		Excluded,
		Failed,
	};
	void download_to_cache(metadb_handle_list_cref p_data);
	bool confirm_download(metadb_handle_list_cref p_data);
}