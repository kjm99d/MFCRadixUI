#include "pch.h"
#include "RadixSwitch.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixSwitch, CRadixToggleable)

    BEGIN_MESSAGE_MAP(CRadixSwitch, CRadixToggleable)
    END_MESSAGE_MAP()

    CRadixSwitch::CRadixSwitch()
    {
        m_accessibleRole = L"switch";
        m_padding = Thickness(Tokens::Space::XS);
    }

    void CRadixSwitch::SetLabel(const std::wstring& label)
    {
        if (m_label != label)
        {
            m_label = label;
            m_accessibleName = label;
            InvalidateVisual();
        }
    }

    float CRadixSwitch::GetTrackWidth() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 32.0f;
        case Size::Large:
            return 48.0f;
        default:
            return 40.0f;
        }
    }

    float CRadixSwitch::GetTrackHeight() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 16.0f;
        case Size::Large:
            return 26.0f;
        default:
            return 22.0f;
        }
    }

    float CRadixSwitch::GetThumbSize() const
    {
        switch (m_size)
        {
        case Size::Small:
            return 12.0f;
        case Size::Large:
            return 22.0f;
        default:
            return 18.0f;
        }
    }

    Color CRadixSwitch::GetTrackColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetSurfaceColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bChecked)
        {
            if (m_bPressed)
                return Colors::Blue::Blue10;
            if (m_bHovered)
                return Colors::Blue::Blue10;
            return m_pTheme->GetAccentColor();
        }
        else
        {
            if (m_bPressed)
                return Colors::Gray::Gray6;
            if (m_bHovered)
                return Colors::Gray::Gray5;
            return Colors::Gray::Gray4;
        }
    }

    Color CRadixSwitch::GetThumbColor() const
    {
        if (!m_bEnabled)
        {
            return Colors::White.WithAlpha(Tokens::Opacity::Disabled);
        }
        return Colors::White;
    }

    HRESULT CRadixSwitch::CreateDeviceResources()
    {
        HRESULT hr = CRadixToggleable::CreateDeviceResources();
        if (SUCCEEDED(hr) && !m_label.empty())
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(m_size),
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pSwitchTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pSwitchTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pSwitchTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixSwitch::DiscardDeviceResources()
    {
        m_pSwitchTextFormat.Reset();
        CRadixToggleable::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixSwitch::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float trackWidth = GetTrackWidth();
        float trackHeight = GetTrackHeight();
        float height = trackHeight + m_padding.Top + m_padding.Bottom;

        if (m_label.empty())
        {
            return D2D1::SizeF(trackWidth + m_padding.Left + m_padding.Right, height);
        }

        if (!m_pSwitchTextFormat)
        {
            CreateDeviceResources();
        }

        if (m_pSwitchTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_label.c_str(),
                static_cast<UINT32>(m_label.length()),
                m_pSwitchTextFormat.Get(),
                10000.0f, 10000.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                float gap = Tokens::Space::SM;
                return D2D1::SizeF(
                    trackWidth + gap + metrics.width + m_padding.Left + m_padding.Right,
                    max(height, metrics.height + m_padding.Top + m_padding.Bottom));
            }
        }

        return D2D1::SizeF(trackWidth, height);
    }

    void CRadixSwitch::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float trackWidth = GetTrackWidth();
        float trackHeight = GetTrackHeight();
        float thumbSize = GetThumbSize();

        // 트랙 위치 (세로 중앙)
        float trackTop = (bounds.top + bounds.bottom - trackHeight) / 2.0f;
        D2D1_RECT_F trackRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            trackTop,
            bounds.left + m_padding.Left + trackWidth,
            trackTop + trackHeight);

        // 트랙 배경
        Color trackColor = GetTrackColor();
        ID2D1SolidColorBrush* pTrackBrush = GetCachedBrush(trackColor);
        if (pTrackBrush)
        {
            float trackRadius = trackHeight / 2.0f;
            D2D1_ROUNDED_RECT roundedTrack = D2D1::RoundedRect(trackRect, trackRadius, trackRadius);
            pRenderTarget->FillRoundedRectangle(roundedTrack, pTrackBrush);
        }

        // Thumb 위치 계산
        float thumbPadding = (trackHeight - thumbSize) / 2.0f;
        float thumbX = m_bChecked
            ? trackRect.right - thumbSize - thumbPadding
            : trackRect.left + thumbPadding;
        float thumbY = trackTop + thumbPadding;

        // Thumb 그리기
        Color thumbColor = GetThumbColor();
        ID2D1SolidColorBrush* pThumbBrush = GetCachedBrush(thumbColor);
        if (pThumbBrush)
        {
            D2D1_ELLIPSE thumbEllipse = D2D1::Ellipse(
                D2D1::Point2F(thumbX + thumbSize / 2.0f, thumbY + thumbSize / 2.0f),
                thumbSize / 2.0f,
                thumbSize / 2.0f);
            pRenderTarget->FillEllipse(thumbEllipse, pThumbBrush);
        }

        // 레이블 텍스트
        if (!m_label.empty() && m_pSwitchTextFormat)
        {
            float gap = Tokens::Space::SM;
            D2D1_RECT_F textRect = D2D1::RectF(
                trackRect.right + gap,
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
                    m_pSwitchTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

} // namespace Radix
