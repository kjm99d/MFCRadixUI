// MFCRadixUI.Demo.cpp : MFC RadixUI Full Component Showcase
//

#include "pch.h"
#include "framework.h"
#include "MFCRadixUI.Demo.h"
#include "MFCRadixUI.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using namespace Radix;

// CDemoApp
class CDemoApp : public CWinApp
{
public:
    CDemoApp() {}
    virtual BOOL InitInstance() override;
    virtual int ExitInstance() override;
    DECLARE_MESSAGE_MAP()
};

// CDemoMainFrame
class CDemoMainFrame : public CFrameWnd
{
public:
    CDemoMainFrame();
    virtual ~CDemoMainFrame();

protected:
    virtual BOOL PreCreateWindow(CREATESTRUCT& cs) override;
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnDestroy();
    afx_msg void OnSize(UINT nType, int cx, int cy);
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
    DECLARE_MESSAGE_MAP()

private:
    CRadixTheme m_theme;
    CBrush m_bgBrush;

    // ===== Header =====
    CRadixLabel m_titleLabel;
    CRadixLabel m_subtitleLabel;
    CRadixSeparator m_headerSep;

    // ===== Column 1: Basic Controls =====
    CRadixLabel m_basicLabel;
    CRadixCheckbox m_checkbox1;
    CRadixCheckbox m_checkbox2;
    CRadixCheckbox m_checkbox3;
    CRadixSwitch m_switch1;
    CRadixLabel m_switchLabel;
    CRadixToggle m_toggle1;
    CRadixLabel m_toggleLabel;
    CRadixSeparator m_sep1;

    // ===== Column 1: Form Controls =====
    CRadixLabel m_formLabel;
    CRadixSlider m_slider1;
    CRadixLabel m_sliderLabel;
    CRadixProgress m_progress1;
    CRadixLabel m_progressLabel;
    CRadixSlider m_slider2;
    CRadixProgress m_progress2;
    CRadixSeparator m_sep2;

    // ===== Column 1: Radio Group =====
    CRadixLabel m_radioLabel;
    CRadixRadioGroup m_radioGroup;
    CRadixRadioItem m_radioItem1;
    CRadixRadioItem m_radioItem2;
    CRadixRadioItem m_radioItem3;

    // ===== Column 2: Container Controls =====
    CRadixLabel m_containerLabel;
    CRadixCollapsible m_collapsible;
    CRadixCollapsibleTrigger m_collapsibleTrigger;
    CRadixCollapsibleContent m_collapsibleContentCtrl;
    CRadixLabel m_collapsibleContent;
    CRadixSeparator m_sep3;

    // ===== Column 2: More Controls =====
    CRadixLabel m_moreLabel;
    CRadixCheckbox m_checkbox4;
    CRadixCheckbox m_checkbox5;
    CRadixSwitch m_switch2;
    CRadixLabel m_switch2Label;
    CRadixProgress m_progress3;
    CRadixLabel m_progress3Label;
    CRadixSeparator m_sep4;

    // ===== Column 2: Avatar =====
    CRadixLabel m_avatarLabel;
    CRadixAvatar m_avatar1;
    CRadixAvatar m_avatar2;
    CRadixAvatar m_avatar3;
    CRadixAvatarFallback m_avatarFallback1;
    CRadixAvatarFallback m_avatarFallback2;
    CRadixAvatarFallback m_avatarFallback3;

    // ===== Column 3: Sliders =====
    CRadixLabel m_slidersLabel;
    CRadixSlider m_slider3;
    CRadixLabel m_slider3Label;
    CRadixSlider m_slider4;
    CRadixLabel m_slider4Label;
    CRadixSlider m_slider5;
    CRadixLabel m_slider5Label;
    CRadixProgress m_progress4;
    CRadixProgress m_progress5;
    CRadixSeparator m_sep5;

    // ===== Column 3: Toggle Group =====
    CRadixLabel m_toggleGroupLabel;
    CRadixToggle m_toggle2;
    CRadixToggle m_toggle3;
    CRadixToggle m_toggle4;

    // ===== Footer =====
    CRadixSeparator m_footerSep;
    CRadixLabel m_statusLabel;

