#include "pch.h"
#include "RadixMenubar.h"

namespace Radix
{
    // CRadixMenubarTrigger
    IMPLEMENT_DYNAMIC(CRadixMenubarTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenubarTrigger, CRadixComponent)
        ON_WM_LBUTTONDOWN()
        ON_WM_MOUSEMOVE()
    END_MESSAGE_MAP()

    CRadixMenubarTrigger::CRadixMenubarTrigger()
        : m_pMenu(nullptr)
        , m_pMenubar(nullptr)
        , m_bActive(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"menuitem";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixMenubarTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixMenubarTrigger::SetActive(bool active)
    {
        if (m_bActive != active)
        {
            m_bActive = active;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenubarTrigger::CreateDeviceResources()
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
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixMenubarTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixMenubarTrigger::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bActive || m_bHovered)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_bActive ?
                m_pTheme->GetPrimaryColor().WithAlpha(0.1f) :
                Colors::Gray::Gray3;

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

    void CRadixMenubarTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixMenubarTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = m_padding.Left + m_padding.Right;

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

    void CRadixMenubarTrigger::OnLButtonDown(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonDown(nFlags, point);

        if (m_pMenu && m_pMenubar && m_bEnabled)
        {
            if (m_pMenu->IsOpen())
            {
                m_pMenubar->DeactivateAll();
            }
            else
            {
                m_pMenubar->SetActiveMenu(m_pMenu);
                m_pMenubar->SetNavigating(true);
            }
        }
    }

    void CRadixMenubarTrigger::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        // 네비게이팅 중이면 호버만으로도 메뉴 열기
        if (m_pMenu && m_pMenubar && m_pMenubar->IsNavigating() && m_bHovered)
        {
            if (m_pMenubar->GetActiveMenu() != m_pMenu)
            {
                m_pMenubar->SetActiveMenu(m_pMenu);
            }
        }
    }

    // CRadixMenubarContent
    IMPLEMENT_DYNAMIC(CRadixMenubarContent, CRadixMenuContent)

    BEGIN_MESSAGE_MAP(CRadixMenubarContent, CRadixMenuContent)
    END_MESSAGE_MAP()

    CRadixMenubarContent::CRadixMenubarContent()
        : m_pMenubar(nullptr)
        , m_pMenu(nullptr)
    {
    }

    void CRadixMenubarContent::CloseMenu()
    {
        CRadixMenuContent::CloseMenu();

        if (m_pMenubar)
        {
            m_pMenubar->SetNavigating(false);
            m_pMenubar->DeactivateAll();
        }
    }

    // CRadixMenubarMenu
    IMPLEMENT_DYNAMIC(CRadixMenubarMenu, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenubarMenu, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixMenubarMenu::CRadixMenubarMenu()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_pMenubar(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixMenubarMenu::~CRadixMenubarMenu()
    {
    }

    void CRadixMenubarMenu::SetOpen(bool open)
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
                UpdateContentPosition();
            }
            else if (m_pContent)
            {
                m_pContent->Hide();
            }
        }
    }

    void CRadixMenubarMenu::Open()
    {
        SetOpen(true);
    }

    void CRadixMenubarMenu::Close()
    {
        SetOpen(false);
    }

