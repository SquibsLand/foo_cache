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


static constexpr GUID guid_cfg_enable_caching = { 0x43e6734c, 0x9840, 0x46cb, { 0xbe, 0xf5, 0x94, 0xcf, 0x56, 0x78, 0xf8, 0x23 } };


static constexpr GUID guid_advconfig_branch = { 0x28564ced, 0x4abf, 0x4f0c, { 0xa4, 0x43, 0x98, 0xda, 0x88, 0xe2, 0xcd, 0x39 } };


// defaults
constexpr bool default_cfg_enable_caching = true;

// Advanced preferences order
enum {
	order_enable_caching
};

static advconfig_branch_factory g_advconfigBranch("Caching", guid_advconfig_branch, advconfig_branch::guid_branch_tools, 0);
static advconfig_checkbox_factory cfg_enable_caching("Enabled","foo_cache.enabled ", guid_cfg_enable_caching, guid_advconfig_branch, 0, default_cfg_enable_caching);

#ifdef _WIN32
class CMyPreferences : public CDialogImpl<CMyPreferences>, public preferences_page_instance {
public:
	//Constructor - invoked by preferences_page_impl helpers - don't do Create() in here, preferences_page_impl does this for us
	CMyPreferences(preferences_page_callback::ptr callback) : m_callback(callback) {}

	//Note that we don't bother doing anything regarding destruction of our class.
	//The host ensures that our dialog is destroyed first, then the last reference to our preferences_page_instance object is released, causing our object to be deleted.


	//dialog resource ID
	enum {IDD = IDD_MYPREFERENCES};
	// preferences_page_instance methods (not all of them - get_wnd() is supplied by preferences_page_impl helpers)
	t_uint32 get_state();
	void apply();
	void reset();

	//WTL message map
	BEGIN_MSG_MAP_EX(CMyPreferences)
		MSG_WM_INITDIALOG(OnInitDialog)
		COMMAND_HANDLER_EX(IDC_BOGO1, EN_CHANGE, OnEditChange)
		COMMAND_HANDLER_EX(IDC_BOGO2, EN_CHANGE, OnEditChange)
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

BOOL CMyPreferences::OnInitDialog(CWindow, LPARAM) {
	
	// Enable dark mode
	// One call does it all, applies all relevant hacks automatically
	m_dark.AddDialogWithControls(*this);
	CheckDlgButton(
		IDC_ENABLE_CACHING,
		cfg_enable_caching.get() ? BST_CHECKED : BST_UNCHECKED
	);

	return FALSE;
}

void CMyPreferences::OnEditChange(UINT, int, CWindow) {
	// not much to do here
	OnChanged();
}

t_uint32 CMyPreferences::get_state() {
	// IMPORTANT: Always return dark_mode_supported - tell foobar2000 that this preferences page is dark mode compliant.
	t_uint32 state = preferences_state::resettable | preferences_state::dark_mode_supported;
	if (HasChanged()) state |= preferences_state::changed;
	return state;
}

void CMyPreferences::reset() {
	CheckDlgButton(
		IDC_ENABLE_CACHING,
		default_cfg_enable_caching ? BST_CHECKED : BST_UNCHECKED
	);
	OnChanged();
}

void CMyPreferences::apply() {
	cfg_enable_caching.set(IsDlgButtonChecked(IDC_ENABLE_CACHING) == BST_CHECKED);
	
	OnChanged(); //our dialog content has not changed but the flags have - our currently shown values now match the settings so the apply button can be disabled
}

bool CMyPreferences::HasChanged() {
	//returns whether our dialog content is different from the current configuration (whether the apply button should be enabled or not)

	bool caching_dlg = (IsDlgButtonChecked(IDC_ENABLE_CACHING) == BST_CHECKED);
	bool caching_cfg = cfg_enable_caching.get();

	return caching_dlg != caching_cfg;
}

void CMyPreferences::OnChanged() {
	//tell the host that our state has changed to enable/disable the apply button appropriately.
	m_callback->on_state_changed();
}

class preferences_page_myimpl : public preferences_page_impl<CMyPreferences> {
	// preferences_page_impl<> helper deals with instantiation of our dialog; inherits from preferences_page_v3.
public:
	const char * get_name() {return "Caching";}
	GUID get_guid() {
		return GUID { 0x3f268432, 0x4d4d, 0x4162, { 0xa1, 0xcd, 0xc, 0xba, 0x73, 0xe, 0x28, 0xf9 } };
	}
	GUID get_parent_guid() {return guid_tools;}
};

static preferences_page_factory_t<preferences_page_myimpl> g_preferences_page_myimpl_factory;
#endif // _WIN32

bool is_caching_enabled() {
	return cfg_enable_caching.get();
}