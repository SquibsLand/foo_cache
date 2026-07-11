#include "stdafx.h"
#include "cache_download.h"

namespace Downloader {

	static ItemStatus download_item(metadb_handle_ptr handle) {
		String originalPath;
		originalPath = filesystem::g_get_native_path(handle->get_path());
		console::info(originalPath);
		

		CachedItem item = CachedItem(handle);
		item.insert();
		String newPath = filesystem::g_get_native_path(item.getPath(true));
		if (newPath == originalPath) {
			console::formatter() << "Source path and Cached path are the same, this should not occur under normal conditions";
			return ItemStatus::Failed;
		}

		console::formatter() << "About to copy song to: " << newPath;
		
		String directory = Paths::joinPath(Paths::getCacheDirectory(), item.cacheDirectory);

		std::error_code ec;
		std::filesystem::create_directories(directory.c_str(), ec);

		if (ec) {
			console::formatter() << "Failed to create directory: " << ec.message().c_str();
			console::info(directory);
			return ItemStatus::Failed;
		}

		try {
			filesystem::g_copy(originalPath, newPath, fb2k::noAbort);
		}
		catch (const exception_io& e) {
			console::formatter() << "Failed to save to cache: " << e.what();
			console::info(directory);
			return ItemStatus::Failed;
		}

		return filesystem::g_exists(newPath, fb2k::noAbort)
			? ItemStatus::Succeeded
			: ItemStatus::Failed;
		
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




