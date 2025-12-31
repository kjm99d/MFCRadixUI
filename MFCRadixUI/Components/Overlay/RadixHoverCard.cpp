#include "pch.h"
#include "RadixHoverCard.h"

namespace Radix
{
    // CRadixHoverCardTrigger
    IMPLEMENT_DYNAMIC(CRadixHoverCardTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixHoverCardTrigger, CRadixComponent)
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixHoverCardTrigger::CRadixHoverCardTrigger()
        : m_pHoverCard(nullptr)
        , m_bMouseTracking(false)
    {
        m_bFocusable = true;
    }

    void CRadixHoverCardTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixHoverCardTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(Tokens::Height::MD, Tokens::Height::MD);
    }

    void CRadixHoverCardTrigger::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        if (!m_bMouseTracking)
        {
            TRACKMOUSEEVENT tme;
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            TrackMouseEvent(&tme);
            m_bMouseTracking = true;

            if (m_pHoverCard && !m_pHoverCard->IsOpen())
            {
                StartOpenTimer();
            }
        }
    }

    void CRadixHoverCardTrigger::OnMouseLeave()
    {
        CRadixComponent::OnMouseLeave();
        m_bMouseTracking = false;

        StopOpenTimer();

        if (m_pHoverCard && m_pHoverCard->IsOpen())
        {
            StartCloseTimer();
        }
    }

    void CRadixHoverCardTrigger::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_OPEN_DELAY)
        {
            KillTimer(TIMER_OPEN_DELAY);
            if (m_pHoverCard && m_bMouseTracking)
            {
                m_pHoverCard->Open();
            }
        }
        else if (nIDEvent == TIMER_CLOSE_DELAY)
        {
            KillTimer(TIMER_CLOSE_DELAY);
            if (m_pHoverCard)
            {
                m_pHoverCard->Close();
            }
        }
        else
        {
            CRadixComponent::OnTimer(nIDEvent);
        }
    }

    void CRadixHoverCardTrigger::StartOpenTimer()
    {
        if (m_pHoverCard && ::IsWindow(m_hWnd))
        {
            SetTimer(TIMER_OPEN_DELAY, m_pHoverCard->GetOpenDelay(), nullptr);
        }
    }

    void CRadixHoverCardTrigger::StopOpenTimer()
    {
        if (::IsWindow(m_hWnd))
        {
            KillTimer(TIMER_OPEN_DELAY);
        }
    }

    void CRadixHoverCardTrigger::StartCloseTimer()
    {
        if (m_pHoverCard && ::IsWindow(m_hWnd))
        {
            SetTimer(TIMER_CLOSE_DELAY, m_pHoverCard->GetCloseDelay(), nullptr);
        }
    }

    void CRadixHoverCardTrigger::StopCloseTimer()
    {
        if (::IsWindow(m_hWnd))
        {
            KillTimer(TIMER_CLOSE_DELAY);
        }
    }

    // CRadixHoverCardContent
    IMPLEMENT_DYNAMIC(CRadixHoverCardContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixHoverCardContent, CRadixComponent)
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixHoverCardContent::CRadixHoverCardContent()
        : m_pHoverCard(nullptr)
        , m_side(HoverCardSide::Bottom)
        , m_align(HoverCardAlign::Center)
        , m_sideOffset(8)
        , m_bMouseTracking(false)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::MD);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    CRadixHoverCardContent::~CRadixHoverCardContent()
    {
        if (::IsWindow(m_hWnd))
        {
            DestroyWindow();
        }
    }

    void CRadixHoverCardContent::Show(CRect anchorRect, CWnd* pParent)
    {
        if (!pParent)
            return;

        // 크기 측정
        Measure(D2D1::SizeF(300.0f, 200.0f));
        D2D1_SIZE_F contentSize = GetDesiredSize();

        // 최소 크기 보장
        if (contentSize.width < 100) contentSize.width = 200;
        if (contentSize.height < 50) contentSize.height = 100;

        // 위치 계산
        CPoint pos = CalculatePosition(anchorRect, contentSize);

        // 팝업 윈도우로 생성
        if (!::IsWindow(m_hWnd))
        {
            DWORD dwStyle = WS_POPUP | WS_VISIBLE;
            DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

            CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
                L"", dwStyle,
                pos.x, pos.y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                pParent->GetSafeHwnd(), nullptr);
        }
        else
        {
            SetWindowPos(&CWnd::wndTopMost, pos.x, pos.y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                SWP_SHOWWINDOW);
        }
    }

    void CRadixHoverCardContent::Hide()
    {
        StopCloseTimer();
        if (::IsWindow(m_hWnd))
        {
            ShowWindow(SW_HIDE);
        }
    }

    CPoint CRadixHoverCardContent::CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize)
    {
        CPoint pos;

        switch (m_side)
        {
        case HoverCardSide::Top:
            pos.y = anchorRect.top - static_cast<int>(contentSize.height) - m_sideOffset;
            break;
        case HoverCardSide::Bottom:
            pos.y = anchorRect.bottom + m_sideOffset;
            break;
        case HoverCardSide::Left:
            pos.x = anchorRect.left - static_cast<int>(contentSize.width) - m_sideOffset;
            break;
        case HoverCardSide::Right:
            pos.x = anchorRect.right + m_sideOffset;
            break;
        }

        // 정렬 계산
        if (m_side == HoverCardSide::Top || m_side == HoverCardSide::Bottom)
        {
            switch (m_align)
            {
            case HoverCardAlign::Start:
                pos.x = anchorRect.left;
                break;
            case HoverCardAlign::Center:
                pos.x = anchorRect.left + (anchorRect.Width() - static_cast<int>(contentSize.width)) / 2;
                break;
            case HoverCardAlign::End:
                pos.x = anchorRect.right - static_cast<int>(contentSize.width);
                break;
            }
        }
        else
        {
            switch (m_align)
            {
            case HoverCardAlign::Start:
                pos.y = anchorRect.top;
                break;
            case HoverCardAlign::Center:
                pos.y = anchorRect.top + (anchorRect.Height() - static_cast<int>(contentSize.height)) / 2;
                break;
            case HoverCardAlign::End:
                pos.y = anchorRect.bottom - static_cast<int>(contentSize.height);
                break;
            }
        }

        return pos;
    }

    void CRadixHoverCardContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds,
                m_cornerRadius.TopLeft,
                m_cornerRadius.TopLeft);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }

        // 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds,
                m_cornerRadius.TopLeft,
                m_cornerRadius.TopLeft);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixHoverCardContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixHoverCardContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(
            200 + m_padding.Left + m_padding.Right,
            100 + m_padding.Top + m_padding.Bottom);
    }

    void CRadixHoverCardContent::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        if (!m_bMouseTracking)
        {
            TRACKMOUSEEVENT tme;
            tme.cbSize = sizeof(TRACKMOUSEEVENT);
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            TrackMouseEvent(&tme);
            m_bMouseTracking = true;

            // 컨텐츠에 마우스가 들어오면 닫기 타이머 중지
            StopCloseTimer();
            if (m_pHoverCard && m_pHoverCard->m_pTrigger)
            {
                m_pHoverCard->m_pTrigger->StopCloseTimer();
            }
        }
    }

    void CRadixHoverCardContent::OnMouseLeave()
    {
        CRadixComponent::OnMouseLeave();
        m_bMouseTracking = false;

        // 컨텐츠에서 마우스가 나가면 닫기 타이머 시작
        StartCloseTimer();
    }

    void CRadixHoverCardContent::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_CLOSE_DELAY)
        {
            KillTimer(TIMER_CLOSE_DELAY);
            if (m_pHoverCard)
            {
                m_pHoverCard->Close();
            }
        }
        else
        {
            CRadixComponent::OnTimer(nIDEvent);
        }
    }

    void CRadixHoverCardContent::StartCloseTimer()
    {
        if (m_pHoverCard && ::IsWindow(m_hWnd))
        {
            SetTimer(TIMER_CLOSE_DELAY, m_pHoverCard->GetCloseDelay(), nullptr);
        }
    }

    void CRadixHoverCardContent::StopCloseTimer()
    {
        if (::IsWindow(m_hWnd))
        {
            KillTimer(TIMER_CLOSE_DELAY);
        }
    }

    // CRadixHoverCardArrow
    IMPLEMENT_DYNAMIC(CRadixHoverCardArrow, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixHoverCardArrow, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixHoverCardArrow::CRadixHoverCardArrow()
        : m_side(HoverCardSide::Bottom)
        , m_width(10.0f)
        , m_height(5.0f)
    {
        m_bFocusable = false;
    }

    void CRadixHoverCardArrow::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color fillColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(fillColor);

        if (!pBrush) return;

        ComPtr<ID2D1PathGeometry> pGeometry;
        ComPtr<ID2D1GeometrySink> pSink;

        CD2DFactory::GetInstance().GetD2DFactory()->CreatePathGeometry(pGeometry.GetAddressOf());
        if (!pGeometry) return;

        pGeometry->Open(pSink.GetAddressOf());
        if (!pSink) return;

        float cx = (bounds.left + bounds.right) / 2;
        float cy = (bounds.top + bounds.bottom) / 2;

        switch (m_side)
        {
        case HoverCardSide::Top:
            pSink->BeginFigure(D2D1::Point2F(cx - m_width / 2, bounds.top), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(cx, bounds.bottom));
            pSink->AddLine(D2D1::Point2F(cx + m_width / 2, bounds.top));
            break;

        case HoverCardSide::Bottom:
            pSink->BeginFigure(D2D1::Point2F(cx - m_width / 2, bounds.bottom), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(cx, bounds.top));
            pSink->AddLine(D2D1::Point2F(cx + m_width / 2, bounds.bottom));
            break;

        case HoverCardSide::Left:
            pSink->BeginFigure(D2D1::Point2F(bounds.left, cy - m_width / 2), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(bounds.right, cy));
            pSink->AddLine(D2D1::Point2F(bounds.left, cy + m_width / 2));
            break;

        case HoverCardSide::Right:
            pSink->BeginFigure(D2D1::Point2F(bounds.right, cy - m_width / 2), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(bounds.left, cy));
            pSink->AddLine(D2D1::Point2F(bounds.right, cy + m_width / 2));
            break;
        }

        pSink->EndFigure(D2D1_FIGURE_END_CLOSED);
        pSink->Close();

        pRenderTarget->FillGeometry(pGeometry.Get(), pBrush);
    }

    D2D1_SIZE_F CRadixHoverCardArrow::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_side == HoverCardSide::Top || m_side == HoverCardSide::Bottom)
        {
            return D2D1::SizeF(m_width, m_height);
        }
        else
        {
            return D2D1::SizeF(m_height, m_width);
        }
    }

    // CRadixHoverCard
    IMPLEMENT_DYNAMIC(CRadixHoverCard, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixHoverCard, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixHoverCard::CRadixHoverCard()
        : m_bOpen(false)
        , m_openDelay(700)  // Radix 기본값
        , m_closeDelay(300)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_pArrow(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixHoverCard::~CRadixHoverCard()
    {
    }

    void CRadixHoverCard::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (m_bOpen)
            {
                UpdateContentPosition();
            }
            else if (m_pContent)
            {
                m_pContent->Hide();
            }

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = m_bOpen;
                m_onOpenChangeHandler(args);
            }
        }
    }

    void CRadixHoverCard::Open()
    {
        SetOpen(true);
    }

    void CRadixHoverCard::Close()
    {
        SetOpen(false);
    }

    void CRadixHoverCard::SetTrigger(CRadixHoverCardTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetHoverCard(this);
        }
    }

    void CRadixHoverCard::SetContent(CRadixHoverCardContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetHoverCard(this);
        }
    }

    void CRadixHoverCard::SetArrow(CRadixHoverCardArrow* pArrow)
    {
        m_pArrow = pArrow;
    }

    void CRadixHoverCard::UpdateContentPosition()
    {
        if (!m_pContent || !m_pTrigger)
            return;

        CRect triggerRect;
        if (m_pTrigger->GetSafeHwnd())
        {
            m_pTrigger->GetWindowRect(&triggerRect);
        }
        else
        {
            return;
        }

        CWnd* pParent = m_pTrigger->GetParent();
        if (!pParent) pParent = AfxGetMainWnd();

        m_pContent->Show(triggerRect, pParent);
    }

    void CRadixHoverCard::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링 (컨텐츠는 별도 팝업)
    }

    D2D1_SIZE_F CRadixHoverCard::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixHoverCard::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
