#include "pch.h"
#include "RadixProgress.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixProgress, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixProgress, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixProgress::CRadixProgress()
        : m_value(0.0)
        , m_maxValue(100.0)
        , m_bIndeterminate(false)
        , m_size(Size::Medium)
    {
        m_bFocusable = false;
        m_accessibleRole = L"progressbar";
    }

    void CRadixProgress::SetValue(double value)
    {
        value = max(0.0, min(m_maxValue, value));
        if (m_value != value)
        {
            m_value = value;
            InvalidateVisual();
        }
    }

    void CRadixProgress::SetMaxValue(double value)
    {
        if (value > 0 && m_maxValue != value)
        {
            m_maxValue = value;
            m_value = min(m_value, m_maxValue);
            InvalidateVisual();
        }
    }

    void CRadixProgress::SetIndeterminate(bool indeterminate)
    {
        if (m_bIndeterminate != indeterminate)
        {
            m_bIndeterminate = indeterminate;
            InvalidateVisual();
        }
    }

    void CRadixProgress::SetSize(Size size)
    {
        if (m_size != size)
        {
            m_size = size;
            InvalidateVisual();
        }
    }

    float CRadixProgress::GetTrackHeight() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 4.0f;
        case Size::Large:
            return 12.0f;
        default:
            return 8.0f;
        }
    }

    Color CRadixProgress::GetTrackColor() const
    {
        return Colors::Gray::Gray4;
    }

    Color CRadixProgress::GetIndicatorColor() const
    {
        return m_pTheme->GetAccentColor();
    }

    D2D1_SIZE_F CRadixProgress::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = GetTrackHeight() + m_padding.Top + m_padding.Bottom;
        return D2D1::SizeF(
            availableSize.width > 0 ? availableSize.width : 200.0f,
            height);
    }

    void CRadixProgress::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float trackHeight = GetTrackHeight();
        float trackRadius = trackHeight / 2.0f;

        // 트랙 위치 (세로 중앙)
        float trackTop = (bounds.top + bounds.bottom - trackHeight) / 2.0f;
        D2D1_RECT_F trackRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            trackTop,
            bounds.right - m_padding.Right,
            trackTop + trackHeight);

        // 트랙 배경
        Color trackColor = GetTrackColor();
        ID2D1SolidColorBrush* pTrackBrush = GetCachedBrush(trackColor);
        if (pTrackBrush)
        {
            D2D1_ROUNDED_RECT roundedTrack = D2D1::RoundedRect(trackRect, trackRadius, trackRadius);
            pRenderTarget->FillRoundedRectangle(roundedTrack, pTrackBrush);
        }

        // 인디케이터
        Color indicatorColor = GetIndicatorColor();
        ID2D1SolidColorBrush* pIndicatorBrush = GetCachedBrush(indicatorColor);
        if (pIndicatorBrush)
        {
            if (m_bIndeterminate)
            {
                // 불확정 상태 - 중간에 짧은 바 표시 (애니메이션은 추후 구현)
                float indicatorWidth = (trackRect.right - trackRect.left) * 0.3f;
                float indicatorStart = trackRect.left + (trackRect.right - trackRect.left - indicatorWidth) / 2.0f;

                D2D1_RECT_F indicatorRect = D2D1::RectF(
                    indicatorStart,
                    trackRect.top,
                    indicatorStart + indicatorWidth,
                    trackRect.bottom);

                D2D1_ROUNDED_RECT roundedIndicator = D2D1::RoundedRect(indicatorRect, trackRadius, trackRadius);
                pRenderTarget->FillRoundedRectangle(roundedIndicator, pIndicatorBrush);
            }
            else
            {
                // 확정 상태 - 값에 따른 진행률 표시
                double ratio = (m_maxValue > 0) ? m_value / m_maxValue : 0;
                float indicatorWidth = static_cast<float>((trackRect.right - trackRect.left) * ratio);

                if (indicatorWidth > 0)
                {
                    D2D1_RECT_F indicatorRect = D2D1::RectF(
                        trackRect.left,
                        trackRect.top,
                        trackRect.left + indicatorWidth,
                        trackRect.bottom);

                    D2D1_ROUNDED_RECT roundedIndicator = D2D1::RoundedRect(indicatorRect, trackRadius, trackRadius);
                    pRenderTarget->FillRoundedRectangle(roundedIndicator, pIndicatorBrush);
                }
            }
        }
    }

} // namespace Radix
