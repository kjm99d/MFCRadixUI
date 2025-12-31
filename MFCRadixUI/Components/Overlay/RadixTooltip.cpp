#include "pch.h"
#include "RadixTooltip.h"

namespace Radix
{
    // CRadixTooltipContent
    IMPLEMENT_DYNAMIC(CRadixTooltipContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTooltipContent, CRadixComponent)
        ON_WM_TIMER()
        ON_WM_KILLFOCUS()
    END_MESSAGE_MAP()

    CRadixTooltipContent::CRadixTooltipContent()
        : m_side(TooltipSide::Top)
        , m_sideOffset(5)
    {
        m_bFocusable = false;
        m_accessibleRole = L"tooltip";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    CRadixTooltipContent::~CRadixTooltipContent()
    {
        if (m_hWnd)
        {
            KillTimer(TIMER_HIDE);
        }
    }

    void CRadixTooltipContent::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixTooltipContent::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(Size::Small),
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixTooltipContent::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixTooltipContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_text.empty())
            return D2D1::SizeF(0, 0);

        if (!m_pTextFormat)
        {
            CreateDeviceResources();
        }

        if (m_pTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                300.0f, 100.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(
                    metrics.width + m_padding.Left + m_padding.Right,
                    metrics.height + m_padding.Top + m_padding.Bottom);
            }
        }

        return D2D1::SizeF(100.0f, 24.0f);
    }

    void CRadixTooltipContent::Show(CPoint anchorPoint, CWnd* pParent)
    {
        if (!m_hWnd)
        {
            // 팝업 윈도우로 생성
            CString className = AfxRegisterWndClass(
                CS_HREDRAW | CS_VREDRAW | CS_DROPSHADOW,
                ::LoadCursor(nullptr, IDC_ARROW));

            CreateEx(
                WS_EX_TOOLWINDOW | WS_EX_TOPMOST,
                className,
                nullptr,
                WS_POPUP,
                0, 0, 0, 0,
                pParent ? pParent->m_hWnd : nullptr,
                nullptr);
        }

        // 크기 측정
        D2D1_SIZE_F size = MeasureOverride(D2D1::SizeF(300.0f, 100.0f));
        int width = static_cast<int>(size.width);
        int height = static_cast<int>(size.height);

        // 위치 계산
        int x = anchorPoint.x;
        int y = anchorPoint.y;

        switch (m_side)
        {
        case TooltipSide::Top:
            x -= width / 2;
            y -= height + m_sideOffset;
            break;
        case TooltipSide::Bottom:
            x -= width / 2;
            y += m_sideOffset;
            break;
        case TooltipSide::Left:
            x -= width + m_sideOffset;
            y -= height / 2;
            break;
        case TooltipSide::Right:
            x += m_sideOffset;
            y -= height / 2;
            break;
        }

        SetWindowPos(&CWnd::wndTopMost, x, y, width, height, SWP_SHOWWINDOW | SWP_NOACTIVATE);
    }

    void CRadixTooltipContent::Hide()
    {
        if (m_hWnd)
        {
            ShowWindow(SW_HIDE);
        }
    }

    void CRadixTooltipContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = Colors::GrayDark::Gray3;
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, m_cornerRadius.TopLeft, m_cornerRadius.TopLeft);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            Color textColor = Colors::White;
            ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
            if (pTextBrush)
            {
                D2D1_RECT_F textRect = GetContentRect();
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

    void CRadixTooltipContent::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_HIDE)
        {
            KillTimer(TIMER_HIDE);
            Hide();
        }

        CRadixComponent::OnTimer(nIDEvent);
    }

    void CRadixTooltipContent::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);
        Hide();
    }

    // CRadixTooltipTrigger
    IMPLEMENT_DYNAMIC(CRadixTooltipTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTooltipTrigger, CRadixComponent)
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixTooltipTrigger::CRadixTooltipTrigger()
        : m_pContent(nullptr)
        , m_delayDuration(700)
        , m_bMouseTracking(false)
    {
    }

    D2D1_SIZE_F CRadixTooltipTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    void CRadixTooltipTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Trigger 자체는 렌더링할 것 없음 - 자식 컴포넌트가 렌더링
    }

    void CRadixTooltipTrigger::OnMouseMove(UINT nFlags, CPoint point)
    {
        if (!m_bMouseTracking)
        {
            TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT) };
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            TrackMouseEvent(&tme);
            m_bMouseTracking = true;

            // 지연 후 툴팁 표시
            SetTimer(TIMER_SHOW, m_delayDuration, nullptr);
        }

        CRadixComponent::OnMouseMove(nFlags, point);
    }

    void CRadixTooltipTrigger::OnMouseLeave()
    {
        m_bMouseTracking = false;
        KillTimer(TIMER_SHOW);
        HideTooltip();

        CRadixComponent::OnMouseLeave();
    }

    void CRadixTooltipTrigger::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_SHOW)
        {
            KillTimer(TIMER_SHOW);
            ShowTooltip();
        }

        CRadixComponent::OnTimer(nIDEvent);
    }

    void CRadixTooltipTrigger::ShowTooltip()
    {
        if (m_pContent)
        {
            CRect rect;
            GetWindowRect(&rect);

            CPoint anchorPoint;
            switch (m_pContent->GetSide())
            {
            case TooltipSide::Top:
                anchorPoint.x = (rect.left + rect.right) / 2;
                anchorPoint.y = rect.top;
                break;
            case TooltipSide::Bottom:
                anchorPoint.x = (rect.left + rect.right) / 2;
                anchorPoint.y = rect.bottom;
                break;
            case TooltipSide::Left:
                anchorPoint.x = rect.left;
                anchorPoint.y = (rect.top + rect.bottom) / 2;
                break;
            case TooltipSide::Right:
                anchorPoint.x = rect.right;
                anchorPoint.y = (rect.top + rect.bottom) / 2;
                break;
            }

            m_pContent->Show(anchorPoint, this);
        }
    }

    void CRadixTooltipTrigger::HideTooltip()
    {
        if (m_pContent)
        {
            m_pContent->Hide();
        }
    }

    // CRadixTooltip
    IMPLEMENT_DYNAMIC(CRadixTooltip, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTooltip, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixTooltip::CRadixTooltip()
        : m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_delayDuration(700)
    {
        m_bFocusable = false;
    }

    void CRadixTooltip::SetTrigger(CRadixTooltipTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetDelayDuration(m_delayDuration);
            if (m_pContent)
            {
                m_pTrigger->SetContent(m_pContent);
            }
        }
    }

    void CRadixTooltip::SetContent(CRadixTooltipContent* pContent)
    {
        m_pContent = pContent;
        if (m_pTrigger)
        {
            m_pTrigger->SetContent(m_pContent);
        }
    }

    void CRadixTooltip::SetDelayDuration(int ms)
    {
        m_delayDuration = ms;
        if (m_pTrigger)
        {
            m_pTrigger->SetDelayDuration(ms);
        }
    }

    D2D1_SIZE_F CRadixTooltip::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixTooltip::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 컨테이너는 렌더링할 것 없음
    }

} // namespace Radix
