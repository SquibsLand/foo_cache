#include "stdafx.h"

#include <helpers/advconfig_impl.h>
#include <SDK/cfg_var.h>
#include "preferences.h"
#ifdef _WIN32
#include "resource.h"
#include <helpers/atl-misc.h>
#include <helpers/DarkMode.h>
#endif // _WIN32

// Sample preferences interface: two meaningless configuration settings accessible through a preferences page and one accessible through advanced preferences.

// Dark Mode:
// (1) Add fb2k::CDarkModeHooks member.
// (2) Initialize it in our WM_INITDIALOG handler.
// (3) Tell foobar2000 that this prefernces page supports dark mode, by returning correct get_state() flags.
// That's all.

// ## Root
// GUIDs
static constexpr GUID guid_cfg_root_branch = { 0x28564ced, 0x4abf, 0x4f0c, { 0xa4, 0x43, 0x98, 0xda, 0x88, 0xe2, 0xcd, 0x39 } };
static constexpr GUID guid_cfg_enable_caching = { 0x43e6734c, 0x9840, 0x46cb, { 0xbe, 0xf5, 0x94, 0xcf, 0x56, 0x78, 0xf8, 0x23 } };

// Defaults
constexpr bool default_cfg_enable_caching = true;

// Advanced preferences order
enum {
	order_enable_caching
};

// Factories
static advconfig_branch_factory g_cfg_rootBranch("Caching", guid_cfg_root_branch, advconfig_branch::guid_branch_tools, 0);
static advconfig_checkbox_factory cfg_enable_caching("Enabled","foo_cache.enabled ", guid_cfg_enable_caching, guid_cfg_root_branch, 0, default_cfg_enable_caching);

// ## Downloads
static constexpr GUID guid_cfg_downloads_branch = { 0x789ecc35, 0x1c73, 0x4bd0, { 0xb6, 0x3f, 0xa, 0x17, 0xb5, 0x20, 0xc9, 0xad } };\
static const GUID guid_cfg_caching_directory = { 0xe5faad75, 0xfbe, 0x4327, { 0x80, 0xca, 0x2d, 0xc7, 0x53, 0x91, 0xe1, 0xd1 } };


// Defaults
static pfc::string8 get_default_caching_dir()
{
	pfc::string8 path = core_api::get_profile_path();

	if (!path.is_empty() && path[path.length() - 1] != '\\')
		path << "\\";

	path << "caching\\";
	console::info(path);
	return path;
}

// Advanced preferences order
enum {
	caching_directory
};

// Factories
static advconfig_branch_factory g_cfg_downloadsBranch("Downloading", guid_cfg_root_branch, advconfig_branch::guid_branch_tools, 0);
static advconfig_string_factory cfg_caching_dir("Caching Directory", "foo_cache.directory", guid_cfg_caching_directory, guid_cfg_downloads_branch, 0, "");

// Initialize Defaults
static void initialize_default_cache_dir()
{
	pfc::string8 value; cfg_caching_dir.get(value);

	if (value.is_empty()) cfg_caching_dir.set(get_default_caching_dir());
}

#ifdef _WIN32
class CachingPreferences : public CDialogImpl<CachingPreferences>, public preferences_page_instance {
public:
	//Constructor - invoked by preferences_page_impl helpers - don't do Create() in here, preferences_page_impl does this for us
	CachingPreferences(preferences_page_callback::ptr callback) : m_callback(callback) {}

	//Note that we don't bother doing anything regarding destruction of our class.
	//The host ensures that our dialog is destroyed first, then the last reference to our preferences_page_instance object is released, causing our object to be deleted.


	//dialog resource ID
	enum {IDD = IDD_CACHING};
	// preferences_page_instance methods (not all of them - get_wnd() is supplied by preferences_page_impl helpers)
	t_uint32 get_state();
	void apply();
	void reset();

