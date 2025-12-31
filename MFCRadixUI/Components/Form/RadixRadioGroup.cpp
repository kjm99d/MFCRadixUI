#include "pch.h"
#include "RadixRadioGroup.h"

namespace Radix
{
    // CRadixRadioItem
    IMPLEMENT_DYNAMIC(CRadixRadioItem, CRadixControl)

    BEGIN_MESSAGE_MAP(CRadixRadioItem, CRadixControl)
    END_MESSAGE_MAP()

    CRadixRadioItem::CRadixRadioItem()
        : m_bSelected(false)
        , m_pGroup(nullptr)
    {
        m_accessibleRole = L"radio";
        m_padding = Thickness(Tokens::Space::XS);
    }

    void CRadixRadioItem::SetLabel(const std::wstring& label)
    {
        if (m_label != label)
        {
            m_label = label;
            m_accessibleName = label;
            InvalidateVisual();
        }
    }

    void CRadixRadioItem::SetSelected(bool selected)
    {
        if (m_bSelected != selected)
        {
            m_bSelected = selected;
            InvalidateVisual();
        }
    }

    float CRadixRadioItem::GetCircleSize() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 14.0f;
        case Size::Large:
            return 20.0f;
        default:
            return 16.0f;
        }
    }

    Color CRadixRadioItem::GetCircleBackgroundColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetSurfaceColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bPressed)
            return Colors::Gray::Gray4;
        if (m_bHovered)
            return Colors::Gray::Gray3;
        return Colors::White;
    }

    Color CRadixRadioItem::GetCircleBorderColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetBorderColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bSelected)
        {
            return m_pTheme->GetAccentColor();
        }

        if (m_bFocused)
        {
            return m_pTheme->GetAccentColor();
        }

        if (m_bHovered)
        {
            return Colors::Gray::Gray8;
        }

        return m_pTheme->GetBorderColor();
    }

    HRESULT CRadixRadioItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixControl::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(m_size),
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pRadioTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pRadioTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pRadioTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixRadioItem::DiscardDeviceResources()
    {
        m_pRadioTextFormat.Reset();
        CRadixControl::DiscardDeviceResources();
    }

    void CRadixRadioItem::OnClick()
    {
        if (m_pGroup && !m_bSelected)
        {
            m_pGroup->OnItemSelected(this);
        }

        CRadixControl::OnClick();
    }

    D2D1_SIZE_F CRadixRadioItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float circleSize = GetCircleSize();
        float height = circleSize + m_padding.Top + m_padding.Bottom;

        if (m_label.empty())
        {
            return D2D1::SizeF(circleSize + m_padding.Left + m_padding.Right, height);
        }

        if (!m_pRadioTextFormat)
        {
            CreateDeviceResources();
        }

        if (m_pRadioTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_label.c_str(),
                static_cast<UINT32>(m_label.length()),
                m_pRadioTextFormat.Get(),
                10000.0f, 10000.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                float gap = Tokens::Space::SM;
                return D2D1::SizeF(
                    circleSize + gap + metrics.width + m_padding.Left + m_padding.Right,
                    max(height, metrics.height + m_padding.Top + m_padding.Bottom));
            }
        }

        return D2D1::SizeF(circleSize, height);
    }

    void CRadixRadioItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float circleSize = GetCircleSize();
        float circleRadius = circleSize / 2.0f;

        // 원 위치 (세로 중앙)
        float circleTop = (bounds.top + bounds.bottom - circleSize) / 2.0f;
        float circleCenterX = bounds.left + m_padding.Left + circleRadius;
        float circleCenterY = circleTop + circleRadius;

        // 원 배경
        Color bgColor = GetCircleBackgroundColor();
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ELLIPSE circle = D2D1::Ellipse(
                D2D1::Point2F(circleCenterX, circleCenterY),
                circleRadius, circleRadius);
            pRenderTarget->FillEllipse(circle, pBgBrush);
        }

        // 원 테두리
        Color borderColor = GetCircleBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ELLIPSE circle = D2D1::Ellipse(
                D2D1::Point2F(circleCenterX, circleCenterY),
                circleRadius, circleRadius);
            pRenderTarget->DrawEllipse(circle, pBorderBrush, 1.0f);
        }

        // 선택됨 표시 (내부 원)
        if (m_bSelected)
        {
            Color accentColor = m_bEnabled ? m_pTheme->GetAccentColor()
                                           : m_pTheme->GetAccentColor().WithAlpha(Tokens::Opacity::Disabled);
            ID2D1SolidColorBrush* pAccentBrush = GetCachedBrush(accentColor);
            if (pAccentBrush)
            {
                float innerRadius = circleRadius * 0.5f;
                D2D1_ELLIPSE innerCircle = D2D1::Ellipse(
                    D2D1::Point2F(circleCenterX, circleCenterY),
                    innerRadius, innerRadius);
                pRenderTarget->FillEllipse(innerCircle, pAccentBrush);
            }
        }

        // 레이블 텍스트
        if (!m_label.empty() && m_pRadioTextFormat)
        {
            float gap = Tokens::Space::SM;
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left + circleSize + gap,
                bounds.top,
                bounds.right - m_padding.Right,
                bounds.bottom);

            Color textColor = m_bEnabled ? m_pTheme->GetTextColor()
                                         : m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);
            ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
            if (pTextBrush)
            {
                pRenderTarget->DrawText(
                    m_label.c_str(),
                    static_cast<UINT32>(m_label.length()),
                    m_pRadioTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

    // CRadixRadioGroup
    IMPLEMENT_DYNAMIC(CRadixRadioGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixRadioGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixRadioGroup::CRadixRadioGroup()
        : m_orientation(Orientation::Vertical)
    {
        m_bFocusable = false;
        m_accessibleRole = L"radiogroup";
    }

    CRadixRadioGroup::~CRadixRadioGroup()
    {
        // 아이템들의 그룹 참조 해제
        for (auto* pItem : m_items)
        {
            pItem->SetRadioGroup(nullptr);
        }
    }

    void CRadixRadioGroup::SetValue(const std::wstring& value)
    {
        if (m_selectedValue != value)
        {
            std::wstring oldValue = m_selectedValue;
            m_selectedValue = value;

            // 아이템들의 선택 상태 업데이트
            for (auto* pItem : m_items)
            {
                pItem->SetSelected(pItem->GetValue() == value);
            }

            if (m_onValueChangedHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = value;
                m_onValueChangedHandler(args);
            }

            InvalidateVisual();
        }
    }

    void CRadixRadioGroup::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixRadioGroup::AddItem(CRadixRadioItem* pItem)
    {
        if (pItem)
        {
            pItem->SetRadioGroup(this);
            m_items.push_back(pItem);

            if (!m_selectedValue.empty() && pItem->GetValue() == m_selectedValue)
            {
                pItem->SetSelected(true);
            }
        }
    }

    void CRadixRadioGroup::RemoveItem(CRadixRadioItem* pItem)
    {
        if (pItem)
        {
            pItem->SetRadioGroup(nullptr);
            m_items.erase(std::remove(m_items.begin(), m_items.end(), pItem), m_items.end());
        }
    }

    CRadixRadioItem* CRadixRadioGroup::GetItem(size_t index) const
    {
        if (index < m_items.size())
        {
            return m_items[index];
        }
        return nullptr;
    }

    void CRadixRadioGroup::OnItemSelected(CRadixRadioItem* pItem)
    {
        if (pItem)
        {
            SetValue(pItem->GetValue());
        }
    }

    D2D1_SIZE_F CRadixRadioGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float totalHeight = 0;
        float gap = Tokens::Space::SM;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();
            pItem->Measure(availableSize);
            itemSize = pItem->GetDesiredSize();

            if (m_orientation == Orientation::Vertical)
            {
                totalWidth = max(totalWidth, itemSize.width);
                totalHeight += itemSize.height + gap;
            }
            else
            {
                totalWidth += itemSize.width + gap;
                totalHeight = max(totalHeight, itemSize.height);
            }
        }

        if (!m_items.empty())
        {
            if (m_orientation == Orientation::Vertical)
                totalHeight -= gap;
            else
                totalWidth -= gap;
        }

        return D2D1::SizeF(totalWidth, totalHeight);
    }

    void CRadixRadioGroup::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left;
        float y = finalRect.top;
        float gap = Tokens::Space::SM;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();

            D2D1_RECT_F itemRect;
            if (m_orientation == Orientation::Vertical)
            {
                itemRect = D2D1::RectF(x, y, finalRect.right, y + itemSize.height);
                y += itemSize.height + gap;
            }
            else
            {
                itemRect = D2D1::RectF(x, y, x + itemSize.width, y + itemSize.height);
                x += itemSize.width + gap;
            }

            pItem->Arrange(itemRect);
        }
    }

    void CRadixRadioGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 라디오 그룹 자체는 렌더링할 것이 없음
        // 개별 아이템들이 자체 렌더링함
    }

} // namespace Radix
