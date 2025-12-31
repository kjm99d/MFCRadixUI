// MFCRadixUI.Demo.cpp : MFC RadixUI 데모 애플리케이션
//

#include "pch.h"
#include "framework.h"
#include "MFCRadixUI.Demo.h"
#include "MFCRadixUI.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

using namespace Radix;

// CDemoApp - 애플리케이션 클래스
class CDemoApp : public CWinApp
{
public:
    CDemoApp() {}

    virtual BOOL InitInstance() override;
    virtual int ExitInstance() override;

    DECLARE_MESSAGE_MAP()
};

// CDemoMainFrame - 메인 프레임 윈도우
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
    // 테마
    CRadixTheme m_theme;

    // 데모 컴포넌트들 (자식 윈도우로 생성)
    CRadixLabel m_titleLabel;
    CRadixSeparator m_separator;
    CRadixCheckbox m_checkbox;
    CRadixSwitch m_switch;
    CRadixSlider m_slider;
    CRadixProgress m_progress;
    CRadixLabel m_statusLabel;

    CBrush m_bgBrush;

    void CreateDemoComponents();
    void LayoutComponents();
};

// 메시지 맵
BEGIN_MESSAGE_MAP(CDemoApp, CWinApp)
END_MESSAGE_MAP()

BEGIN_MESSAGE_MAP(CDemoMainFrame, CFrameWnd)
    ON_WM_CREATE()
    ON_WM_DESTROY()
    ON_WM_SIZE()
    ON_WM_ERASEBKGND()
    ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

// 전역 앱 객체
CDemoApp theApp;

// CDemoApp::InitInstance
BOOL CDemoApp::InitInstance()
{
    // COM 초기화 (WIC 사용을 위해 필요)
    HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hr))
    {
        AfxMessageBox(L"COM Initialization Failed");
        return FALSE;
    }

    CWinApp::InitInstance();

    // RadixUI 초기화
    if (!Radix::InitializeRadixUI())
    {
        AfxMessageBox(L"RadixUI Initialization Failed");
        return FALSE;
    }

    // 메인 프레임 생성
    CDemoMainFrame* pFrame = new CDemoMainFrame();
    if (!pFrame->Create(nullptr, L"MFC RadixUI Demo",
        WS_OVERLAPPEDWINDOW,
        CRect(100, 100, 900, 700)))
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
    // RadixUI 정리
    Radix::UninitializeRadixUI();

    // COM 정리
    CoUninitialize();

    return CWinApp::ExitInstance();
}

// CDemoMainFrame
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

    // 배경 브러시 생성
    m_bgBrush.CreateSolidBrush(RGB(255, 255, 255));

    CreateDemoComponents();

    return 0;
}

void CDemoMainFrame::OnDestroy()
{
    CFrameWnd::OnDestroy();
}

void CDemoMainFrame::CreateDemoComponents()
{
    // 컴포넌트 ID
    enum { ID_TITLE = 100, ID_SEP, ID_CHECK, ID_SWITCH, ID_SLIDER, ID_PROGRESS, ID_STATUS };

    float padding = Tokens::Space::LG;
    float y = padding;

    // 타이틀 레이블
    m_titleLabel.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), 760, static_cast<int>(y + 40)), ID_TITLE);
    m_titleLabel.SetTheme(&m_theme);
    m_titleLabel.SetText(L"MFC RadixUI Demo");
    m_titleLabel.SetFontSize(Size::Large);
    m_titleLabel.SetFontWeight(DWRITE_FONT_WEIGHT_BOLD);
    y += 50.0f;

    // 구분선
    m_separator.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), 760, static_cast<int>(y + 2)), ID_SEP);
    m_separator.SetTheme(&m_theme);
    y += 20.0f;

    // 체크박스
    m_checkbox.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), 250, static_cast<int>(y + 32)), ID_CHECK);
    m_checkbox.SetTheme(&m_theme);
    m_checkbox.SetLabel(L"Enable Feature");
    m_checkbox.SetOnCheckStateChanged([this](ValueChangedEventArgs<CheckState>& args) {
        m_statusLabel.SetText(args.NewValue == CheckState::Checked ? L"Checkbox: Checked" : L"Checkbox: Unchecked");
    });
    y += 50.0f;

    // 스위치
    m_switch.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), static_cast<int>(padding + 50), static_cast<int>(y + 26)), ID_SWITCH);
    m_switch.SetTheme(&m_theme);
    m_switch.SetOnCheckedChanged([this](ValueChangedEventArgs<bool>& args) {
        m_statusLabel.SetText(args.NewValue ? L"Switch: ON" : L"Switch: OFF");
    });
    y += 50.0f;

    // 슬라이더
    m_slider.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), static_cast<int>(padding + 300), static_cast<int>(y + 24)), ID_SLIDER);
    m_slider.SetTheme(&m_theme);
    m_slider.SetMinValue(0);
    m_slider.SetMaxValue(100);
    m_slider.SetValue(50);
    m_slider.SetOnValueChanged([this](ValueChangedEventArgs<double>& args) {
        CString str;
        str.Format(L"Slider: %.0f%%", args.NewValue);
        m_statusLabel.SetText(str.GetString());
        m_progress.SetValue(args.NewValue);
    });
    y += 50.0f;

    // 프로그레스
    m_progress.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), static_cast<int>(padding + 300), static_cast<int>(y + 12)), ID_PROGRESS);
    m_progress.SetTheme(&m_theme);
    m_progress.SetValue(50);
    y += 40.0f;

    // 상태 레이블
    m_statusLabel.Create(this, CRect(static_cast<int>(padding), static_cast<int>(y), 760, static_cast<int>(y + 24)), ID_STATUS);
    m_statusLabel.SetTheme(&m_theme);
    m_statusLabel.SetText(L"Ready");
    m_statusLabel.SetTextColor(m_theme.GetTextSecondaryColor());
}

void CDemoMainFrame::LayoutComponents()
{
    // 자식 윈도우는 자동으로 위치가 설정됨
    // 필요시 여기서 재배치 로직 추가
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
    pDC->FillSolidRect(&rc, RGB(255, 255, 255));
    return TRUE;
}

HBRUSH CDemoMainFrame::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
    return m_bgBrush;
}
