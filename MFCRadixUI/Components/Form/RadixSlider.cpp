#include "pch.h"
#include "RadixSlider.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixSlider, CRadixControl)

    BEGIN_MESSAGE_MAP(CRadixSlider, CRadixControl)
        ON_WM_LBUTTONDOWN()
        ON_WM_LBUTTONUP()
        ON_WM_MOUSEMOVE()
    END_MESSAGE_MAP()

    CRadixSlider::CRadixSlider()
        : m_step(1.0)
        , m_orientation(Orientation::Horizontal)
        , m_bInverted(false)
        , m_bDragging(false)
    {
        m_accessibleRole = L"slider";
        m_minValue = 0.0;
        m_maxValue = 100.0;
        m_value = 0.0;
        m_padding = Thickness(Tokens::Space::XS);
    }

    void CRadixSlider::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixSlider::SetInverted(bool inverted)
    {
        if (m_bInverted != inverted)
        {
            m_bInverted = inverted;
            InvalidateVisual();
        }
    }

    float CRadixSlider::GetTrackThickness() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 4.0f;
        case Size::Large:
            return 8.0f;
        default:
            return 6.0f;
        }
    }

    float CRadixSlider::GetThumbSize() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 14.0f;
        case Size::Large:
            return 22.0f;
        default:
            return 18.0f;
        }
    }

    D2D1_RECT_F CRadixSlider::GetTrackRect() const
    {
        D2D1_RECT_F bounds = GetBounds();
        float thickness = GetTrackThickness();
        float thumbSize = GetThumbSize();
        float halfThumb = thumbSize / 2.0f;

        if (m_orientation == Orientation::Horizontal)
        {
            float centerY = (bounds.top + bounds.bottom) / 2.0f;
            return D2D1::RectF(
                bounds.left + m_padding.Left + halfThumb,
                centerY - thickness / 2.0f,
                bounds.right - m_padding.Right - halfThumb,
                centerY + thickness / 2.0f);
        }
        else
        {
            float centerX = (bounds.left + bounds.right) / 2.0f;
            return D2D1::RectF(
                centerX - thickness / 2.0f,
                bounds.top + m_padding.Top + halfThumb,
                centerX + thickness / 2.0f,
                bounds.bottom - m_padding.Bottom - halfThumb);
        }
    }

    D2D1_RECT_F CRadixSlider::GetThumbRect() const
    {
        D2D1_RECT_F track = GetTrackRect();
        float thumbSize = GetThumbSize();
        float halfThumb = thumbSize / 2.0f;

        double range = m_maxValue - m_minValue;
        double ratio = (range > 0) ? (m_value - m_minValue) / range : 0;
        if (m_bInverted)
            ratio = 1.0 - ratio;

        if (m_orientation == Orientation::Horizontal)
        {
            float trackLength = track.right - track.left;
            float thumbX = track.left + static_cast<float>(ratio * trackLength);
            float centerY = (track.top + track.bottom) / 2.0f;

            return D2D1::RectF(
                thumbX - halfThumb,
                centerY - halfThumb,
                thumbX + halfThumb,
                centerY + halfThumb);
        }
        else
        {
            float trackLength = track.bottom - track.top;
            float thumbY = track.bottom - static_cast<float>(ratio * trackLength);
            float centerX = (track.left + track.right) / 2.0f;

            return D2D1::RectF(
                centerX - halfThumb,
                thumbY - halfThumb,
                centerX + halfThumb,
                thumbY + halfThumb);
        }
    }

    double CRadixSlider::PointToValue(CPoint point) const
    {
        D2D1_RECT_F track = GetTrackRect();
        double ratio;

        if (m_orientation == Orientation::Horizontal)
        {
            float trackLength = track.right - track.left;
            ratio = (trackLength > 0) ? (point.x - track.left) / trackLength : 0;
        }
        else
        {
            float trackLength = track.bottom - track.top;
            ratio = (trackLength > 0) ? (track.bottom - point.y) / trackLength : 0;
        }

        if (m_bInverted)
            ratio = 1.0 - ratio;

        ratio = max(0.0, min(1.0, ratio));

        double value = m_minValue + ratio * (m_maxValue - m_minValue);

        // 스텝 적용
        if (m_step > 0)
        {
            value = round((value - m_minValue) / m_step) * m_step + m_minValue;
        }

        return max(m_minValue, min(m_maxValue, value));
    }

    void CRadixSlider::UpdateValueFromPoint(CPoint point)
    {
        double newValue = PointToValue(point);
        SetValue(newValue);
    }

    Color CRadixSlider::GetTrackColor() const
    {
        if (!m_bEnabled)
            return Colors::Gray::Gray4.WithAlpha(Tokens::Opacity::Disabled);
        return Colors::Gray::Gray4;
    }

    Color CRadixSlider::GetRangeColor() const
    {
        if (!m_bEnabled)
            return m_pTheme->GetAccentColor().WithAlpha(Tokens::Opacity::Disabled);
        return m_pTheme->GetAccentColor();
    }

    Color CRadixSlider::GetThumbColor() const
    {
        if (!m_bEnabled)
            return Colors::White.WithAlpha(Tokens::Opacity::Disabled);

        if (m_bPressed || m_bDragging)
            return Colors::Gray::Gray2;
        if (m_bHovered)
            return Colors::Gray::Gray1;

        return Colors::White;
    }

    D2D1_SIZE_F CRadixSlider::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float thumbSize = GetThumbSize();

        if (m_orientation == Orientation::Horizontal)
        {
            return D2D1::SizeF(
                availableSize.width > 0 ? availableSize.width : 200.0f,
                thumbSize + m_padding.Top + m_padding.Bottom);
        }
        else
        {
            return D2D1::SizeF(
                thumbSize + m_padding.Left + m_padding.Right,
                availableSize.height > 0 ? availableSize.height : 200.0f);
        }
    }

    void CRadixSlider::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F track = GetTrackRect();
        D2D1_RECT_F thumb = GetThumbRect();
        float trackRadius = GetTrackThickness() / 2.0f;

        // 트랙 배경
        Color trackColor = GetTrackColor();
        ID2D1SolidColorBrush* pTrackBrush = GetCachedBrush(trackColor);
        if (pTrackBrush)
        {
            D2D1_ROUNDED_RECT roundedTrack = D2D1::RoundedRect(track, trackRadius, trackRadius);
            pRenderTarget->FillRoundedRectangle(roundedTrack, pTrackBrush);
        }

        // 범위 (채워진 부분)
        Color rangeColor = GetRangeColor();
        ID2D1SolidColorBrush* pRangeBrush = GetCachedBrush(rangeColor);
        if (pRangeBrush)
        {
            D2D1_RECT_F rangeRect;
            if (m_orientation == Orientation::Horizontal)
            {
                float thumbCenterX = (thumb.left + thumb.right) / 2.0f;
                if (m_bInverted)
                {
                    rangeRect = D2D1::RectF(thumbCenterX, track.top, track.right, track.bottom);
                }
                else
                {
                    rangeRect = D2D1::RectF(track.left, track.top, thumbCenterX, track.bottom);
                }
            }
            else
            {
                float thumbCenterY = (thumb.top + thumb.bottom) / 2.0f;
                if (m_bInverted)
                {
                    rangeRect = D2D1::RectF(track.left, track.top, track.right, thumbCenterY);
                }
                else
                {
                    rangeRect = D2D1::RectF(track.left, thumbCenterY, track.right, track.bottom);
                }
            }

            D2D1_ROUNDED_RECT roundedRange = D2D1::RoundedRect(rangeRect, trackRadius, trackRadius);
            pRenderTarget->FillRoundedRectangle(roundedRange, pRangeBrush);
        }

        // Thumb
        Color thumbColor = GetThumbColor();
        ID2D1SolidColorBrush* pThumbBrush = GetCachedBrush(thumbColor);
        if (pThumbBrush)
        {
            float thumbRadius = GetThumbSize() / 2.0f;
            D2D1_ELLIPSE thumbEllipse = D2D1::Ellipse(
                D2D1::Point2F((thumb.left + thumb.right) / 2.0f, (thumb.top + thumb.bottom) / 2.0f),
                thumbRadius,
                thumbRadius);

            pRenderTarget->FillEllipse(thumbEllipse, pThumbBrush);

            // Thumb 테두리
            Color borderColor = m_bFocused ? m_pTheme->GetAccentColor() : Colors::Gray::Gray6;
            ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
            if (pBorderBrush)
            {
                pRenderTarget->DrawEllipse(thumbEllipse, pBorderBrush, 1.0f);
            }
        }
    }

    void CRadixSlider::OnLButtonDown(UINT nFlags, CPoint point)
    {
        if (m_bEnabled)
        {
            m_bDragging = true;
            SetCapture();
            UpdateValueFromPoint(point);
        }

        CRadixControl::OnLButtonDown(nFlags, point);
    }

    void CRadixSlider::OnLButtonUp(UINT nFlags, CPoint point)
    {
        if (m_bDragging)
        {
            m_bDragging = false;
            ReleaseCapture();
        }

        CRadixControl::OnLButtonUp(nFlags, point);
    }

    void CRadixSlider::OnMouseMove(UINT nFlags, CPoint point)
    {
        if (m_bDragging && m_bEnabled)
        {
            UpdateValueFromPoint(point);
        }

        CRadixComponent::OnMouseMove(nFlags, point);
    }

    void CRadixSlider::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (!m_bEnabled)
        {
            CRadixControl::OnKeyDown(nChar, nRepCnt, nFlags);
            return;
        }

        double delta = m_step > 0 ? m_step : (m_maxValue - m_minValue) / 100.0;

        switch (nChar)
        {
        case VK_LEFT:
        case VK_DOWN:
            SetValue(m_value - delta);
            break;
        case VK_RIGHT:
        case VK_UP:
            SetValue(m_value + delta);
            break;
        case VK_HOME:
            SetValue(m_minValue);
            break;
        case VK_END:
            SetValue(m_maxValue);
            break;
        case VK_PRIOR: // Page Up
            SetValue(m_value + delta * 10);
            break;
        case VK_NEXT: // Page Down
            SetValue(m_value - delta * 10);
            break;
        default:
            CRadixControl::OnKeyDown(nChar, nRepCnt, nFlags);
            return;
        }

        InvalidateVisual();
    }

} // namespace Radix
