#include "pch.h"
#include "RadixToolbar.h"

namespace Radix
{
    // CRadixToolbarButton
    IMPLEMENT_DYNAMIC(CRadixToolbarButton, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbarButton, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixToolbarButton::CRadixToolbarButton()
        : m_bPressed(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixToolbarButton::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixToolbarButton::SetPressed(bool pressed)
    {
        if (m_bPressed != pressed)
        {
            m_bPressed = pressed;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToolbarButton::CreateDeviceResources()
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

    void CRadixToolbarButton::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToolbarButton::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bPressed || m_bHovered)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_bPressed ?
                m_pTheme->GetPrimaryColor().WithAlpha(0.15f) :
                Colors::Gray::Gray3;

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds, Tokens::Radius::SM, Tokens::Radius::SM);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixToolbarButton::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_bEnabled ? m_pTheme->GetTextColor() : m_pTheme->GetSecondaryTextColor();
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

    D2D1_SIZE_F CRadixToolbarButton::MeasureOverride(D2D1_SIZE_F availableSize)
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

    void CRadixToolbarButton::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled && m_onClickHandler)
        {
            EventArgs args;
            m_onClickHandler(args);
        }
    }

    // CRadixToolbarSeparator
    IMPLEMENT_DYNAMIC(CRadixToolbarSeparator, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbarSeparator, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToolbarSeparator::CRadixToolbarSeparator()
    {
        m_bFocusable = false;
        m_accessibleRole = L"separator";
        m_margin = Thickness(Tokens::Space::XS, 0);
    }

    void CRadixToolbarSeparator::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float x = (bounds.left + bounds.right) / 2;

        Color lineColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(lineColor);
        if (pBrush)
        {
            pRenderTarget->DrawLine(
                D2D1::Point2F(x, bounds.top + 4.0f),
                D2D1::Point2F(x, bounds.bottom - 4.0f),
                pBrush, 1.0f);
        }
    }