    void CRadixMenubarMenu::SetTrigger(CRadixMenubarTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetMenubarMenu(this);
            m_pTrigger->SetMenubar(m_pMenubar);
        }
    }

    void CRadixMenubarMenu::SetContent(CRadixMenubarContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetMenubar(m_pMenubar);
            m_pContent->SetMenubarMenu(this);
        }
    }

    void CRadixMenubarMenu::SetMenubar(CRadixMenubar* pMenubar)
    {
        m_pMenubar = pMenubar;
        if (m_pTrigger)
        {
            m_pTrigger->SetMenubar(pMenubar);
        }
        if (m_pContent)
        {
            m_pContent->SetMenubar(pMenubar);
        }
    }

    void CRadixMenubarMenu::UpdateContentPosition()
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

        m_pContent->SetSide(MenuSide::Bottom);
        m_pContent->SetAlign(MenuAlign::Start);
        m_pContent->Show(triggerRect, pParent);
    }

    void CRadixMenubarMenu::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링
    }

    D2D1_SIZE_F CRadixMenubarMenu::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixMenubarMenu::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

    // CRadixMenubar
    IMPLEMENT_DYNAMIC(CRadixMenubar, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenubar, CRadixComponent)
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixMenubar::CRadixMenubar()
        : m_pActiveMenu(nullptr)
        , m_bNavigating(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"menubar";
    }

    CRadixMenubar::~CRadixMenubar()
    {
    }

    void CRadixMenubar::AddMenu(CRadixMenubarMenu* pMenu)
    {
        if (pMenu)
        {
            pMenu->SetMenubar(this);
            m_menus.push_back(pMenu);
        }
    }

    void CRadixMenubar::RemoveMenu(CRadixMenubarMenu* pMenu)
    {
        if (pMenu)
        {
            pMenu->SetMenubar(nullptr);
            m_menus.erase(std::remove(m_menus.begin(), m_menus.end(), pMenu), m_menus.end());
        }
    }

    void CRadixMenubar::SetActiveMenu(CRadixMenubarMenu* pMenu)
    {
        if (m_pActiveMenu == pMenu)
            return;

        // 이전 메뉴 닫기
        if (m_pActiveMenu)
        {
            m_pActiveMenu->Close();
        }

        m_pActiveMenu = pMenu;

        // 새 메뉴 열기
        if (m_pActiveMenu)
        {
            m_pActiveMenu->Open();
        }
    }

    void CRadixMenubar::SetNavigating(bool navigating)
    {
        m_bNavigating = navigating;
    }

    void CRadixMenubar::ActivateFirstMenu()
    {
        if (!m_menus.empty())
        {
            SetNavigating(true);
            SetActiveMenu(m_menus[0]);
        }
    }

    void CRadixMenubar::DeactivateAll()
    {
        if (m_pActiveMenu)
        {
            m_pActiveMenu->Close();
            m_pActiveMenu = nullptr;
        }
        m_bNavigating = false;
    }

    void CRadixMenubar::NavigateNext()
    {
        if (m_menus.empty())
            return;

        int currentIndex = GetMenuIndex(m_pActiveMenu);
        int nextIndex = (currentIndex + 1) % m_menus.size();
        SetActiveMenu(m_menus[nextIndex]);
    }

    void CRadixMenubar::NavigatePrev()
    {
        if (m_menus.empty())
            return;

        int currentIndex = GetMenuIndex(m_pActiveMenu);
        int prevIndex = currentIndex - 1;
        if (prevIndex < 0)
            prevIndex = static_cast<int>(m_menus.size()) - 1;
        SetActiveMenu(m_menus[prevIndex]);
    }

    int CRadixMenubar::GetMenuIndex(CRadixMenubarMenu* pMenu) const
    {
        for (size_t i = 0; i < m_menus.size(); i++)
        {
            if (m_menus[i] == pMenu)
                return static_cast<int>(i);
        }
        return 0;
    }

    void CRadixMenubar::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);

        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }

        // 하단 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            pRenderTarget->DrawLine(
                D2D1::Point2F(bounds.left, bounds.bottom),
                D2D1::Point2F(bounds.right, bounds.bottom),
                pBorderBrush, 1.0f);
        }
    }

    void CRadixMenubar::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 메뉴들 렌더링
    }

    D2D1_SIZE_F CRadixMenubar::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float maxHeight = 0;

        for (auto* pMenu : m_menus)
        {
            pMenu->Measure(availableSize);
            D2D1_SIZE_F size = pMenu->GetDesiredSize();
            totalWidth += size.width;
            maxHeight = max(maxHeight, size.height);
        }

        return D2D1::SizeF(availableSize.width, maxHeight);  // 전체 너비 사용
    }

    void CRadixMenubar::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left + Tokens::Space::XS;

        for (auto* pMenu : m_menus)
        {
            D2D1_SIZE_F size = pMenu->GetDesiredSize();
            pMenu->Arrange(D2D1::RectF(x, finalRect.top, x + size.width, finalRect.bottom));
            x += size.width + Tokens::Space::XS;
        }
    }

    void CRadixMenubar::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        switch (nChar)
        {
        case VK_LEFT:
            if (m_bNavigating)
            {
                NavigatePrev();
            }
            break;
        case VK_RIGHT:
            if (m_bNavigating)
            {
                NavigateNext();
            }
            break;
        case VK_ESCAPE:
            DeactivateAll();
            break;
        default:
            CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
            break;
        }
    }

} // namespace Radix
