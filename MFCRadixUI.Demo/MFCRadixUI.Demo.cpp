// MFCRadixUI.Demo.cpp : MFC RadixUI Demo Application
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

    DECLARE_MESSAGE_MAP()

private:
    CRadixTheme m_theme;
    CBrush m_bgBrush;

    // Header
    CRadixLabel m_titleLabel;
    CRadixLabel m_subtitleLabel;
    CRadixSeparator m_headerSep;

    // Section 1: Basic Controls
    CRadixLabel m_section1Label;
    CRadixCheckbox m_checkbox1;
    CRadixCheckbox m_checkbox2;
    CRadixCheckbox m_checkbox3;
    CRadixSwitch m_switch1;
    CRadixLabel m_switchLabel;
    CRadixToggle m_toggle1;
    CRadixLabel m_toggleLabel;

    // Section 2: Form Controls
    CRadixLabel m_section2Label;
    CRadixSlider m_slider1;
    CRadixLabel m_sliderLabel;
    CRadixProgress m_progress1;
    CRadixLabel m_progressLabel;
    CRadixSlider m_slider2;
    CRadixProgress m_progress2;

    // Section 3: More Sliders
    CRadixLabel m_section3Label;
    CRadixSlider m_slider3;
    CRadixLabel m_slider3Label;
    CRadixSlider m_slider4;
    CRadixLabel m_slider4Label;

    // Column 2: More Controls
    CRadixLabel m_section4Label;
    CRadixCheckbox m_checkbox4;
    CRadixCheckbox m_checkbox5;
    CRadixSwitch m_switch2;
    CRadixLabel m_switch2Label;
    CRadixProgress m_progress3;
    CRadixLabel m_progress3Label;

    // Footer
    CRadixSeparator m_footerSep;
    CRadixLabel m_statusLabel;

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
    if (!pFrame->Create(nullptr, L"MFC RadixUI Component Showcase",
        WS_OVERLAPPEDWINDOW,
        CRect(100, 100, 1100, 750)))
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

CDemoMainFrame::CDemoMainFrame()
{
}