    D2D1_SIZE_F CRadixToolbarSeparator::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(1.0f, Tokens::Height::SM);
    }

    // CRadixToolbarLink
    IMPLEMENT_DYNAMIC(CRadixToolbarLink, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbarLink, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixToolbarLink::CRadixToolbarLink()
    {
        m_bFocusable = true;
        m_accessibleRole = L"link";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixToolbarLink::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToolbarLink::CreateDeviceResources()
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

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixToolbarLink::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToolbarLink::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_bHovered)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = Colors::Gray::Gray3;
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds, Tokens::Radius::SM, Tokens::Radius::SM);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixToolbarLink::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_bHovered ?
            m_pTheme->GetPrimaryColor() : m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);

            // 밑줄
            if (m_bHovered)
            {
                float y = bounds.bottom - 4.0f;
                float textWidth = 0;

                ComPtr<IDWriteTextLayout> pLayout;
                CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    bounds.right - bounds.left, bounds.bottom - bounds.top,
                    pLayout.GetAddressOf());

                if (pLayout)
                {
                    DWRITE_TEXT_METRICS metrics;
                    pLayout->GetMetrics(&metrics);
                    textWidth = metrics.width;
                }

                float centerX = (bounds.left + bounds.right) / 2;
                pRenderTarget->DrawLine(
                    D2D1::Point2F(centerX - textWidth / 2, y),
                    D2D1::Point2F(centerX + textWidth / 2, y),
                    pBrush, 1.0f);
            }
        }
    }

    D2D1_SIZE_F CRadixToolbarLink::MeasureOverride(D2D1_SIZE_F availableSize)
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

    void CRadixToolbarLink::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled && m_onClickHandler)
        {
            EventArgs args;
            m_onClickHandler(args);
        }
    }

    // CRadixToolbarToggleGroup
    IMPLEMENT_DYNAMIC(CRadixToolbarToggleGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbarToggleGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToolbarToggleGroup::CRadixToolbarToggleGroup()
        : m_bSingleSelect(true)
    {
        m_bFocusable = false;
        m_accessibleRole = L"group";
    }

    void CRadixToolbarToggleGroup::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            std::wstring oldValue = m_value;
            m_value = value;
            UpdateItemStates();

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = value;
                m_onValueChangeHandler(args);
            }
        }
    }

    void CRadixToolbarToggleGroup::SetValues(const std::vector<std::wstring>& values)
    {
        m_values = values;
        UpdateItemStates();
    }

    void CRadixToolbarToggleGroup::AddItem(CRadixToolbarToggleItem* pItem)
    {
        if (pItem)
        {
            pItem->SetToggleGroup(this);
            m_items.push_back(pItem);
        }
    }

    void CRadixToolbarToggleGroup::OnItemToggled(CRadixToolbarToggleItem* pItem)
    {
        if (!pItem)
            return;

        if (m_bSingleSelect)
        {
            SetValue(pItem->GetValue());
        }
        else
        {
            std::wstring value = pItem->GetValue();
            auto it = std::find(m_values.begin(), m_values.end(), value);
            if (it != m_values.end())
            {
                m_values.erase(it);
            }
            else
            {
                m_values.push_back(value);
            }
            UpdateItemStates();
        }
    }

    void CRadixToolbarToggleGroup::UpdateItemStates()
    {
        for (auto* pItem : m_items)
        {
            if (m_bSingleSelect)
            {
                pItem->SetOn(pItem->GetValue() == m_value);
            }
            else
            {
                bool isOn = std::find(m_values.begin(), m_values.end(), pItem->GetValue()) != m_values.end();
                pItem->SetOn(isOn);
            }
        }
    }

    void CRadixToolbarToggleGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 아이템들이 직접 렌더링
    }

    D2D1_SIZE_F CRadixToolbarToggleGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float maxHeight = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            totalWidth += size.width;
            maxHeight = max(maxHeight, size.height);
        }

        return D2D1::SizeF(totalWidth, maxHeight);
    }

    void CRadixToolbarToggleGroup::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            pItem->Arrange(D2D1::RectF(x, finalRect.top, x + size.width, finalRect.bottom));
            x += size.width;
        }
    }

    // CRadixToolbarToggleItem
    IMPLEMENT_DYNAMIC(CRadixToolbarToggleItem, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbarToggleItem, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixToolbarToggleItem::CRadixToolbarToggleItem()
        : m_bOn(false)
        , m_pGroup(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixToolbarToggleItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixToolbarToggleItem::SetOn(bool on)
    {
        if (m_bOn != on)
        {
            m_bOn = on;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToolbarToggleItem::CreateDeviceResources()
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

    void CRadixToolbarToggleItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToolbarToggleItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color bgColor;

        if (m_bOn)
        {
            bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.15f);
        }
        else if (m_bHovered)
        {
            bgColor = Colors::Gray::Gray3;
        }
        else
        {
            return;
        }

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, Tokens::Radius::SM, Tokens::Radius::SM);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }
    }

    void CRadixToolbarToggleItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_bOn ?
            m_pTheme->GetPrimaryColor() :
            (m_bEnabled ? m_pTheme->GetTextColor() : m_pTheme->GetSecondaryTextColor());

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

    D2D1_SIZE_F CRadixToolbarToggleItem::MeasureOverride(D2D1_SIZE_F availableSize)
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

    void CRadixToolbarToggleItem::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled && m_pGroup)
        {
            m_pGroup->OnItemToggled(this);
        }
    }

    // CRadixToolbar
    IMPLEMENT_DYNAMIC(CRadixToolbar, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToolbar, CRadixComponent)
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixToolbar::CRadixToolbar()
        : m_orientation(Orientation::Horizontal)
        , m_focusedIndex(-1)
    {
        m_bFocusable = true;
        m_accessibleRole = L"toolbar";
        m_padding = Thickness(Tokens::Space::XS);
    }

    CRadixToolbar::~CRadixToolbar()
    {
    }

    void CRadixToolbar::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixToolbar::AddButton(CRadixToolbarButton* pButton)
    {
        if (pButton)
        {
            m_items.push_back(pButton);
        }
    }

    void CRadixToolbar::AddSeparator(CRadixToolbarSeparator* pSeparator)
    {
        if (pSeparator)
        {
            m_items.push_back(pSeparator);
        }
    }

    void CRadixToolbar::AddLink(CRadixToolbarLink* pLink)
    {
        if (pLink)
        {
            m_items.push_back(pLink);
        }
    }

    void CRadixToolbar::AddToggleGroup(CRadixToolbarToggleGroup* pGroup)
    {
        if (pGroup)
        {
            m_items.push_back(pGroup);
        }
    }

    void CRadixToolbar::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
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

    void CRadixToolbar::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 아이템들이 직접 렌더링
    }

    D2D1_SIZE_F CRadixToolbar::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = m_padding.Left + m_padding.Right;
        float totalHeight = m_padding.Top + m_padding.Bottom;
        float maxCross = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F size = pItem->GetDesiredSize();

            if (m_orientation == Orientation::Horizontal)
            {
                totalWidth += size.width + Tokens::Space::XS;
                maxCross = max(maxCross, size.height);
            }
            else
            {
                totalHeight += size.height + Tokens::Space::XS;
                maxCross = max(maxCross, size.width);
            }
        }

        if (m_orientation == Orientation::Horizontal)
        {
            return D2D1::SizeF(totalWidth, maxCross + m_padding.Top + m_padding.Bottom);
        }
        else
        {
            return D2D1::SizeF(maxCross + m_padding.Left + m_padding.Right, totalHeight);
        }
    }

    void CRadixToolbar::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float pos = (m_orientation == Orientation::Horizontal) ?
            finalRect.left + m_padding.Left :
            finalRect.top + m_padding.Top;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();

            if (m_orientation == Orientation::Horizontal)
            {
                pItem->Arrange(D2D1::RectF(
                    pos,
                    finalRect.top + m_padding.Top,
                    pos + size.width,
                    finalRect.bottom - m_padding.Bottom));
                pos += size.width + Tokens::Space::XS;
            }
            else
            {
                pItem->Arrange(D2D1::RectF(
                    finalRect.left + m_padding.Left,
                    pos,
                    finalRect.right - m_padding.Right,
                    pos + size.height));
                pos += size.height + Tokens::Space::XS;
            }
        }
    }

    void CRadixToolbar::NavigateNext()
    {
        if (m_items.empty())
            return;

        int startIndex = m_focusedIndex;
        do
        {
            m_focusedIndex = (m_focusedIndex + 1) % m_items.size();
        } while (m_focusedIndex != startIndex && !m_items[m_focusedIndex]->IsFocusable());

        if (m_items[m_focusedIndex]->GetSafeHwnd())
        {
            m_items[m_focusedIndex]->SetFocus();
        }
    }

    void CRadixToolbar::NavigatePrev()
    {
        if (m_items.empty())
            return;

        int startIndex = m_focusedIndex;
        do
        {
            m_focusedIndex = m_focusedIndex - 1;
            if (m_focusedIndex < 0)
                m_focusedIndex = static_cast<int>(m_items.size()) - 1;
        } while (m_focusedIndex != startIndex && !m_items[m_focusedIndex]->IsFocusable());

        if (m_items[m_focusedIndex]->GetSafeHwnd())
        {
            m_items[m_focusedIndex]->SetFocus();
        }
    }

    void CRadixToolbar::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        bool isHorizontal = (m_orientation == Orientation::Horizontal);

        switch (nChar)
        {
        case VK_LEFT:
            if (isHorizontal)
                NavigatePrev();
            break;
        case VK_RIGHT:
            if (isHorizontal)
                NavigateNext();
            break;
        case VK_UP:
            if (!isHorizontal)
                NavigatePrev();
            break;
        case VK_DOWN:
            if (!isHorizontal)
                NavigateNext();
            break;
        case VK_HOME:
            m_focusedIndex = -1;
            NavigateNext();
            break;
        case VK_END:
            m_focusedIndex = static_cast<int>(m_items.size());
            NavigatePrev();
            break;
        default:
            CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
            break;
        }
    }

} // namespace Radix
