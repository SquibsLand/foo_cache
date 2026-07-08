#include "stdafx.h"
#include "cache_download.h"

namespace Downloader {

	static ItemStatus download_item(metadb_handle_ptr handle) {
		pfc::string8 filename;
		filename = handle->get_path();
		console::info(filename);
		

		//filesystem::g_copy();

		return ItemStatus::Failed;
	}

	void download_to_cache(metadb_handle_list_cref p_data) {
		const int total = p_data.get_count();
		console::formatter() << "Downloading " << total << " songs";

		pfc::list_t<ItemStatus> results;

		for (metadb_handle_ptr item : p_data) {
			results.add_item(download_item(item));
		}

	}

	bool confirm_download(metadb_handle_list_cref p_data) {
		pfc::string8 message;
		message << "Are you sure you want to download "
			<< p_data.get_count()
			<< " songs?";


		int result = uMessageBox(
			core_api::get_main_window(),
			message,
			"Confim Downloading",
			MB_YESNO | MB_ICONQUESTION
		);
		
		return result == IDYES;
	}

}




