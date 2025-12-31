#include "pch.h"
#include "RadixLabel.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixLabel, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixLabel, CRadixComponent)
        ON_WM_LBUTTONDOWN()
    END_MESSAGE_MAP()

    CRadixLabel::CRadixLabel()
        : m_textAlignment(TextAlignment::Left)
        , m_fontSize(Size::Medium)
        , m_fontWeight(Tokens::FontWeight::Medium)
        , m_bUseCustomColor(false)
        , m_hForControl(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"label";
    }

    CRadixLabel::~CRadixLabel()
    {
    }

    void CRadixLabel::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            UpdateTextLayout();
            InvalidateVisual();
        }
    }

    void CRadixLabel::SetTextAlignment(TextAlignment alignment)
    {
        if (m_textAlignment != alignment)
        {
            m_textAlignment = alignment;
            UpdateTextFormat();
            InvalidateVisual();
        }
    }

    void CRadixLabel::SetFontSize(Size size)
    {
        if (m_fontSize != size)
        {
            m_fontSize = size;
            UpdateTextFormat();
            InvalidateVisual();
        }
    }

    void CRadixLabel::SetFontWeight(DWRITE_FONT_WEIGHT weight)
    {
        if (m_fontWeight != weight)
        {
            m_fontWeight = weight;
            UpdateTextFormat();
            InvalidateVisual();
        }
    }

    void CRadixLabel::SetTextColor(const Color& color)
    {
        m_textColor = color;
        m_bUseCustomColor = true;
        InvalidateVisual();
    }

    HRESULT CRadixLabel::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            UpdateTextFormat();
        }
        return hr;
    }

    void CRadixLabel::DiscardDeviceResources()
    {
        m_pLabelTextFormat.Reset();
        m_pTextLayout.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixLabel::UpdateTextFormat()
    {
        m_pLabelTextFormat.Reset();
        m_pTextLayout.Reset();

        float fontSize = m_pTheme->GetFontSize(m_fontSize);

        HRESULT hr = CD2DFactory::GetInstance().CreateTextFormat(
            m_pTheme->GetFontFamily(),
            fontSize,
            m_fontWeight,
            DWRITE_FONT_STYLE_NORMAL,
            m_pLabelTextFormat.GetAddressOf());

        if (SUCCEEDED(hr))
        {
            DWRITE_TEXT_ALIGNMENT textAlign = DWRITE_TEXT_ALIGNMENT_LEADING;
            switch (m_textAlignment)
            {
            case TextAlignment::Center:
                textAlign = DWRITE_TEXT_ALIGNMENT_CENTER;
                break;
            case TextAlignment::Right:
                textAlign = DWRITE_TEXT_ALIGNMENT_TRAILING;
                break;
            }
            m_pLabelTextFormat->SetTextAlignment(textAlign);
            m_pLabelTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
        }

        UpdateTextLayout();
    }

    void CRadixLabel::UpdateTextLayout()
    {
        m_pTextLayout.Reset();

        if (!m_pLabelTextFormat || m_text.empty())
            return;

        D2D1_RECT_F bounds = GetBounds();
        float width = bounds.right - bounds.left - m_padding.Left - m_padding.Right;
        float height = bounds.bottom - bounds.top - m_padding.Top - m_padding.Bottom;

        if (width <= 0) width = 1000.0f;
        if (height <= 0) height = 100.0f;

        CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
            m_text.c_str(),
            static_cast<UINT32>(m_text.length()),
            m_pLabelTextFormat.Get(),
            width,
            height,
            m_pTextLayout.GetAddressOf());
    }

    D2D1_SIZE_F CRadixLabel::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_text.empty())
            return D2D1::SizeF(0, 0);

        if (!m_pLabelTextFormat)
        {
            UpdateTextFormat();
        }

        if (!m_pLabelTextFormat)
            return D2D1::SizeF(0, 0);

        ComPtr<IDWriteTextLayout> pLayout;
        CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
            m_text.c_str(),
            static_cast<UINT32>(m_text.length()),
            m_pLabelTextFormat.Get(),
            availableSize.width > 0 ? availableSize.width : 10000.0f,
            availableSize.height > 0 ? availableSize.height : 10000.0f,
            pLayout.GetAddressOf());

        if (pLayout)
        {
            DWRITE_TEXT_METRICS metrics;
            pLayout->GetMetrics(&metrics);

            return D2D1::SizeF(
                metrics.width + m_padding.Left + m_padding.Right,
                metrics.height + m_padding.Top + m_padding.Bottom);
        }

        return D2D1::SizeF(0, 0);
    }

    void CRadixLabel::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty())
            return;

        if (!m_pTextLayout)
        {
            UpdateTextLayout();
        }

        if (!m_pTextLayout)
            return;

        Color textColor = m_bUseCustomColor ? m_textColor : m_pTheme->GetTextColor();
        if (!m_bEnabled)
        {
            textColor = textColor.WithAlpha(Tokens::Opacity::Disabled);
        }

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
        if (pBrush)
        {
            D2D1_POINT_2F origin = D2D1::Point2F(m_padding.Left, m_padding.Top);
            pRenderTarget->DrawTextLayout(origin, m_pTextLayout.Get(), pBrush);
        }
    }

    void CRadixLabel::OnLButtonDown(UINT nFlags, CPoint point)
    {
        // 연결된 컨트롤이 있으면 포커스 이동
        if (m_hForControl && ::IsWindow(m_hForControl))
        {
            ::SetFocus(m_hForControl);
        }

        CRadixComponent::OnLButtonDown(nFlags, point);
    }

} // namespace Radix