    // Context Menu
    CRadixContextMenu m_contextMenu;
    CRadixContextMenuTrigger m_contextMenuTrigger;
    CRadixContextMenuContent m_contextMenuContent;
    CRadixMenuLabel m_menuLabelEdit;
    CRadixMenuItem m_menuItemCut;
    CRadixMenuItem m_menuItemCopy;
    CRadixMenuItem m_menuItemPaste;
    CRadixMenuItem m_menuItemDelete;
    CRadixMenuSeparator m_menuSeparator1;
    CRadixMenuLabel m_menuLabelView;
    CRadixMenuCheckboxItem m_menuItemShowGrid;
    CRadixMenuCheckboxItem m_menuItemShowRulers;
    CRadixMenuSeparator m_menuSeparator2;
    CRadixMenuItem m_menuItemRefresh;
    CRadixMenuItem m_menuItemSettings;

    void CreateComponents();
    void UpdateStatus(const std::wstring& text);
};

BEGIN_MESSAGE_MAP(CDemoApp, CWinApp)
END_MESSAGE_MAP()

BEGIN_MESSAGE_MAP(CDemoMainFrame, CFrameWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
    ON_WM_CONTEXTMENU()
END_MESSAGE_MAP()

CDemoApp theApp;

BOOL CDemoApp::InitInstance()
{
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr))
    {
        AfxMessageBox(L"COM Initialization Failed");
        return FALSE;
    }

    CWinApp::InitInstance();

    if (!Radix::InitializeRadixUI())
    {
        AfxMessageBox(L"RadixUI Initialization Failed");
        return FALSE;
    }

    CDemoMainFrame* pFrame = new CDemoMainFrame();
    if (!pFrame->Create(nullptr, L"MFC RadixUI - Full Component Showcase",
        WS_OVERLAPPEDWINDOW,
        CRect(50, 50, 1400, 900)))
    {
        delete pFrame;
        return FALSE;
    }

    m_pMainWnd = pFrame;
    pFrame->ShowWindow(SW_SHOW);
    pFrame->UpdateWindow();

    return TRUE;
}

int CDemoApp::ExitInstance()
{
    Radix::UninitializeRadixUI();
    CoUninitialize();
    return CWinApp::ExitInstance();
}

CDemoMainFrame::CDemoMainFrame() {}
CDemoMainFrame::~CDemoMainFrame() {}

BOOL CDemoMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
    if (!CFrameWnd::PreCreateWindow(cs))
        return FALSE;

    cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
    cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
        ::LoadCursor(nullptr, IDC_ARROW),
        reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1), nullptr);

    return TRUE;
}

int CDemoMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
    if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
        return -1;

    m_bgBrush.CreateSolidBrush(RGB(250, 250, 252));
    CreateComponents();

    return 0;
}

void CDemoMainFrame::OnDestroy()
{
    CFrameWnd::OnDestroy();
}

