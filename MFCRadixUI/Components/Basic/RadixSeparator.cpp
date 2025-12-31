#include "pch.h"
#include "RadixSeparator.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixSeparator, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSeparator, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSeparator::CRadixSeparator()
        : m_orientation(Orientation::Horizontal)
        , m_bDecorative(true)
        , m_thickness(1.0f)
        , m_bUseCustomColor(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"separator";
    }

    void CRadixSeparator::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixSeparator::SetDecorative(bool decorative)
    {
        m_bDecorative = decorative;
        // 장식용이 아니면 접근성 역할 유지, 장식용이면 presentation
        m_accessibleRole = decorative ? L"presentation" : L"separator";
    }

    void CRadixSeparator::SetThickness(float thickness)
    {
        if (m_thickness != thickness)
        {
            m_thickness = thickness;
            InvalidateVisual();
        }
    }

    void CRadixSeparator::SetColor(const Color& color)
    {
        m_color = color;
        m_bUseCustomColor = true;
        InvalidateVisual();
    }

    D2D1_SIZE_F CRadixSeparator::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_orientation == Orientation::Horizontal)
        {
            return D2D1::SizeF(availableSize.width, m_thickness);
        }
        else
        {
            return D2D1::SizeF(m_thickness, availableSize.height);
        }
    }

    void CRadixSeparator::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        Color lineColor = m_bUseCustomColor ? m_color : m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(lineColor);

        if (!pBrush)
            return;

        if (m_orientation == Orientation::Horizontal)
        {
            float y = (bounds.top + bounds.bottom) / 2.0f;
            pRenderTarget->DrawLine(
                D2D1::Point2F(bounds.left + m_margin.Left, y),
                D2D1::Point2F(bounds.right - m_margin.Right, y),
                pBrush,
                m_thickness);
        }
        else
        {
            float x = (bounds.left + bounds.right) / 2.0f;
            pRenderTarget->DrawLine(
                D2D1::Point2F(x, bounds.top + m_margin.Top),
                D2D1::Point2F(x, bounds.bottom - m_margin.Bottom),
                pBrush,
                m_thickness);
        }
    }

} // namespace Radix
