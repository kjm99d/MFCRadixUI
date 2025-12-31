#include "pch.h"
#include "RadixSelect.h"

namespace Radix
{
    // CRadixSelectTrigger
    IMPLEMENT_DYNAMIC(CRadixSelectTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixSelectTrigger::CRadixSelectTrigger()
        : m_pSelect(nullptr)
        , m_placeholder(L"Select...")
    {
        m_bFocusable = true;
        m_accessibleRole = L"combobox";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixSelectTrigger::SetPlaceholder(const std::wstring& placeholder)
    {
        if (m_placeholder != placeholder)
        {
            m_placeholder = placeholder;
            InvalidateVisual();
        }
    }

    void CRadixSelectTrigger::UpdateDisplayText(const std::wstring& text)
    {
        if (m_displayText != text)
        {
            m_displayText = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixSelectTrigger::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixSelectTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixSelectTrigger::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, Tokens::Radius::MD, Tokens::Radius::MD);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 테두리
        Color borderColor = m_bHovered ? m_pTheme->GetPrimaryColor() : m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, Tokens::Radius::MD, Tokens::Radius::MD);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixSelectTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        float chevronWidth = 16.0f;

        // 텍스트 영역
        D2D1_RECT_F textRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            bounds.top + m_padding.Top,
            bounds.right - m_padding.Right - chevronWidth - Tokens::Space::SM,
            bounds.bottom - m_padding.Bottom);

        std::wstring displayText = m_displayText.empty() ? m_placeholder : m_displayText;
        Color textColor = m_displayText.empty() ?
            m_pTheme->GetTextSecondaryColor() : m_pTheme->GetTextColor();

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
        if (pBrush)
        {
            pRenderTarget->DrawText(
                displayText.c_str(),
                static_cast<UINT32>(displayText.length()),
                m_pTextFormat.Get(),
                textRect,
                pBrush);
        }

        // 쉐브론 아이콘
        D2D1_RECT_F chevronRect = D2D1::RectF(
            bounds.right - m_padding.Right - chevronWidth,
            bounds.top + (bounds.bottom - bounds.top - chevronWidth) / 2,
            bounds.right - m_padding.Right,
            bounds.top + (bounds.bottom - bounds.top + chevronWidth) / 2);
        DrawChevron(pRenderTarget, chevronRect);
    }