	//WTL message map
	BEGIN_MSG_MAP_EX(CachingPreferences)
		MSG_WM_INITDIALOG(OnInitDialog)
		COMMAND_HANDLER_EX(IDC_ENABLE_CACHING, EN_CHANGE, OnEditChange)
	END_MSG_MAP()
private:
	BOOL OnInitDialog(CWindow, LPARAM);
	void OnEditChange(UINT, int, CWindow);
	bool HasChanged();
	void OnChanged();

	const preferences_page_callback::ptr m_callback;

	// Dark mode hooks object, must be a member of dialog class.
	fb2k::CDarkModeHooks m_dark;
};

BOOL CachingPreferences::OnInitDialog(CWindow, LPARAM) {
	
	// Enable dark mode
	// One call does it all, applies all relevant hacks automatically
	initialize_default_cache_dir();
	m_dark.AddDialogWithControls(*this);
	CheckDlgButton(
		IDC_ENABLE_CACHING,
		cfg_enable_caching.get() ? BST_CHECKED : BST_UNCHECKED
	);

	return FALSE;
}

void CachingPreferences::OnEditChange(UINT, int, CWindow) {
	// not much to do here
	OnChanged();
}

t_uint32 CachingPreferences::get_state() {
	// IMPORTANT: Always return dark_mode_supported - tell foobar2000 that this preferences page is dark mode compliant.
	t_uint32 state = preferences_state::resettable | preferences_state::dark_mode_supported;
	if (HasChanged()) state |= preferences_state::changed;
	return state;
}

void CachingPreferences::reset() {
	CheckDlgButton(
		IDC_ENABLE_CACHING,
		default_cfg_enable_caching ? BST_CHECKED : BST_UNCHECKED
	);
	OnChanged();
}

void CachingPreferences::apply() {
	cfg_enable_caching.set(IsDlgButtonChecked(IDC_ENABLE_CACHING) == BST_CHECKED);
	
	OnChanged(); //our dialog content has not changed but the flags have - our currently shown values now match the settings so the apply button can be disabled
}

bool CachingPreferences::HasChanged() {
	//returns whether our dialog content is different from the current configuration (whether the apply button should be enabled or not)

	bool caching_dlg = (IsDlgButtonChecked(IDC_ENABLE_CACHING) == BST_CHECKED);
	bool caching_cfg = cfg_enable_caching.get();

	return caching_dlg != caching_cfg;
}

void CachingPreferences::OnChanged() {
	//tell the host that our state has changed to enable/disable the apply button appropriately.
	m_callback->on_state_changed();
}

class preferences_page_myimpl : public preferences_page_impl<CachingPreferences> {
	
	// preferences_page_impl<> helper deals with instantiation of our dialog; inherits from preferences_page_v3.
public:
	static constexpr GUID guid = { 0x3f268432, 0x4d4d, 0x4162, { 0xa1, 0xcd, 0xc, 0xba, 0x73, 0xe, 0x28, 0xf9 } };
	const char * get_name() {return "Caching";}
	GUID get_guid() {
		return guid;
	}
	GUID get_parent_guid() {return guid_tools;}
};

static preferences_page_factory_t<preferences_page_myimpl> g_preferences_page_myimpl_factory;

class DownloadsPreferences : public CDialogImpl<DownloadsPreferences>, public preferences_page_instance {
public:
	//Constructor - invoked by preferences_page_impl helpers - don't do Create() in here, preferences_page_impl does this for us
	DownloadsPreferences(preferences_page_callback::ptr callback) : m_callback(callback) {}

	//Note that we don't bother doing anything regarding destruction of our class.
	//The host ensures that our dialog is destroyed first, then the last reference to our preferences_page_instance object is released, causing our object to be deleted.


	//dialog resource ID
	enum { IDD = IDD_CACHING_DOWNLOADS};
	// preferences_page_instance methods (not all of them - get_wnd() is supplied by preferences_page_impl helpers)
	t_uint32 get_state();
	void apply();
	void reset();

