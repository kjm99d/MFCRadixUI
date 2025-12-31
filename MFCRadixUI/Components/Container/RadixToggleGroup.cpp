#include "pch.h"
#include "RadixToggleGroup.h"

namespace Radix
{
    // CRadixToggleGroupItem
    IMPLEMENT_DYNAMIC(CRadixToggleGroupItem, CRadixToggleable)

    BEGIN_MESSAGE_MAP(CRadixToggleGroupItem, CRadixToggleable)
    END_MESSAGE_MAP()

    CRadixToggleGroupItem::CRadixToggleGroupItem()
        : m_pGroup(nullptr)
    {
        m_accessibleRole = L"radio";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixToggleGroupItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixToggleGroupItem::OnClick()
    {
        if (m_pGroup)
        {
            m_pGroup->OnItemToggled(this);
        }
        else
        {
            CRadixToggleable::OnClick();
        }
    }

    Color CRadixToggleGroupItem::GetBackgroundColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetSurfaceColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bChecked)
        {
            if (m_bPressed)
                return Colors::Gray::Gray7;
            if (m_bHovered)
                return Colors::Gray::Gray6;
            return Colors::Gray::Gray5;
        }
        else
        {
            if (m_bPressed)
                return Colors::Gray::Gray4;
            if (m_bHovered)
                return Colors::Gray::Gray3;
            return m_pTheme->GetSurfaceColor();
        }
    }

    Color CRadixToggleGroupItem::GetTextColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bChecked)
        {
            return m_pTheme->GetTextColor();
        }

        return m_pTheme->GetTextSecondaryColor();
    }

    HRESULT CRadixToggleGroupItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixToggleable::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(m_size),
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

    void CRadixToggleGroupItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixToggleable::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixToggleGroupItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::MD;

        if (m_text.empty())
        {
            return D2D1::SizeF(height, height);
        }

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
                10000.0f, 10000.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(
                    metrics.width + m_padding.Left + m_padding.Right,
                    height);
            }
        }

        return D2D1::SizeF(height, height);
    }

    void CRadixToggleGroupItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = GetBackgroundColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);

        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    void CRadixToggleGroupItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty())
            return;

        if (!m_pTextFormat)
            return;

        Color textColor = GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F contentRect = GetContentRect();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                contentRect,
                pBrush);
        }
    }

    // CRadixToggleGroup
    IMPLEMENT_DYNAMIC(CRadixToggleGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToggleGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToggleGroup::CRadixToggleGroup()
        : m_type(ToggleGroupType::Single)
        , m_orientation(Orientation::Horizontal)
    {
        m_bFocusable = false;
        m_accessibleRole = L"radiogroup";
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    void CRadixToggleGroup::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    std::wstring CRadixToggleGroup::GetValue() const
    {
        for (auto* pItem : m_items)
        {
            if (pItem->IsChecked())
            {
                return pItem->GetValue();
            }
        }
        return L"";
    }

    void CRadixToggleGroup::SetValue(const std::wstring& value)
    {
        for (auto* pItem : m_items)
        {
            pItem->SetChecked(pItem->GetValue() == value);
        }
        InvalidateVisual();
    }

    std::vector<std::wstring> CRadixToggleGroup::GetValues() const
    {
        std::vector<std::wstring> values;
        for (auto* pItem : m_items)
        {
            if (pItem->IsChecked())
            {
                values.push_back(pItem->GetValue());
            }
        }
        return values;
    }

    void CRadixToggleGroup::SetValues(const std::vector<std::wstring>& values)
    {
        for (auto* pItem : m_items)
        {
            bool shouldCheck = std::find(values.begin(), values.end(), pItem->GetValue()) != values.end();
            pItem->SetChecked(shouldCheck);
        }
        InvalidateVisual();
    }

    void CRadixToggleGroup::AddItem(CRadixToggleGroupItem* pItem)
    {
        if (pItem)
        {
            pItem->SetToggleGroup(this);
            m_items.push_back(pItem);
        }
    }

    void CRadixToggleGroup::RemoveItem(CRadixToggleGroupItem* pItem)
    {
        if (pItem)
        {
            pItem->SetToggleGroup(nullptr);
            m_items.erase(std::remove(m_items.begin(), m_items.end(), pItem), m_items.end());
        }
    }

    void CRadixToggleGroup::OnItemToggled(CRadixToggleGroupItem* pItem)
    {
        if (!pItem)
            return;

        std::wstring oldValue = GetValue();

        if (m_type == ToggleGroupType::Single)
        {
            // 다른 아이템 모두 해제
            for (auto* pOther : m_items)
            {
                if (pOther != pItem)
                {
                    pOther->SetChecked(false);
                }
            }
            pItem->SetChecked(true);
        }
        else // Multiple
        {
            pItem->SetChecked(!pItem->IsChecked());
        }

        std::wstring newValue = GetValue();
        if (oldValue != newValue && m_onValueChangeHandler)
        {
            ValueChangedEventArgs<std::wstring> args;
            args.OldValue = oldValue;
            args.NewValue = newValue;
            m_onValueChangeHandler(args);
        }

        InvalidateVisual();
    }

    D2D1_SIZE_F CRadixToggleGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float totalHeight = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();

            if (m_orientation == Orientation::Horizontal)
            {
                totalWidth += itemSize.width;
                totalHeight = max(totalHeight, itemSize.height);
            }
            else
            {
                totalWidth = max(totalWidth, itemSize.width);
                totalHeight += itemSize.height;
            }
        }

        return D2D1::SizeF(totalWidth, totalHeight);
    }

    void CRadixToggleGroup::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left;
        float y = finalRect.top;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();
            D2D1_RECT_F itemRect;

            if (m_orientation == Orientation::Horizontal)
            {
                itemRect = D2D1::RectF(x, finalRect.top, x + itemSize.width, finalRect.bottom);
                x += itemSize.width;
            }
            else
            {
                itemRect = D2D1::RectF(finalRect.left, y, finalRect.right, y + itemSize.height);
                y += itemSize.height;
            }

            pItem->Arrange(itemRect);
        }
    }

    void CRadixToggleGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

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

        // 아이템 구분선
        if (m_items.size() > 1)
        {
            for (size_t i = 1; i < m_items.size(); i++)
            {
                auto* pItem = m_items[i];
                D2D1_RECT_F itemBounds = pItem->GetBounds();

                if (m_orientation == Orientation::Horizontal)
                {
                    pRenderTarget->DrawLine(
                        D2D1::Point2F(itemBounds.left, bounds.top),
                        D2D1::Point2F(itemBounds.left, bounds.bottom),
                        pBorderBrush, 1.0f);
                }
                else
                {
                    pRenderTarget->DrawLine(
                        D2D1::Point2F(bounds.left, itemBounds.top),
                        D2D1::Point2F(bounds.right, itemBounds.top),
                        pBorderBrush, 1.0f);
                }
            }
        }
    }

} // namespace Radix