    void CRadixSelectTrigger::DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush)
            return;

        float centerX = (rect.left + rect.right) / 2;
        float centerY = (rect.top + rect.bottom) / 2;
        float size = 4.0f;

        // 아래 화살표
        D2D1_POINT_2F points[3] = {
            D2D1::Point2F(centerX - size, centerY - size / 2),
            D2D1::Point2F(centerX + size, centerY - size / 2),
            D2D1::Point2F(centerX, centerY + size / 2)
        };

        pRenderTarget->DrawLine(points[0], points[2], pBrush, 1.5f);
        pRenderTarget->DrawLine(points[1], points[2], pBrush, 1.5f);
    }

    D2D1_SIZE_F CRadixSelectTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float width = 200.0f;  // 기본 너비
        float height = Tokens::Height::MD;
        return D2D1::SizeF(width, height);
    }

    void CRadixSelectTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pSelect && m_bEnabled)
        {
            if (m_pSelect->IsOpen())
                m_pSelect->Close();
            else
                m_pSelect->Open();
        }
    }

    // CRadixSelectValue
    IMPLEMENT_DYNAMIC(CRadixSelectValue, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectValue, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelectValue::CRadixSelectValue()
    {
        m_bFocusable = false;
    }

    void CRadixSelectValue::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            m_value = value;
            InvalidateVisual();
        }
    }

    void CRadixSelectValue::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거에서 직접 렌더링
    }

    D2D1_SIZE_F CRadixSelectValue::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(0, 0);
    }

    // CRadixSelectIcon
    IMPLEMENT_DYNAMIC(CRadixSelectIcon, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectIcon, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelectIcon::CRadixSelectIcon()
    {
        m_bFocusable = false;
    }

    void CRadixSelectIcon::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거에서 직접 렌더링
    }

    D2D1_SIZE_F CRadixSelectIcon::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(16.0f, 16.0f);
    }

    // CRadixSelectContent
    IMPLEMENT_DYNAMIC(CRadixSelectContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectContent, CRadixComponent)
        ON_WM_LBUTTONUP()
        ON_WM_MOUSEMOVE()
        ON_WM_KEYDOWN()
        ON_WM_KILLFOCUS()
    END_MESSAGE_MAP()

    CRadixSelectContent::CRadixSelectContent()
        : m_pSelect(nullptr)
        , m_highlightedIndex(-1)
    {
        m_bFocusable = true;
        m_accessibleRole = L"listbox";
        m_padding = Thickness(Tokens::Space::XS);
    }

    CRadixSelectContent::~CRadixSelectContent()
    {
    }

    void CRadixSelectContent::SetHighlightedIndex(int index)
    {
        if (m_highlightedIndex != index)
        {
            m_highlightedIndex = index;
            InvalidateVisual();
        }
    }

    void CRadixSelectContent::Show(CRect anchorRect, CWnd* pParent)
    {
        if (!GetSafeHwnd())
        {
            DWORD dwStyle = WS_POPUP;
            DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

            CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
                L"", dwStyle, 0, 0, 0, 0, pParent->GetSafeHwnd(), nullptr);
        }

        // 크기 계산
        Measure(D2D1::SizeF(300.0f, 400.0f));
        D2D1_SIZE_F size = GetDesiredSize();

        // 위치 결정
        int x = anchorRect.left;
        int y = anchorRect.bottom + 4;

        // 화면 경계 체크
        HMONITOR hMonitor = MonitorFromPoint(CPoint(x, y), MONITOR_DEFAULTTONEAREST);
        MONITORINFO mi = { sizeof(mi) };
        GetMonitorInfo(hMonitor, &mi);

        if (y + static_cast<int>(size.height) > mi.rcWork.bottom)
        {
            y = anchorRect.top - static_cast<int>(size.height) - 4;
        }
        if (x + static_cast<int>(size.width) > mi.rcWork.right)
        {
            x = mi.rcWork.right - static_cast<int>(size.width);
        }

        SetWindowPos(nullptr, x, y,
            static_cast<int>(size.width), static_cast<int>(size.height),
            SWP_NOZORDER | SWP_SHOWWINDOW);

        // 현재 선택된 아이템 하이라이트
        if (m_pSelect)
        {
            int index = m_pSelect->GetItemIndex(m_pSelect->GetValue());
            SetHighlightedIndex(index);
        }

        SetFocus();
    }

    void CRadixSelectContent::Hide()
    {
        if (GetSafeHwnd())
        {
            ShowWindow(SW_HIDE);
        }
    }

    HRESULT CRadixSelectContent::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::XS,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pDescFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixSelectContent::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        m_pDescFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixSelectContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, Tokens::Radius::MD, Tokens::Radius::MD);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, Tokens::Radius::MD, Tokens::Radius::MD);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixSelectContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_pSelect || !m_pTextFormat)
            return;

        const auto& items = m_pSelect->GetItems();
        float itemHeight = Tokens::Height::SM;
        D2D1_RECT_F bounds = GetBounds();
        float y = bounds.top + m_padding.Top;

        for (int i = 0; i < static_cast<int>(items.size()); i++)
        {
            const SelectItem& item = items[i];
            D2D1_RECT_F itemRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                y,
                bounds.right - m_padding.Right,
                y + itemHeight);

            // 하이라이트 배경
            if (i == m_highlightedIndex)
            {
                Color hlColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
                ID2D1SolidColorBrush* pHlBrush = GetCachedBrush(hlColor);
                if (pHlBrush)
                {
                    D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                        itemRect, Tokens::Radius::SM, Tokens::Radius::SM);
                    pRenderTarget->FillRoundedRectangle(roundedRect, pHlBrush);
                }
            }

            // 선택 체크마크
            bool isSelected = (m_pSelect->GetValue() == item.value);
            if (isSelected)
            {
                Color checkColor = m_pTheme->GetPrimaryColor();
                ID2D1SolidColorBrush* pCheckBrush = GetCachedBrush(checkColor);
                if (pCheckBrush)
                {
                    float checkX = itemRect.left + 8.0f;
                    float checkY = (itemRect.top + itemRect.bottom) / 2;
                    pRenderTarget->DrawLine(
                        D2D1::Point2F(checkX, checkY),
                        D2D1::Point2F(checkX + 4, checkY + 4),
                        pCheckBrush, 2.0f);
                    pRenderTarget->DrawLine(
                        D2D1::Point2F(checkX + 4, checkY + 4),
                        D2D1::Point2F(checkX + 10, checkY - 4),
                        pCheckBrush, 2.0f);
                }
            }

            // 텍스트
            D2D1_RECT_F textRect = D2D1::RectF(
                itemRect.left + 24.0f,
                itemRect.top,
                itemRect.right,
                itemRect.bottom);

            Color textColor = item.disabled ?
                m_pTheme->GetTextSecondaryColor() : m_pTheme->GetTextColor();
            ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
            if (pTextBrush)
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                pRenderTarget->DrawText(
                    item.text.c_str(),
                    static_cast<UINT32>(item.text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }

            y += itemHeight;
        }
    }

    D2D1_SIZE_F CRadixSelectContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (!m_pSelect)
            return D2D1::SizeF(200.0f, 100.0f);

        float itemHeight = Tokens::Height::SM;
        int itemCount = m_pSelect->GetItemCount();
        float width = 200.0f;
        float height = m_padding.Top + m_padding.Bottom + itemHeight * itemCount;

        return D2D1::SizeF(width, height);
    }

    void CRadixSelectContent::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 아이템들은 OnRender에서 직접 그림
    }

    CRect CRadixSelectContent::GetItemRect(int index) const
    {
        if (!m_pSelect || index < 0 || index >= m_pSelect->GetItemCount())
            return CRect();

        D2D1_RECT_F bounds = GetBounds();
        float itemHeight = Tokens::Height::SM;
        float y = bounds.top + m_padding.Top + itemHeight * index;

        return CRect(
            static_cast<int>(bounds.left + m_padding.Left),
            static_cast<int>(y),
            static_cast<int>(bounds.right - m_padding.Right),
            static_cast<int>(y + itemHeight));
    }

    int CRadixSelectContent::GetItemAtPoint(CPoint pt) const
    {
        if (!m_pSelect)
            return -1;

        D2D1_RECT_F bounds = GetBounds();
        float itemHeight = Tokens::Height::SM;
        float contentTop = bounds.top + m_padding.Top;

        if (pt.x < bounds.left + m_padding.Left || pt.x > bounds.right - m_padding.Right)
            return -1;

        if (pt.y < contentTop)
            return -1;

        int index = static_cast<int>((pt.y - contentTop) / itemHeight);
        if (index >= 0 && index < m_pSelect->GetItemCount())
            return index;

        return -1;
    }

    void CRadixSelectContent::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        int index = GetItemAtPoint(point);
        if (index >= 0 && m_pSelect)
        {
            const auto& items = m_pSelect->GetItems();
            if (!items[index].disabled)
            {
                m_pSelect->SelectValue(items[index].value);
            }
        }
    }

    void CRadixSelectContent::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        int index = GetItemAtPoint(point);
        if (index >= 0 && m_pSelect)
        {
            const auto& items = m_pSelect->GetItems();
            if (!items[index].disabled)
            {
                SetHighlightedIndex(index);
            }
        }
    }

    void CRadixSelectContent::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (!m_pSelect)
        {
            CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
            return;
        }

        const auto& items = m_pSelect->GetItems();
        int itemCount = static_cast<int>(items.size());

        switch (nChar)
        {
        case VK_UP:
            if (m_highlightedIndex > 0)
            {
                SetHighlightedIndex(m_highlightedIndex - 1);
            }
            break;
        case VK_DOWN:
            if (m_highlightedIndex < itemCount - 1)
            {
                SetHighlightedIndex(m_highlightedIndex + 1);
            }
            break;
        case VK_RETURN:
            if (m_highlightedIndex >= 0 && m_highlightedIndex < itemCount)
            {
                if (!items[m_highlightedIndex].disabled)
                {
                    m_pSelect->SelectValue(items[m_highlightedIndex].value);
                }
            }
            break;
        case VK_ESCAPE:
            m_pSelect->Close();
            break;
        default:
            CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
            break;
        }
    }

    void CRadixSelectContent::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);

        // 포커스를 잃으면 닫기
        if (m_pSelect)
        {
            m_pSelect->Close();
        }
    }

    // CRadixSelectItem
    IMPLEMENT_DYNAMIC(CRadixSelectItem, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectItem, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelectItem::CRadixSelectItem()
        : m_bHighlighted(false)
        , m_bSelected(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"option";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixSelectItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixSelectItem::SetHighlighted(bool highlighted)
    {
        if (m_bHighlighted != highlighted)
        {
            m_bHighlighted = highlighted;
            InvalidateVisual();
        }
    }

    void CRadixSelectItem::SetSelected(bool selected)
    {
        if (m_bSelected != selected)
        {
            m_bSelected = selected;
            InvalidateVisual();
        }
    }

    HRESULT CRadixSelectItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixSelectItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixSelectItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bHighlighted)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds, Tokens::Radius::SM, Tokens::Radius::SM);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixSelectItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();

        // 선택 체크마크
        if (m_bSelected)
        {
            Color checkColor = m_pTheme->GetPrimaryColor();
            ID2D1SolidColorBrush* pCheckBrush = GetCachedBrush(checkColor);
            if (pCheckBrush)
            {
                float checkX = bounds.left + m_padding.Left;
                float checkY = (bounds.top + bounds.bottom) / 2;
                pRenderTarget->DrawLine(
                    D2D1::Point2F(checkX, checkY),
                    D2D1::Point2F(checkX + 4, checkY + 4),
                    pCheckBrush, 2.0f);
                pRenderTarget->DrawLine(
                    D2D1::Point2F(checkX + 4, checkY + 4),
                    D2D1::Point2F(checkX + 10, checkY - 4),
                    pCheckBrush, 2.0f);
            }
        }

        // 텍스트
        D2D1_RECT_F textRect = D2D1::RectF(
            bounds.left + m_padding.Left + 20.0f,
            bounds.top + m_padding.Top,
            bounds.right - m_padding.Right,
            bounds.bottom - m_padding.Bottom);

        Color textColor = m_bEnabled ? m_pTheme->GetTextColor() : m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
        if (pBrush)
        {
            m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                textRect,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixSelectItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, Tokens::Height::SM);
    }

    // CRadixSelectGroup
    IMPLEMENT_DYNAMIC(CRadixSelectGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelectGroup::CRadixSelectGroup()
    {
        m_bFocusable = false;
        m_accessibleRole = L"group";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixSelectGroup::SetLabel(const std::wstring& label)
    {
        if (m_label != label)
        {
            m_label = label;
            InvalidateVisual();
        }
    }

    void CRadixSelectGroup::AddItem(CRadixSelectItem* pItem)
    {
        if (pItem)
        {
            m_items.push_back(pItem);
        }
    }

    HRESULT CRadixSelectGroup::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::XS,
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pLabelFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixSelectGroup::DiscardDeviceResources()
    {
        m_pLabelFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixSelectGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_label.empty() || !m_pLabelFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        D2D1_RECT_F labelRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            bounds.top + m_padding.Top,
            bounds.right - m_padding.Right,
            bounds.top + 20.0f);

        Color labelColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(labelColor);
        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_label.c_str(),
                static_cast<UINT32>(m_label.length()),
                m_pLabelFormat.Get(),
                labelRect,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixSelectGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = 20.0f;  // 라벨 높이
        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            height += pItem->GetDesiredSize().height;
        }
        return D2D1::SizeF(availableSize.width, height);
    }

    void CRadixSelectGroup::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top + 20.0f;  // 라벨 높이
        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            pItem->Arrange(D2D1::RectF(finalRect.left, y, finalRect.right, y + size.height));
            y += size.height;
        }
    }

    // CRadixSelectSeparator
    IMPLEMENT_DYNAMIC(CRadixSelectSeparator, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelectSeparator, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelectSeparator::CRadixSelectSeparator()
    {
        m_bFocusable = false;
        m_margin = Thickness(0, Tokens::Space::XS);
    }

    void CRadixSelectSeparator::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float y = (bounds.top + bounds.bottom) / 2;

        Color lineColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(lineColor);
        if (pBrush)
        {
            pRenderTarget->DrawLine(
                D2D1::Point2F(bounds.left + Tokens::Space::SM, y),
                D2D1::Point2F(bounds.right - Tokens::Space::SM, y),
                pBrush, 1.0f);
        }
    }

    D2D1_SIZE_F CRadixSelectSeparator::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 1.0f);
    }

    // CRadixSelect
    IMPLEMENT_DYNAMIC(CRadixSelect, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSelect, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSelect::CRadixSelect()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"combobox";
    }

    CRadixSelect::~CRadixSelect()
    {
    }

    void CRadixSelect::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            std::wstring oldValue = m_value;
            m_value = value;
            UpdateTriggerDisplay();

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = value;
                m_onValueChangeHandler(args);
            }
        }
    }

    void CRadixSelect::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;

            if (m_bOpen)
            {
                if (m_pContent && m_pTrigger)
                {
                    CRect triggerRect;
                    if (m_pTrigger->GetSafeHwnd())
                    {
                        m_pTrigger->GetWindowRect(&triggerRect);
                    }
                    else if (GetSafeHwnd())
                    {
                        GetWindowRect(&triggerRect);
                    }

                    CWnd* pParent = GetParent();
                    if (!pParent) pParent = AfxGetMainWnd();

                    m_pContent->Show(triggerRect, pParent);
                }
            }
            else
            {
                if (m_pContent)
                {
                    m_pContent->Hide();
                }
            }

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = !open;
                args.NewValue = open;
                m_onOpenChangeHandler(args);
            }
        }
    }

    void CRadixSelect::Open()
    {
        SetOpen(true);
    }

    void CRadixSelect::Close()
    {
        SetOpen(false);
    }

    void CRadixSelect::AddItem(const SelectItem& item)
    {
        m_items.push_back(item);
    }

    void CRadixSelect::RemoveItem(const std::wstring& value)
    {
        m_items.erase(
            std::remove_if(m_items.begin(), m_items.end(),
                [&value](const SelectItem& item) { return item.value == value; }),
            m_items.end());
    }

    void CRadixSelect::ClearItems()
    {
        m_items.clear();
    }

    const SelectItem* CRadixSelect::GetItemByValue(const std::wstring& value) const
    {
        for (const auto& item : m_items)
        {
            if (item.value == value)
                return &item;
        }
        return nullptr;
    }

    int CRadixSelect::GetItemIndex(const std::wstring& value) const
    {
        for (int i = 0; i < static_cast<int>(m_items.size()); i++)
        {
            if (m_items[i].value == value)
                return i;
        }
        return -1;
    }

    void CRadixSelect::SetTrigger(CRadixSelectTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetSelect(this);
        }
        UpdateTriggerDisplay();
    }

    void CRadixSelect::SetContent(CRadixSelectContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetSelect(this);
        }
    }

    void CRadixSelect::SelectValue(const std::wstring& value)
    {
        SetValue(value);
        Close();
    }

    void CRadixSelect::UpdateTriggerDisplay()
    {
        if (m_pTrigger)
        {
            const SelectItem* pItem = GetItemByValue(m_value);
            if (pItem)
            {
                m_pTrigger->UpdateDisplayText(pItem->text);
            }
            else
            {
                m_pTrigger->UpdateDisplayText(L"");
            }
        }
    }

    void CRadixSelect::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거가 직접 렌더링
    }

    D2D1_SIZE_F CRadixSelect::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(200.0f, Tokens::Height::MD);
    }

    void CRadixSelect::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
