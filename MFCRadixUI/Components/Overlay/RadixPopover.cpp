#include "pch.h"
#include "RadixPopover.h"

namespace Radix
{
    // CRadixPopoverAnchor
    IMPLEMENT_DYNAMIC(CRadixPopoverAnchor, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopoverAnchor, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixPopoverAnchor::CRadixPopoverAnchor()
        : m_pPopover(nullptr)
    {
        m_bFocusable = false;
    }

    void CRadixPopoverAnchor::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Anchor는 보이지 않는 요소
    }

    D2D1_SIZE_F CRadixPopoverAnchor::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(0, 0);
    }

    // CRadixPopoverTrigger
    IMPLEMENT_DYNAMIC(CRadixPopoverTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopoverTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixPopoverTrigger::CRadixPopoverTrigger()
        : m_pPopover(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
    }

    void CRadixPopoverTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거는 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixPopoverTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(Tokens::Height::MD, Tokens::Height::MD);
    }

    void CRadixPopoverTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pPopover && m_bEnabled)
        {
            m_pPopover->Toggle();
        }
    }

    // CRadixPopoverContent
    IMPLEMENT_DYNAMIC(CRadixPopoverContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopoverContent, CRadixComponent)
        ON_WM_KILLFOCUS()
    END_MESSAGE_MAP()

    CRadixPopoverContent::CRadixPopoverContent()
        : m_pPopover(nullptr)
        , m_side(PopoverSide::Bottom)
        , m_align(PopoverAlign::Center)
        , m_sideOffset(4)
        , m_alignOffset(0)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::MD);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
        m_accessibleRole = L"dialog";
    }

    CRadixPopoverContent::~CRadixPopoverContent()
    {
        if (::IsWindow(m_hWnd))
        {
            DestroyWindow();
        }
    }

    void CRadixPopoverContent::Show(CRect anchorRect, CWnd* pParent)
    {
        if (!pParent)
            return;

        // 크기 측정
        Measure(D2D1::SizeF(400.0f, 300.0f));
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

        SetFocus();
    }

    void CRadixPopoverContent::Hide()
    {
        if (::IsWindow(m_hWnd))
        {
            ShowWindow(SW_HIDE);
        }
    }

    CPoint CRadixPopoverContent::CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize)
    {
        CPoint pos;

        switch (m_side)
        {
        case PopoverSide::Top:
            pos.y = anchorRect.top - static_cast<int>(contentSize.height) - m_sideOffset;
            break;
        case PopoverSide::Bottom:
            pos.y = anchorRect.bottom + m_sideOffset;
            break;
        case PopoverSide::Left:
            pos.x = anchorRect.left - static_cast<int>(contentSize.width) - m_sideOffset;
            break;
        case PopoverSide::Right:
            pos.x = anchorRect.right + m_sideOffset;
            break;
        }

        // 정렬 계산
        if (m_side == PopoverSide::Top || m_side == PopoverSide::Bottom)
        {
            switch (m_align)
            {
            case PopoverAlign::Start:
                pos.x = anchorRect.left + m_alignOffset;
                break;
            case PopoverAlign::Center:
                pos.x = anchorRect.left + (anchorRect.Width() - static_cast<int>(contentSize.width)) / 2 + m_alignOffset;
                break;
            case PopoverAlign::End:
                pos.x = anchorRect.right - static_cast<int>(contentSize.width) + m_alignOffset;
                break;
            }
        }
        else
        {
            switch (m_align)
            {
            case PopoverAlign::Start:
                pos.y = anchorRect.top + m_alignOffset;
                break;
            case PopoverAlign::Center:
                pos.y = anchorRect.top + (anchorRect.Height() - static_cast<int>(contentSize.height)) / 2 + m_alignOffset;
                break;
            case PopoverAlign::End:
                pos.y = anchorRect.bottom - static_cast<int>(contentSize.height) + m_alignOffset;
                break;
            }
        }

        return pos;
    }

    void CRadixPopoverContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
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

    void CRadixPopoverContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixPopoverContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(
            200 + m_padding.Left + m_padding.Right,
            100 + m_padding.Top + m_padding.Bottom);
    }

    void CRadixPopoverContent::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);

        // 포커스를 잃으면 닫기 (모달이 아닌 경우)
        if (m_pPopover && !m_pPopover->IsModal())
        {
            // 자식 윈도우로 포커스가 이동한 경우는 제외
            if (pNewWnd && !IsChild(pNewWnd))
            {
                m_pPopover->Close();
            }
        }
    }

    // CRadixPopoverClose
    IMPLEMENT_DYNAMIC(CRadixPopoverClose, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopoverClose, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixPopoverClose::CRadixPopoverClose()
        : m_pPopover(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_accessibleName = L"Close";
    }

    void CRadixPopoverClose::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        DrawCloseIcon(pRenderTarget, bounds);
    }

    D2D1_SIZE_F CRadixPopoverClose::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(24.0f, 24.0f);
    }

    void CRadixPopoverClose::DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_bHovered ?
            m_pTheme->GetTextColor() :
            m_pTheme->GetTextSecondaryColor();

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush) return;

        float centerX = (rect.left + rect.right) / 2;
        float centerY = (rect.top + rect.bottom) / 2;
        float size = 5.0f;

        pRenderTarget->DrawLine(
            D2D1::Point2F(centerX - size, centerY - size),
            D2D1::Point2F(centerX + size, centerY + size),
            pBrush, 1.5f);

        pRenderTarget->DrawLine(
            D2D1::Point2F(centerX + size, centerY - size),
            D2D1::Point2F(centerX - size, centerY + size),
            pBrush, 1.5f);
    }

    void CRadixPopoverClose::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pPopover && m_bEnabled)
        {
            m_pPopover->Close();
        }
    }

    // CRadixPopoverArrow
    IMPLEMENT_DYNAMIC(CRadixPopoverArrow, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopoverArrow, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixPopoverArrow::CRadixPopoverArrow()
        : m_side(PopoverSide::Bottom)
        , m_width(10.0f)
        , m_height(5.0f)
    {
        m_bFocusable = false;
    }

    void CRadixPopoverArrow::OnRender(ID2D1RenderTarget* pRenderTarget)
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
        case PopoverSide::Top:
            pSink->BeginFigure(D2D1::Point2F(cx - m_width / 2, bounds.top), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(cx, bounds.bottom));
            pSink->AddLine(D2D1::Point2F(cx + m_width / 2, bounds.top));
            break;

        case PopoverSide::Bottom:
            pSink->BeginFigure(D2D1::Point2F(cx - m_width / 2, bounds.bottom), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(cx, bounds.top));
            pSink->AddLine(D2D1::Point2F(cx + m_width / 2, bounds.bottom));
            break;

        case PopoverSide::Left:
            pSink->BeginFigure(D2D1::Point2F(bounds.left, cy - m_width / 2), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(bounds.right, cy));
            pSink->AddLine(D2D1::Point2F(bounds.left, cy + m_width / 2));
            break;

        case PopoverSide::Right:
            pSink->BeginFigure(D2D1::Point2F(bounds.right, cy - m_width / 2), D2D1_FIGURE_BEGIN_FILLED);
            pSink->AddLine(D2D1::Point2F(bounds.left, cy));
            pSink->AddLine(D2D1::Point2F(bounds.right, cy + m_width / 2));
            break;
        }

        pSink->EndFigure(D2D1_FIGURE_END_CLOSED);
        pSink->Close();

        pRenderTarget->FillGeometry(pGeometry.Get(), pBrush);
    }

    D2D1_SIZE_F CRadixPopoverArrow::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_side == PopoverSide::Top || m_side == PopoverSide::Bottom)
        {
            return D2D1::SizeF(m_width, m_height);
        }
        else
        {
            return D2D1::SizeF(m_height, m_width);
        }
    }

    // CRadixPopover
    IMPLEMENT_DYNAMIC(CRadixPopover, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPopover, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixPopover::CRadixPopover()
        : m_bOpen(false)
        , m_bModal(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_pAnchor(nullptr)
        , m_pCloseButton(nullptr)
        , m_pArrow(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixPopover::~CRadixPopover()
    {
    }

    void CRadixPopover::SetOpen(bool open)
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

    void CRadixPopover::Open()
    {
        SetOpen(true);
    }

    void CRadixPopover::Close()
    {
        SetOpen(false);
    }

    void CRadixPopover::Toggle()
    {
        SetOpen(!m_bOpen);
    }

    void CRadixPopover::SetTrigger(CRadixPopoverTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetPopover(this);
        }
    }

    void CRadixPopover::SetContent(CRadixPopoverContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetPopover(this);
        }
    }

    void CRadixPopover::SetAnchor(CRadixPopoverAnchor* pAnchor)
    {
        m_pAnchor = pAnchor;
        if (m_pAnchor)
        {
            m_pAnchor->SetPopover(this);
        }
    }

    void CRadixPopover::SetCloseButton(CRadixPopoverClose* pClose)
    {
        m_pCloseButton = pClose;
        if (m_pCloseButton)
        {
            m_pCloseButton->SetPopover(this);
        }
    }

    void CRadixPopover::SetArrow(CRadixPopoverArrow* pArrow)
    {
        m_pArrow = pArrow;
    }

    void CRadixPopover::UpdateContentPosition()
    {
        if (!m_pContent || !m_pTrigger)
            return;

        CRect triggerRect;
        if (m_pTrigger->GetSafeHwnd())
        {
            m_pTrigger->GetWindowRect(&triggerRect);
        }
        else if (m_pAnchor && m_pAnchor->GetSafeHwnd())
        {
            m_pAnchor->GetWindowRect(&triggerRect);
        }
        else
        {
            return;
        }

        CWnd* pParent = m_pTrigger->GetParent();
        if (!pParent) pParent = AfxGetMainWnd();

        m_pContent->Show(triggerRect, pParent);
    }

    void CRadixPopover::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링 (컨텐츠는 별도 팝업)
    }

    D2D1_SIZE_F CRadixPopover::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixPopover::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
