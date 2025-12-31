#include "pch.h"
#include "RadixNavigationMenu.h"

namespace Radix
{
    // CRadixNavigationMenuTrigger
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixNavigationMenuTrigger::CRadixNavigationMenuTrigger()
        : m_pItem(nullptr)
        , m_bActive(false)
        , m_bMouseTracking(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixNavigationMenuTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixNavigationMenuTrigger::SetActive(bool active)
    {
        if (m_bActive != active)
        {
            m_bActive = active;
            InvalidateVisual();
        }
    }

    HRESULT CRadixNavigationMenuTrigger::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixNavigationMenuTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixNavigationMenuTrigger::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bActive || m_bHovered)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = Colors::Gray::Gray3;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds,
                    Tokens::Radius::SM,
                    Tokens::Radius::SM);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixNavigationMenuTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        if (!m_text.empty() && m_pTextFormat)
        {
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                bounds.top,
                bounds.right - m_padding.Right - 16,
                bounds.bottom);

            Color textColor = m_pTheme->GetTextColor();
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pBrush);
            }
        }

        // 화살표 (컨텐츠가 있으면)
        if (m_pItem && m_pItem->GetContent())
        {
            D2D1_RECT_F chevronRect = D2D1::RectF(
                bounds.right - m_padding.Right - 12,
                bounds.top,
                bounds.right - m_padding.Right,
                bounds.bottom);
            DrawChevron(pRenderTarget, chevronRect);
        }
    }

    void CRadixNavigationMenuTrigger::DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color arrowColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(arrowColor);
        if (!pBrush) return;

        float cx = (rect.left + rect.right) / 2;
        float cy = (rect.top + rect.bottom) / 2;

        // 아래쪽 화살표
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx - 3, cy - 2),
            D2D1::Point2F(cx, cy + 2),
            pBrush, 1.5f);
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx, cy + 2),
            D2D1::Point2F(cx + 3, cy - 2),
            pBrush, 1.5f);
    }

    D2D1_SIZE_F CRadixNavigationMenuTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = m_padding.Left + m_padding.Right + 16;  // chevron space

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                10000.0f, 10000.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                width += metrics.width;
            }
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixNavigationMenuTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pItem && m_bEnabled)
        {
            if (m_pItem->IsOpen())
            {
                m_pItem->Close();
            }
            else
            {
                m_pItem->Open();
            }
        }
    }

    void CRadixNavigationMenuTrigger::OnMouseMove(UINT nFlags, CPoint point)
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

            // 호버 시 열기 딜레이
            if (m_pItem && !m_pItem->IsOpen())
            {
                auto* pMenu = m_pItem->GetNavigationMenu();
                if (pMenu && ::IsWindow(m_hWnd))
                {
                    SetTimer(TIMER_OPEN_DELAY, pMenu->GetDelayDuration(), nullptr);
                }
            }
        }
    }

    void CRadixNavigationMenuTrigger::OnMouseLeave()
    {
        CRadixComponent::OnMouseLeave();
        m_bMouseTracking = false;

        KillTimer(TIMER_OPEN_DELAY);

        if (m_pItem && m_pItem->IsOpen())
        {
            auto* pMenu = m_pItem->GetNavigationMenu();
            if (pMenu && ::IsWindow(m_hWnd))
            {
                SetTimer(TIMER_CLOSE_DELAY, pMenu->GetSkipDelayDuration(), nullptr);
            }
        }
    }

    void CRadixNavigationMenuTrigger::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_OPEN_DELAY)
        {
            KillTimer(TIMER_OPEN_DELAY);
            if (m_pItem && m_bHovered)
            {
                m_pItem->Open();
            }
        }
        else if (nIDEvent == TIMER_CLOSE_DELAY)
        {
            KillTimer(TIMER_CLOSE_DELAY);
            if (m_pItem && !m_bHovered)
            {
                // 컨텐츠에 마우스가 있는지 체크
                auto* pContent = m_pItem->GetContent();
                if (pContent && !pContent->IsHovered())
                {
                    m_pItem->Close();
                }
            }
        }
        else
        {
            CRadixComponent::OnTimer(nIDEvent);
        }
    }

    // CRadixNavigationMenuContent
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuContent, CRadixComponent)
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixNavigationMenuContent::CRadixNavigationMenuContent()
        : m_pItem(nullptr)
        , m_bMouseTracking(false)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::MD);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    CRadixNavigationMenuContent::~CRadixNavigationMenuContent()
    {
        if (::IsWindow(m_hWnd))
        {
            DestroyWindow();
        }
    }

    void CRadixNavigationMenuContent::Show(CRect anchorRect, CWnd* pParent)
    {
        if (!pParent)
            return;

        Measure(D2D1::SizeF(500.0f, 400.0f));
        D2D1_SIZE_F contentSize = GetDesiredSize();

        // 트리거 아래에 표시
        int x = anchorRect.left;
        int y = anchorRect.bottom + 4;

        // 화면 경계 체크
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        if (x + static_cast<int>(contentSize.width) > screenWidth)
        {
            x = screenWidth - static_cast<int>(contentSize.width);
        }

        if (!::IsWindow(m_hWnd))
        {
            DWORD dwStyle = WS_POPUP | WS_VISIBLE;
            DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

            CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
                L"", dwStyle,
                x, y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                pParent->GetSafeHwnd(), nullptr);
        }
        else
        {
            SetWindowPos(&CWnd::wndTopMost, x, y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                SWP_SHOWWINDOW);
        }
    }

    void CRadixNavigationMenuContent::Hide()
    {
        if (::IsWindow(m_hWnd))
        {
            ShowWindow(SW_HIDE);
        }
    }

    void CRadixNavigationMenuContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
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

    void CRadixNavigationMenuContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 링크들 렌더링
    }

    D2D1_SIZE_F CRadixNavigationMenuContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(
            300 + m_padding.Left + m_padding.Right,
            200 + m_padding.Top + m_padding.Bottom);
    }

    void CRadixNavigationMenuContent::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 링크들 배치
    }

    void CRadixNavigationMenuContent::OnMouseMove(UINT nFlags, CPoint point)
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

            KillTimer(TIMER_CLOSE_DELAY);
        }
    }

    void CRadixNavigationMenuContent::OnMouseLeave()
    {
        CRadixComponent::OnMouseLeave();
        m_bMouseTracking = false;

        if (m_pItem)
        {
            auto* pMenu = m_pItem->GetNavigationMenu();
            if (pMenu && ::IsWindow(m_hWnd))
            {
                SetTimer(TIMER_CLOSE_DELAY, pMenu->GetSkipDelayDuration(), nullptr);
            }
        }
    }

    void CRadixNavigationMenuContent::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_CLOSE_DELAY)
        {
            KillTimer(TIMER_CLOSE_DELAY);
            if (m_pItem && !m_bHovered)
            {
                auto* pTrigger = m_pItem->GetTrigger();
                if (!pTrigger || !pTrigger->IsHovered())
                {
                    m_pItem->Close();
                }
            }
        }
        else
        {
            CRadixComponent::OnTimer(nIDEvent);
        }
    }

    // CRadixNavigationMenuLink
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuLink, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuLink, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixNavigationMenuLink::CRadixNavigationMenuLink()
        : m_bLinkActive(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"link";
        m_padding = Thickness(Tokens::Space::SM);
        m_cornerRadius = CornerRadius(Tokens::Radius::SM);
    }

    void CRadixNavigationMenuLink::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixNavigationMenuLink::SetDescription(const std::wstring& description)
    {
        if (m_description != description)
        {
            m_description = description;
            InvalidateVisual();
        }
    }

    void CRadixNavigationMenuLink::SetLinkActive(bool active)
    {
        if (m_bLinkActive != active)
        {
            m_bLinkActive = active;
            InvalidateVisual();
        }
    }

    HRESULT CRadixNavigationMenuLink::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTitleFormat.GetAddressOf());
        }

        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::XS,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pDescFormat.GetAddressOf());
        }

        return hr;
    }

    void CRadixNavigationMenuLink::DiscardDeviceResources()
    {
        m_pTitleFormat.Reset();
        m_pDescFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixNavigationMenuLink::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bHovered || m_bLinkActive)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_bLinkActive ?
                m_pTheme->GetPrimaryColor().WithAlpha(0.1f) :
                Colors::Gray::Gray3;

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds,
                    m_cornerRadius.TopLeft,
                    m_cornerRadius.TopLeft);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixNavigationMenuLink::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float y = bounds.top + m_padding.Top;

        // 타이틀
        if (!m_text.empty() && m_pTitleFormat)
        {
            D2D1_RECT_F titleRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                y,
                bounds.right - m_padding.Right,
                y + 20);

            Color textColor = m_pTheme->GetTextColor();
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTitleFormat.Get(),
                    titleRect,
                    pBrush);
            }
            y += 20;
        }

        // 설명
        if (!m_description.empty() && m_pDescFormat)
        {
            D2D1_RECT_F descRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                y,
                bounds.right - m_padding.Right,
                bounds.bottom - m_padding.Bottom);

            Color descColor = m_pTheme->GetTextSecondaryColor();
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(descColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_description.c_str(),
                    static_cast<UINT32>(m_description.length()),
                    m_pDescFormat.Get(),
                    descRect,
                    pBrush);
            }
        }
    }

    D2D1_SIZE_F CRadixNavigationMenuLink::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = m_padding.Top + m_padding.Bottom;

        if (!m_text.empty()) height += 20;
        if (!m_description.empty()) height += 32;

        return D2D1::SizeF(200, height);
    }

    void CRadixNavigationMenuLink::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled && m_onSelectHandler)
        {
            EventArgs args;
            m_onSelectHandler(args);
        }
    }

    // CRadixNavigationMenuItem
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuItem, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuItem, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixNavigationMenuItem::CRadixNavigationMenuItem()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_pMenu(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixNavigationMenuItem::~CRadixNavigationMenuItem()
    {
    }

    void CRadixNavigationMenuItem::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;

            if (m_pTrigger)
            {
                m_pTrigger->SetActive(m_bOpen);
            }

            if (m_bOpen)
            {
                if (m_pMenu)
                {
                    m_pMenu->OnItemOpened(this);
                }
                UpdateContentPosition();
            }
            else
            {
                if (m_pContent)
                {
                    m_pContent->Hide();
                }
                if (m_pMenu)
                {
                    m_pMenu->OnItemClosed(this);
                }
            }
        }
    }

    void CRadixNavigationMenuItem::Open()
    {
        SetOpen(true);
    }

    void CRadixNavigationMenuItem::Close()
    {
        SetOpen(false);
    }

    void CRadixNavigationMenuItem::SetTrigger(CRadixNavigationMenuTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetMenuItem(this);
        }
    }

    void CRadixNavigationMenuItem::SetContent(CRadixNavigationMenuContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetMenuItem(this);
        }
    }

    void CRadixNavigationMenuItem::AddLink(CRadixNavigationMenuLink* pLink)
    {
        if (pLink)
        {
            m_links.push_back(pLink);
        }
    }

    void CRadixNavigationMenuItem::UpdateContentPosition()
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

    void CRadixNavigationMenuItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링
    }

    D2D1_SIZE_F CRadixNavigationMenuItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixNavigationMenuItem::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

    // CRadixNavigationMenuList
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuList, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuList, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixNavigationMenuList::CRadixNavigationMenuList()
    {
        m_bFocusable = false;
    }

    void CRadixNavigationMenuList::AddItem(CRadixNavigationMenuItem* pItem)
    {
        if (pItem)
        {
            m_items.push_back(pItem);
        }
    }

    void CRadixNavigationMenuList::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 아이템들 렌더링
    }

    D2D1_SIZE_F CRadixNavigationMenuList::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float maxHeight = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            totalWidth += size.width + Tokens::Space::XS;
            maxHeight = max(maxHeight, size.height);
        }

        return D2D1::SizeF(totalWidth, maxHeight);
    }

    void CRadixNavigationMenuList::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            pItem->Arrange(D2D1::RectF(x, finalRect.top, x + size.width, finalRect.bottom));
            x += size.width + Tokens::Space::XS;
        }
    }

    // CRadixNavigationMenuIndicator
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuIndicator, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuIndicator, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixNavigationMenuIndicator::CRadixNavigationMenuIndicator()
    {
        m_bFocusable = false;
    }

    void CRadixNavigationMenuIndicator::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color indicatorColor = m_pTheme->GetPrimaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(indicatorColor);

        if (pBrush)
        {
            float cx = (bounds.left + bounds.right) / 2;
            float cy = (bounds.top + bounds.bottom) / 2;

            // 아래 화살표
            pRenderTarget->DrawLine(
                D2D1::Point2F(cx - 5, cy - 3),
                D2D1::Point2F(cx, cy + 3),
                pBrush, 2.0f);
            pRenderTarget->DrawLine(
                D2D1::Point2F(cx, cy + 3),
                D2D1::Point2F(cx + 5, cy - 3),
                pBrush, 2.0f);
        }
    }

    D2D1_SIZE_F CRadixNavigationMenuIndicator::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(20, 10);
    }

    // CRadixNavigationMenuViewport
    IMPLEMENT_DYNAMIC(CRadixNavigationMenuViewport, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenuViewport, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixNavigationMenuViewport::CRadixNavigationMenuViewport()
    {
        m_bFocusable = false;
    }

    void CRadixNavigationMenuViewport::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 뷰포트 컨테이너
    }

    D2D1_SIZE_F CRadixNavigationMenuViewport::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    // CRadixNavigationMenu
    IMPLEMENT_DYNAMIC(CRadixNavigationMenu, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixNavigationMenu, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixNavigationMenu::CRadixNavigationMenu()
        : m_orientation(Orientation::Horizontal)
        , m_delayDuration(200)
        , m_skipDelayDuration(300)
        , m_pList(nullptr)
        , m_pViewport(nullptr)
        , m_pIndicator(nullptr)
        , m_pActiveItem(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"navigation";
    }

    CRadixNavigationMenu::~CRadixNavigationMenu()
    {
    }

    void CRadixNavigationMenu::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixNavigationMenu::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            std::wstring oldValue = m_value;
            m_value = value;

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = m_value;
                m_onValueChangeHandler(args);
            }
        }
    }

    void CRadixNavigationMenu::SetList(CRadixNavigationMenuList* pList)
    {
        m_pList = pList;
    }

    void CRadixNavigationMenu::SetViewport(CRadixNavigationMenuViewport* pViewport)
    {
        m_pViewport = pViewport;
    }

    void CRadixNavigationMenu::SetIndicator(CRadixNavigationMenuIndicator* pIndicator)
    {
        m_pIndicator = pIndicator;
    }

    void CRadixNavigationMenu::OnItemOpened(CRadixNavigationMenuItem* pItem)
    {
        // 이전 열린 아이템 닫기
        if (m_pActiveItem && m_pActiveItem != pItem)
        {
            m_pActiveItem->Close();
        }
        m_pActiveItem = pItem;
    }

    void CRadixNavigationMenu::OnItemClosed(CRadixNavigationMenuItem* pItem)
    {
        if (m_pActiveItem == pItem)
        {
            m_pActiveItem = nullptr;
        }
    }

    void CRadixNavigationMenu::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 리스트 렌더링
    }

    D2D1_SIZE_F CRadixNavigationMenu::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pList)
        {
            m_pList->Measure(availableSize);
            return m_pList->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixNavigationMenu::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pList)
        {
            m_pList->Arrange(finalRect);
        }
    }

} // namespace Radix
