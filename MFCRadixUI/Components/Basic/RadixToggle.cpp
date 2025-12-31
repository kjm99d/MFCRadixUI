#include "pch.h"
#include "RadixToggle.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixToggle, CRadixToggleable)

    BEGIN_MESSAGE_MAP(CRadixToggle, CRadixToggleable)
    END_MESSAGE_MAP()

    CRadixToggle::CRadixToggle()
    {
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    void CRadixToggle::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToggle::CreateDeviceResources()
    {
        HRESULT hr = CRadixToggleable::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(m_size),
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pToggleTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pToggleTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pToggleTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixToggle::DiscardDeviceResources()
    {
        m_pToggleTextFormat.Reset();
        CRadixToggleable::DiscardDeviceResources();
    }

    float CRadixToggle::GetHeight() const
    {
        switch (m_size)
        {
        case Size::Small:
            return Tokens::Height::SM;
        case Size::Large:
            return Tokens::Height::LG;
        default:
            return Tokens::Height::MD;
        }
    }

    Color CRadixToggle::GetBackgroundColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetSurfaceColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_bChecked)
        {
            if (m_bPressed)
                return Colors::Gray::Gray8;
            if (m_bHovered)
                return Colors::Gray::Gray7;
            return Colors::Gray::Gray6;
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

    Color CRadixToggle::GetTextColor() const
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

    D2D1_SIZE_F CRadixToggle::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = GetHeight();

        if (m_text.empty())
        {
            return D2D1::SizeF(height, height);
        }

        // 텍스트 크기 측정
        if (!m_pToggleTextFormat)
        {
            CreateDeviceResources();
        }

        if (m_pToggleTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pToggleTextFormat.Get(),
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

    void CRadixToggle::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = GetBackgroundColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);

        if (pBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds,
                m_cornerRadius.TopLeft,
                m_cornerRadius.TopLeft);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
        }

        // 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        if (m_bChecked)
        {
            borderColor = Colors::Gray::Gray8;
        }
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

    void CRadixToggle::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty())
            return;

        if (!m_pToggleTextFormat)
            return;

        Color textColor = GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F contentRect = GetContentRect();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pToggleTextFormat.Get(),
                contentRect,
                pBrush);
        }
    }

} // namespace Radix