	//WTL message map
	BEGIN_MSG_MAP_EX(DownloadsPreferences)
		MSG_WM_INITDIALOG(OnInitDialog)
		COMMAND_HANDLER_EX(IDC_CACHING_DIR, EN_CHANGE, OnEditChange)
	END_MSG_MAP()
private:
	BOOL OnInitDialog(CWindow, LPARAM);
	void OnEditChange(UINT, int, CWindow);
	bool HasChanged();
	void OnChanged();

	const preferences_page_callback::ptr m_callback;

	// Dark mode hooks object, must be a member of dialog class.
	fb2k::CDarkModeHooks m_dark;
public:
	LRESULT OnEnChangeEdit1(WORD /*wNotifyCode*/, WORD /*wID*/, HWND /*hWndCtl*/, BOOL& /*bHandled*/);
};

BOOL DownloadsPreferences::OnInitDialog(CWindow, LPARAM) {
	// Enable dark mode
	// One call does it all, applies all relevant hacks automatically
	m_dark.AddDialogWithControls(*this);
	
	initialize_default_cache_dir();

	pfc::string8 path;
	cfg_caching_dir.get(path);

	pfc::string8 nativePath;
	filesystem::g_get_native_path(path, nativePath);

	SetDlgItemText(
		IDC_CACHING_DIR,
		pfc::stringcvt::string_wide_from_utf8(nativePath)
	);

	return FALSE;
}

void DownloadsPreferences::OnEditChange(UINT, int, CWindow) {
	// not much to do here
	OnChanged();
}

t_uint32 DownloadsPreferences::get_state() {
	// IMPORTANT: Always return dark_mode_supported - tell foobar2000 that this preferences page is dark mode compliant.
	t_uint32 state = preferences_state::resettable | preferences_state::dark_mode_supported;
	if (HasChanged()) state |= preferences_state::changed;
	return state;
}

void DownloadsPreferences::reset() {

	SetDlgItemText(IDC_CACHING_DIR, pfc::stringcvt::string_wide_from_utf8(get_default_caching_dir()));
	OnChanged();
}

void DownloadsPreferences::apply() {
	pfc::string8 nativePath;
	uGetDlgItemText(m_hWnd, IDC_CACHING_DIR, nativePath);

	pfc::string8 fbPath;
	filesystem::g_get_canonical_path(nativePath, fbPath);

	cfg_caching_dir.set(fbPath);

	
	OnChanged(); //our dialog content has not changed but the flags have - our currently shown values now match the settings so the apply button can be disabled
}

bool DownloadsPreferences::HasChanged()
{
	pfc::string8 dialogPath; uGetDlgItemText(m_hWnd, IDC_CACHING_DIR, dialogPath);

	pfc::string8 fbPath; filesystem::g_get_canonical_path(dialogPath, fbPath);

	pfc::string8 configPath;
	cfg_caching_dir.get(configPath);

	return fbPath != configPath;
}

void DownloadsPreferences::OnChanged() {
	//tell the host that our state has changed to enable/disable the apply button appropriately.
	m_callback->on_state_changed();
}

class download_preferences_page_impl : public preferences_page_impl<DownloadsPreferences> {
	// preferences_page_impl<> helper deals with instantiation of our dialog; inherits from preferences_page_v3.
public:
	static constexpr GUID guid = { 0xbd1717e2, 0x1592, 0x418d, { 0x89, 0x58, 0xce, 0x0, 0x8f, 0x32, 0x6b, 0xba } };
	const char* get_name() { return "Downloading"; }
	GUID get_guid() {
		return guid;
	}
	GUID get_parent_guid() { return preferences_page_myimpl::guid; }
};

static preferences_page_factory_t<download_preferences_page_impl> download_preferences_page_impl_factory;

#endif // _WIN32

bool is_caching_enabled() {
	return cfg_enable_caching.get();
}

pfc::string8 get_cache_directory() {
	pfc::string8 dir; cfg_caching_dir.get(dir);
	return dir;
}