void CDemoMainFrame::CreateComponents()
{
    int id = 100;
    int col1 = 30, col2 = 470, col3 = 910;
    int colW = 420;

    // ==================== HEADER ====================
    int y = 15;
    m_titleLabel.Create(this, CRect(col1, y, 1300, y + 40), id++);
    m_titleLabel.SetTheme(&m_theme);
    m_titleLabel.SetText(L"MFC RadixUI Component Library - Full Showcase");
    m_titleLabel.SetFontSize(Size::Large);
    m_titleLabel.SetFontWeight(DWRITE_FONT_WEIGHT_BOLD);
    y += 40;

    m_subtitleLabel.Create(this, CRect(col1, y, 1300, y + 22), id++);
    m_subtitleLabel.SetTheme(&m_theme);
    m_subtitleLabel.SetText(L"35 Modern UI Components with Direct2D Rendering | Right-click for Context Menu");
    m_subtitleLabel.SetTextColor(m_theme.GetTextSecondaryColor());
    y += 28;

    m_headerSep.Create(this, CRect(col1, y, 1320, y + 2), id++);
    m_headerSep.SetTheme(&m_theme);

    // ==================== COLUMN 1: Basic Controls ====================
    int y1 = 100;

    m_basicLabel.Create(this, CRect(col1, y1, col1 + colW, y1 + 26), id++);
    m_basicLabel.SetTheme(&m_theme);
    m_basicLabel.SetText(L"Basic Controls");
    m_basicLabel.SetFontSize(Size::Medium);
    m_basicLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y1 += 32;

    // Checkboxes
    m_checkbox1.Create(this, CRect(col1, y1, col1 + 180, y1 + 26), id++);
    m_checkbox1.SetTheme(&m_theme);
    m_checkbox1.SetLabel(L"Option 1 - Default");
    m_checkbox1.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Checkbox 1: " + std::wstring(args.NewValue == CheckState::Checked ? L"Checked" : L"Unchecked"));
    });
    y1 += 30;

    m_checkbox2.Create(this, CRect(col1, y1, col1 + 180, y1 + 26), id++);
    m_checkbox2.SetTheme(&m_theme);
    m_checkbox2.SetLabel(L"Option 2 - Checked");
    m_checkbox2.SetChecked(true);
    m_checkbox2.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Checkbox 2: " + std::wstring(args.NewValue == CheckState::Checked ? L"Checked" : L"Unchecked"));
    });
    y1 += 30;

    m_checkbox3.Create(this, CRect(col1, y1, col1 + 180, y1 + 26), id++);
    m_checkbox3.SetTheme(&m_theme);
    m_checkbox3.SetLabel(L"Option 3 - Disabled");
    m_checkbox3.SetEnabled(false);
    y1 += 38;

    // Switch
    m_switchLabel.Create(this, CRect(col1, y1, col1 + 90, y1 + 24), id++);
    m_switchLabel.SetTheme(&m_theme);
    m_switchLabel.SetText(L"Dark Mode:");

    m_switch1.Create(this, CRect(col1 + 95, y1, col1 + 145, y1 + 24), id++);
    m_switch1.SetTheme(&m_theme);
    m_switch1.SetOnCheckedChanged([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"Dark Mode: ") + (args.NewValue ? L"ON" : L"OFF"));
    });
    y1 += 34;

    // Toggle
    m_toggleLabel.Create(this, CRect(col1, y1, col1 + 90, y1 + 28), id++);
    m_toggleLabel.SetTheme(&m_theme);
    m_toggleLabel.SetText(L"Toggle:");

    m_toggle1.Create(this, CRect(col1 + 95, y1, col1 + 155, y1 + 28), id++);
    m_toggle1.SetTheme(&m_theme);
    m_toggle1.SetText(L"Bold");
    y1 += 38;

    m_sep1.Create(this, CRect(col1, y1, col1 + colW, y1 + 1), id++);
    m_sep1.SetTheme(&m_theme);
    y1 += 15;

    // ==================== COLUMN 1: Form Controls ====================
    m_formLabel.Create(this, CRect(col1, y1, col1 + colW, y1 + 26), id++);
    m_formLabel.SetTheme(&m_theme);
    m_formLabel.SetText(L"Form Controls");
    m_formLabel.SetFontSize(Size::Medium);
    m_formLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y1 += 32;

    // Slider + Progress
    m_sliderLabel.Create(this, CRect(col1, y1, col1 + 90, y1 + 22), id++);
    m_sliderLabel.SetTheme(&m_theme);
    m_sliderLabel.SetText(L"Volume: 50%");

    m_slider1.Create(this, CRect(col1 + 95, y1, col1 + colW, y1 + 22), id++);
    m_slider1.SetTheme(&m_theme);
    m_slider1.SetMinValue(0);
    m_slider1.SetMaxValue(100);
    m_slider1.SetValue(50);
    m_slider1.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Volume: %.0f%%", args.NewValue);
        m_sliderLabel.SetText(str.GetString());
        m_progress1.SetValue(args.NewValue);
    });
    y1 += 30;

    m_progressLabel.Create(this, CRect(col1, y1, col1 + 90, y1 + 14), id++);
    m_progressLabel.SetTheme(&m_theme);
    m_progressLabel.SetText(L"Progress:");

    m_progress1.Create(this, CRect(col1 + 95, y1, col1 + colW, y1 + 10), id++);
    m_progress1.SetTheme(&m_theme);
    m_progress1.SetValue(50);
    y1 += 28;

    m_slider2.Create(this, CRect(col1, y1, col1 + 280, y1 + 22), id++);
    m_slider2.SetTheme(&m_theme);
    m_slider2.SetMinValue(0);
    m_slider2.SetMaxValue(100);
    m_slider2.SetValue(75);
    m_slider2.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        m_progress2.SetValue(args.NewValue);
    });
    y1 += 28;

    m_progress2.Create(this, CRect(col1, y1, col1 + 280, y1 + 8), id++);
    m_progress2.SetTheme(&m_theme);
    m_progress2.SetValue(75);
    y1 += 20;

    m_sep2.Create(this, CRect(col1, y1, col1 + colW, y1 + 1), id++);
    m_sep2.SetTheme(&m_theme);
    y1 += 15;

    // ==================== COLUMN 1: Radio Group ====================
    m_radioLabel.Create(this, CRect(col1, y1, col1 + colW, y1 + 26), id++);
    m_radioLabel.SetTheme(&m_theme);
    m_radioLabel.SetText(L"Radio Group");
    m_radioLabel.SetFontSize(Size::Medium);
    m_radioLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y1 += 32;

    m_radioGroup.Create(this, CRect(col1, y1, col1 + 300, y1 + 100), id++);
    m_radioGroup.SetTheme(&m_theme);

    m_radioItem1.Create(&m_radioGroup, CRect(5, 5, 280, 30), id++);
    m_radioItem1.SetTheme(&m_theme);
    m_radioItem1.SetValue(L"small");
    m_radioItem1.SetLabel(L"Small Size");
    m_radioItem1.SetRadioGroup(&m_radioGroup);
    m_radioGroup.AddItem(&m_radioItem1);

    m_radioItem2.Create(&m_radioGroup, CRect(5, 35, 280, 60), id++);
    m_radioItem2.SetTheme(&m_theme);
    m_radioItem2.SetValue(L"medium");
    m_radioItem2.SetLabel(L"Medium Size");
    m_radioItem2.SetRadioGroup(&m_radioGroup);
    m_radioGroup.AddItem(&m_radioItem2);

    m_radioItem3.Create(&m_radioGroup, CRect(5, 65, 280, 90), id++);
    m_radioItem3.SetTheme(&m_theme);
    m_radioItem3.SetValue(L"large");
    m_radioItem3.SetLabel(L"Large Size");
    m_radioItem3.SetRadioGroup(&m_radioGroup);
    m_radioGroup.AddItem(&m_radioItem3);

    m_radioGroup.SetValue(L"medium");
    m_radioGroup.SetOnValueChanged([this](ValueChangedEventArgs<std::wstring>& args) {
        UpdateStatus(L"Radio: " + args.NewValue);
    });

    // ==================== COLUMN 2: Container Controls ====================
    int y2 = 100;

    m_containerLabel.Create(this, CRect(col2, y2, col2 + colW, y2 + 26), id++);
    m_containerLabel.SetTheme(&m_theme);
    m_containerLabel.SetText(L"Container Controls");
    m_containerLabel.SetFontSize(Size::Medium);
    m_containerLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y2 += 32;

    m_collapsible.Create(this, CRect(col2, y2, col2 + colW, y2 + 80), id++);
    m_collapsible.SetTheme(&m_theme);
    m_collapsible.SetOpen(true);

    m_collapsibleTrigger.Create(&m_collapsible, CRect(0, 0, colW, 30), id++);
    m_collapsibleTrigger.SetTheme(&m_theme);
    m_collapsibleTrigger.SetText(L"Click to Expand/Collapse");
    m_collapsible.SetTrigger(&m_collapsibleTrigger);

    m_collapsibleContentCtrl.Create(&m_collapsible, CRect(0, 35, colW, 80), id++);
    m_collapsibleContentCtrl.SetTheme(&m_theme);
    m_collapsibleContentCtrl.SetOpen(true);
    m_collapsible.SetContent(&m_collapsibleContentCtrl);

    m_collapsibleContent.Create(&m_collapsibleContentCtrl, CRect(10, 5, colW - 20, 40), id++);
    m_collapsibleContent.SetTheme(&m_theme);
    m_collapsibleContent.SetText(L"This is collapsible content!");
    y2 += 90;

    m_sep3.Create(this, CRect(col2, y2, col2 + colW, y2 + 1), id++);
    m_sep3.SetTheme(&m_theme);
    y2 += 15;

    // ==================== COLUMN 2: More Controls ====================
    m_moreLabel.Create(this, CRect(col2, y2, col2 + colW, y2 + 26), id++);
    m_moreLabel.SetTheme(&m_theme);
    m_moreLabel.SetText(L"More Controls");
    m_moreLabel.SetFontSize(Size::Medium);
    m_moreLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y2 += 32;

    m_checkbox4.Create(this, CRect(col2, y2, col2 + 200, y2 + 26), id++);
    m_checkbox4.SetTheme(&m_theme);
    m_checkbox4.SetLabel(L"Enable Notifications");
    m_checkbox4.SetChecked(true);
    m_checkbox4.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Notifications: " + std::wstring(args.NewValue == CheckState::Checked ? L"Enabled" : L"Disabled"));
    });
    y2 += 30;

    m_checkbox5.Create(this, CRect(col2, y2, col2 + 200, y2 + 26), id++);
    m_checkbox5.SetTheme(&m_theme);
    m_checkbox5.SetLabel(L"Auto-save documents");
    m_checkbox5.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Auto-save: " + std::wstring(args.NewValue == CheckState::Checked ? L"Enabled" : L"Disabled"));
    });
    y2 += 38;

    m_switch2Label.Create(this, CRect(col2, y2, col2 + 50, y2 + 24), id++);
    m_switch2Label.SetTheme(&m_theme);
    m_switch2Label.SetText(L"WiFi:");

    m_switch2.Create(this, CRect(col2 + 55, y2, col2 + 105, y2 + 24), id++);
    m_switch2.SetTheme(&m_theme);
    m_switch2.SetChecked(true);
    m_switch2.SetOnCheckedChanged([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"WiFi: ") + (args.NewValue ? L"Connected" : L"Disconnected"));
    });
    y2 += 34;

    m_progress3Label.Create(this, CRect(col2, y2, col2 + 130, y2 + 18), id++);
    m_progress3Label.SetTheme(&m_theme);
    m_progress3Label.SetText(L"Download Progress:");
    y2 += 22;

    m_progress3.Create(this, CRect(col2, y2, col2 + colW, y2 + 14), id++);
    m_progress3.SetTheme(&m_theme);
    m_progress3.SetValue(67);
    y2 += 26;

    m_sep4.Create(this, CRect(col2, y2, col2 + colW, y2 + 1), id++);
    m_sep4.SetTheme(&m_theme);
    y2 += 15;

    // ==================== COLUMN 2: Avatar ====================
    m_avatarLabel.Create(this, CRect(col2, y2, col2 + colW, y2 + 26), id++);
    m_avatarLabel.SetTheme(&m_theme);
    m_avatarLabel.SetText(L"Avatars");
    m_avatarLabel.SetFontSize(Size::Medium);
    m_avatarLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y2 += 35;

    m_avatar1.Create(this, CRect(col2, y2, col2 + 48, y2 + 48), id++);
    m_avatar1.SetTheme(&m_theme);
    m_avatarFallback1.SetInitials(L"JD");
    m_avatar1.SetFallback(&m_avatarFallback1);

    m_avatar2.Create(this, CRect(col2 + 58, y2, col2 + 106, y2 + 48), id++);
    m_avatar2.SetTheme(&m_theme);
    m_avatarFallback2.SetInitials(L"AB");
    m_avatar2.SetFallback(&m_avatarFallback2);

    m_avatar3.Create(this, CRect(col2 + 116, y2, col2 + 164, y2 + 48), id++);
    m_avatar3.SetTheme(&m_theme);
    m_avatarFallback3.SetInitials(L"XY");
    m_avatar3.SetFallback(&m_avatarFallback3);

    // ==================== COLUMN 3: Sliders ====================
    int y3 = 100;

    m_slidersLabel.Create(this, CRect(col3, y3, col3 + colW, y3 + 26), id++);
    m_slidersLabel.SetTheme(&m_theme);
    m_slidersLabel.SetText(L"Additional Sliders");
    m_slidersLabel.SetFontSize(Size::Medium);
    m_slidersLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y3 += 32;

    m_slider3Label.Create(this, CRect(col3, y3, col3 + 85, y3 + 22), id++);
    m_slider3Label.SetTheme(&m_theme);
    m_slider3Label.SetText(L"Brightness:");

    m_slider3.Create(this, CRect(col3 + 90, y3, col3 + colW, y3 + 22), id++);
    m_slider3.SetTheme(&m_theme);
    m_slider3.SetMinValue(0);
    m_slider3.SetMaxValue(100);
    m_slider3.SetValue(80);
    m_slider3.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Brightness: %.0f%%", args.NewValue);
        m_slider3Label.SetText(str.GetString());
        m_progress4.SetValue(args.NewValue);
    });
    y3 += 28;

    m_progress4.Create(this, CRect(col3, y3, col3 + colW, y3 + 8), id++);
    m_progress4.SetTheme(&m_theme);
    m_progress4.SetValue(80);
    y3 += 22;

    m_slider4Label.Create(this, CRect(col3, y3, col3 + 85, y3 + 22), id++);
    m_slider4Label.SetTheme(&m_theme);
    m_slider4Label.SetText(L"Contrast:");

    m_slider4.Create(this, CRect(col3 + 90, y3, col3 + colW, y3 + 22), id++);
    m_slider4.SetTheme(&m_theme);
    m_slider4.SetMinValue(0);
    m_slider4.SetMaxValue(100);
    m_slider4.SetValue(60);
    m_slider4.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Contrast: %.0f%%", args.NewValue);
        m_slider4Label.SetText(str.GetString());
        m_progress5.SetValue(args.NewValue);
    });
    y3 += 28;

    m_progress5.Create(this, CRect(col3, y3, col3 + colW, y3 + 8), id++);
    m_progress5.SetTheme(&m_theme);
    m_progress5.SetValue(60);
    y3 += 22;

    m_slider5Label.Create(this, CRect(col3, y3, col3 + 85, y3 + 22), id++);
    m_slider5Label.SetTheme(&m_theme);
    m_slider5Label.SetText(L"Saturation:");

    m_slider5.Create(this, CRect(col3 + 90, y3, col3 + colW, y3 + 22), id++);
    m_slider5.SetTheme(&m_theme);
    m_slider5.SetMinValue(0);
    m_slider5.SetMaxValue(100);
    m_slider5.SetValue(100);
    m_slider5.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Saturation: %.0f%%", args.NewValue);
        m_slider5Label.SetText(str.GetString());
        UpdateStatus(str.GetString());
    });
    y3 += 35;

    m_sep5.Create(this, CRect(col3, y3, col3 + colW, y3 + 1), id++);
    m_sep5.SetTheme(&m_theme);
    y3 += 15;

    // ==================== COLUMN 3: Toggle Group ====================
    m_toggleGroupLabel.Create(this, CRect(col3, y3, col3 + colW, y3 + 26), id++);
    m_toggleGroupLabel.SetTheme(&m_theme);
    m_toggleGroupLabel.SetText(L"Toggle Buttons");
    m_toggleGroupLabel.SetFontSize(Size::Medium);
    m_toggleGroupLabel.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y3 += 35;

    m_toggle2.Create(this, CRect(col3, y3, col3 + 70, y3 + 32), id++);
    m_toggle2.SetTheme(&m_theme);
    m_toggle2.SetText(L"Left");

    m_toggle3.Create(this, CRect(col3 + 80, y3, col3 + 150, y3 + 32), id++);
    m_toggle3.SetTheme(&m_theme);
    m_toggle3.SetText(L"Center");
    m_toggle3.SetChecked(true);

    m_toggle4.Create(this, CRect(col3 + 160, y3, col3 + 230, y3 + 32), id++);
    m_toggle4.SetTheme(&m_theme);
    m_toggle4.SetText(L"Right");

    // ==================== FOOTER ====================
    m_footerSep.Create(this, CRect(col1, 760, 1320, 762), id++);
    m_footerSep.SetTheme(&m_theme);

    m_statusLabel.Create(this, CRect(col1, 770, 1320, 800), id++);
    m_statusLabel.SetTheme(&m_theme);
    m_statusLabel.SetText(L"Ready - Interact with any control | Right-click for Context Menu");
    m_statusLabel.SetTextColor(m_theme.GetTextSecondaryColor());

    // ==================== Context Menu ====================
    // Edit section
    m_menuLabelEdit.SetText(L"Edit");

    m_menuItemCut.SetText(L"Cut");
    m_menuItemCut.SetShortcut(L"Ctrl+X");
    m_menuItemCut.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Cut clicked"); });

    m_menuItemCopy.SetText(L"Copy");
    m_menuItemCopy.SetShortcut(L"Ctrl+C");
    m_menuItemCopy.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Copy clicked"); });

    m_menuItemPaste.SetText(L"Paste");
    m_menuItemPaste.SetShortcut(L"Ctrl+V");
    m_menuItemPaste.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Paste clicked"); });

    m_menuItemDelete.SetText(L"Delete");
    m_menuItemDelete.SetShortcut(L"Del");
    m_menuItemDelete.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Delete clicked"); });

    // View section
    m_menuLabelView.SetText(L"View");

    m_menuItemShowGrid.SetText(L"Show Grid");
    m_menuItemShowGrid.SetChecked(true);
    m_menuItemShowGrid.SetOnCheckedChange([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"Show Grid: ") + (args.NewValue ? L"ON" : L"OFF"));
    });

    m_menuItemShowRulers.SetText(L"Show Rulers");
    m_menuItemShowRulers.SetChecked(false);
    m_menuItemShowRulers.SetOnCheckedChange([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"Show Rulers: ") + (args.NewValue ? L"ON" : L"OFF"));
    });

    // Actions
    m_menuItemRefresh.SetText(L"Refresh");
    m_menuItemRefresh.SetShortcut(L"F5");
    m_menuItemRefresh.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Refresh clicked"); });

    m_menuItemSettings.SetText(L"Settings...");
    m_menuItemSettings.SetOnSelect([this](EventArgs& args) { UpdateStatus(L"Settings clicked"); });

    // Add items to menu
    m_contextMenuContent.AddItem(&m_menuLabelEdit);
    m_contextMenuContent.AddItem(&m_menuItemCut);
    m_contextMenuContent.AddItem(&m_menuItemCopy);
    m_contextMenuContent.AddItem(&m_menuItemPaste);
    m_contextMenuContent.AddItem(&m_menuItemDelete);
    m_contextMenuContent.AddItem(&m_menuSeparator1);
    m_contextMenuContent.AddItem(&m_menuLabelView);
    m_contextMenuContent.AddItem(&m_menuItemShowGrid);
    m_contextMenuContent.AddItem(&m_menuItemShowRulers);
    m_contextMenuContent.AddItem(&m_menuSeparator2);
    m_contextMenuContent.AddItem(&m_menuItemRefresh);
    m_contextMenuContent.AddItem(&m_menuItemSettings);

    m_contextMenu.SetContent(&m_contextMenuContent);
}

void CDemoMainFrame::UpdateStatus(const std::wstring& text)
{
    m_statusLabel.SetText(text);
}

void CDemoMainFrame::OnContextMenu(CWnd* pWnd, CPoint point)
{
    m_contextMenu.ShowAt(point);
}

void CDemoMainFrame::OnSize(UINT nType, int cx, int cy)
{
    CFrameWnd::OnSize(nType, cx, cy);
    Invalidate();
}

BOOL CDemoMainFrame::OnEraseBkgnd(CDC* pDC)
{
    CRect rc;
    GetClientRect(&rc);
    pDC->FillSolidRect(&rc, RGB(250, 250, 252));
    return TRUE;
}

HBRUSH CDemoMainFrame::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return m_bgBrush;
}
