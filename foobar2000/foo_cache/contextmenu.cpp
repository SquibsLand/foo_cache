#include "stdafx.h"
#include "cache_download.h"
// {1DBB9BE8-0882-410D-876C-7FB856E6E349}
static const GUID guid_context_group =
{ 0x1dbb9be8, 0x882, 0x410d, { 0x87, 0x6c, 0x7f, 0xb8, 0x56, 0xe6, 0xe3, 0x49 } };

static contextmenu_group_popup_factory g_mygroup(guid_context_group, contextmenu_groups::root, "Caching", 0);

static void runDownloadSongs(metadb_handle_list_cref p_data) {
	const bool response = Downloader::confirm_download(p_data);
	
	if (response) {
		Downloader::download_to_cache(p_data);
	}
	else {
		console::info("Cancled Downloading");
	}
	
}

class CachingMenu : public contextmenu_item_simple {
	typedef contextmenu_item_simple super_t;
public:
	enum {
		cmd_download = 0,
		cmd_total
	};
	GUID get_parent() { return guid_context_group; }
	unsigned get_num_items() { return cmd_total; }

	void get_item_name(unsigned p_index, pfc::string_base& p_out) {
		switch (p_index) {
			case cmd_download: p_out = "Download Song(s)"; break;
			default: uBugCheck(); // should never happen unless somebody called us with invalid parameters - bail
		}
	}

	GUID get_item_guid(unsigned p_index) {
		// These GUIDs identify our context menu items. Substitute with your own GUIDs when reusing code.
	
		// {020A0E85-D3DB-4D38-919E-A68278EE1959}
		static const GUID guid_download = { 0x20a0e85, 0xd3db, 0x4d38, { 0x91, 0x9e, 0xa6, 0x82, 0x78, 0xee, 0x19, 0x59 } };

		switch (p_index) {
		case cmd_download: return guid_download;
		default: uBugCheck(); // should never happen unless somebody called us with invalid parameters - bail
		}

	}

	bool get_item_description(unsigned p_index, pfc::string_base& p_out) {
		switch (p_index) {
		case cmd_download:
			p_out = "Download the selected song(s) to the cache";
			return true;
		default:
			uBugCheck(); // should never happen unless somebody called us with invalid parameters - bail
		}
	}

	void context_command(unsigned p_index, metadb_handle_list_cref p_data, const GUID& p_caller) {
		switch (p_index) {
		case cmd_download:
			runDownloadSongs(p_data);
			break;
		default:
			uBugCheck();
		}
	}
};

static contextmenu_item_factory_t<CachingMenu> g_caching_menu_factory;