CDemoMainFrame::~CDemoMainFrame()
{
}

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
    int x = 30, y = 20;
    int col2 = 520;  // Second column

    // ========== HEADER ==========
    m_titleLabel.Create(this, CRect(x, y, 950, y + 45), id++);
    m_titleLabel.SetTheme(&m_theme);
    m_titleLabel.SetText(L"MFC RadixUI Component Library");
    m_titleLabel.SetFontSize(Size::Large);
    m_titleLabel.SetFontWeight(DWRITE_FONT_WEIGHT_BOLD);
    y += 45;

    m_subtitleLabel.Create(this, CRect(x, y, 950, y + 25), id++);
    m_subtitleLabel.SetTheme(&m_theme);
    m_subtitleLabel.SetText(L"35 Modern UI Components with Direct2D Rendering");
    m_subtitleLabel.SetTextColor(m_theme.GetTextSecondaryColor());
    y += 35;

    m_headerSep.Create(this, CRect(x, y, 950, y + 2), id++);
    m_headerSep.SetTheme(&m_theme);
    y += 25;

    // ========== SECTION 1: Basic Controls ==========
    m_section1Label.Create(this, CRect(x, y, 450, y + 28), id++);
    m_section1Label.SetTheme(&m_theme);
    m_section1Label.SetText(L"Basic Controls");
    m_section1Label.SetFontSize(Size::Large);
    m_section1Label.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y += 35;

    // Checkboxes
    m_checkbox1.Create(this, CRect(x, y, x + 200, y + 28), id++);
    m_checkbox1.SetTheme(&m_theme);
    m_checkbox1.SetLabel(L"Option 1 - Default");
    m_checkbox1.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Checkbox 1: " + std::wstring(args.NewValue == CheckState::Checked ? L"Checked" : L"Unchecked"));
    });

    m_checkbox2.Create(this, CRect(x + 220, y, x + 440, y + 28), id++);
    m_checkbox2.SetTheme(&m_theme);
    m_checkbox2.SetLabel(L"Option 2 - Pre-checked");
    m_checkbox2.SetChecked(true);
    m_checkbox2.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Checkbox 2: " + std::wstring(args.NewValue == CheckState::Checked ? L"Checked" : L"Unchecked"));
    });
    y += 35;

    m_checkbox3.Create(this, CRect(x, y, x + 200, y + 28), id++);
    m_checkbox3.SetTheme(&m_theme);
    m_checkbox3.SetLabel(L"Option 3 - Disabled");
    m_checkbox3.SetEnabled(false);
    y += 45;

    // Switch
    m_switchLabel.Create(this, CRect(x, y, x + 100, y + 26), id++);
    m_switchLabel.SetTheme(&m_theme);
    m_switchLabel.SetText(L"Dark Mode:");

    m_switch1.Create(this, CRect(x + 110, y, x + 160, y + 26), id++);
    m_switch1.SetTheme(&m_theme);
    m_switch1.SetOnCheckedChanged([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"Dark Mode: ") + (args.NewValue ? L"ON" : L"OFF"));
    });
    y += 40;

    // Toggle
    m_toggleLabel.Create(this, CRect(x, y, x + 100, y + 32), id++);
    m_toggleLabel.SetTheme(&m_theme);
    m_toggleLabel.SetText(L"Toggle:");

    m_toggle1.Create(this, CRect(x + 110, y, x + 180, y + 32), id++);
    m_toggle1.SetTheme(&m_theme);
    m_toggle1.SetText(L"Bold");
    y += 50;

    // ========== SECTION 2: Form Controls ==========
    m_section2Label.Create(this, CRect(x, y, 450, y + 28), id++);
    m_section2Label.SetTheme(&m_theme);
    m_section2Label.SetText(L"Form Controls");
    m_section2Label.SetFontSize(Size::Large);
    m_section2Label.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y += 35;

    // Slider 1
    m_sliderLabel.Create(this, CRect(x, y, x + 100, y + 24), id++);
    m_sliderLabel.SetTheme(&m_theme);
    m_sliderLabel.SetText(L"Volume: 50%");

    m_slider1.Create(this, CRect(x + 110, y, x + 400, y + 24), id++);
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
    y += 40;

    // Progress 1
    m_progressLabel.Create(this, CRect(x, y, x + 100, y + 16), id++);
    m_progressLabel.SetTheme(&m_theme);
    m_progressLabel.SetText(L"Progress:");

    m_progress1.Create(this, CRect(x + 110, y, x + 400, y + 12), id++);
    m_progress1.SetTheme(&m_theme);
    m_progress1.SetValue(50);
    y += 35;

    // Slider 2
    m_slider2.Create(this, CRect(x, y, x + 300, y + 24), id++);
    m_slider2.SetTheme(&m_theme);
    m_slider2.SetMinValue(0);
    m_slider2.SetMaxValue(100);
    m_slider2.SetValue(75);
    m_slider2.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        m_progress2.SetValue(args.NewValue);
    });
    y += 35;

    m_progress2.Create(this, CRect(x, y, x + 300, y + 8), id++);
    m_progress2.SetTheme(&m_theme);
    m_progress2.SetValue(75);
    y += 40;

    // ========== SECTION 3: More Sliders ==========
    m_section3Label.Create(this, CRect(x, y, 450, y + 28), id++);
    m_section3Label.SetTheme(&m_theme);
    m_section3Label.SetText(L"Additional Sliders");
    m_section3Label.SetFontSize(Size::Large);
    m_section3Label.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y += 35;

    m_slider3Label.Create(this, CRect(x, y, x + 100, y + 24), id++);
    m_slider3Label.SetTheme(&m_theme);
    m_slider3Label.SetText(L"Brightness:");

    m_slider3.Create(this, CRect(x + 110, y, x + 400, y + 24), id++);
    m_slider3.SetTheme(&m_theme);
    m_slider3.SetMinValue(0);
    m_slider3.SetMaxValue(100);
    m_slider3.SetValue(80);
    m_slider3.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Brightness: %.0f%%", args.NewValue);
        m_slider3Label.SetText(str.GetString());
        UpdateStatus(str.GetString());
    });
    y += 40;

    m_slider4Label.Create(this, CRect(x, y, x + 100, y + 24), id++);
    m_slider4Label.SetTheme(&m_theme);
    m_slider4Label.SetText(L"Contrast:");

    m_slider4.Create(this, CRect(x + 110, y, x + 400, y + 24), id++);
    m_slider4.SetTheme(&m_theme);
    m_slider4.SetMinValue(0);
    m_slider4.SetMaxValue(100);
    m_slider4.SetValue(60);
    m_slider4.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Contrast: %.0f%%", args.NewValue);
        m_slider4Label.SetText(str.GetString());
        UpdateStatus(str.GetString());
    });

    // ========== COLUMN 2 ==========
    int y2 = 125;
    m_section4Label.Create(this, CRect(col2, y2, 950, y2 + 28), id++);
    m_section4Label.SetTheme(&m_theme);
    m_section4Label.SetText(L"More Controls");
    m_section4Label.SetFontSize(Size::Large);
    m_section4Label.SetFontWeight(DWRITE_FONT_WEIGHT_SEMI_BOLD);
    y2 += 40;

    m_checkbox4.Create(this, CRect(col2, y2, col2 + 200, y2 + 28), id++);
    m_checkbox4.SetTheme(&m_theme);
    m_checkbox4.SetLabel(L"Enable Notifications");
    m_checkbox4.SetChecked(true);
    m_checkbox4.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Notifications: " + std::wstring(args.NewValue == CheckState::Checked ? L"Enabled" : L"Disabled"));
    });
    y2 += 35;

    m_checkbox5.Create(this, CRect(col2, y2, col2 + 200, y2 + 28), id++);
    m_checkbox5.SetTheme(&m_theme);
    m_checkbox5.SetLabel(L"Auto-save documents");
    m_checkbox5.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        UpdateStatus(L"Auto-save: " + std::wstring(args.NewValue == CheckState::Checked ? L"Enabled" : L"Disabled"));
    });
    y2 += 45;

    m_switch2Label.Create(this, CRect(col2, y2, col2 + 100, y2 + 26), id++);
    m_switch2Label.SetTheme(&m_theme);
    m_switch2Label.SetText(L"WiFi:");

    m_switch2.Create(this, CRect(col2 + 60, y2, col2 + 110, y2 + 26), id++);
    m_switch2.SetTheme(&m_theme);
    m_switch2.SetChecked(true);
    m_switch2.SetOnCheckedChanged([this](ValueChangedEventArgs<bool>& args) {
        UpdateStatus(std::wstring(L"WiFi: ") + (args.NewValue ? L"Connected" : L"Disconnected"));
    });
    y2 += 50;

    m_progress3Label.Create(this, CRect(col2, y2, col2 + 150, y2 + 20), id++);
    m_progress3Label.SetTheme(&m_theme);
    m_progress3Label.SetText(L"Download Progress:");
    y2 += 25;

    m_progress3.Create(this, CRect(col2, y2, col2 + 400, y2 + 16), id++);
    m_progress3.SetTheme(&m_theme);
    m_progress3.SetValue(67);

    // ========== FOOTER ==========
    m_footerSep.Create(this, CRect(x, 570, 950, 572), id++);
    m_footerSep.SetTheme(&m_theme);

    m_statusLabel.Create(this, CRect(x, 580, 950, 610), id++);
    m_statusLabel.SetTheme(&m_theme);
    m_statusLabel.SetText(L"Ready - Click any control to see interaction");
    m_statusLabel.SetTextColor(m_theme.GetTextSecondaryColor());
}

void CDemoMainFrame::UpdateStatus(const std::wstring& text)
{
    m_statusLabel.SetText(text);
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
