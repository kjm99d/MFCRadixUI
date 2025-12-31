#include "pch.h"
#include "RadixCheckbox.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixCheckbox, CRadixControl)

    BEGIN_MESSAGE_MAP(CRadixCheckbox, CRadixControl)
    END_MESSAGE_MAP()

    CRadixCheckbox::CRadixCheckbox()
        : m_checkState(CheckState::Unchecked)
    {
        m_accessibleRole = L"checkbox";
        m_padding = Thickness(Tokens::Space::XS);
    }

    void CRadixCheckbox::SetCheckState(CheckState state)
    {
        if (m_checkState != state)
        {
            CheckState oldState = m_checkState;
            m_checkState = state;

            if (m_onCheckStateChangedHandler)
            {
                ValueChangedEventArgs<CheckState> args;
                args.OldValue = oldState;
                args.NewValue = state;
                m_onCheckStateChangedHandler(args);
            }

            InvalidateVisual();
        }
    }

    void CRadixCheckbox::SetChecked(bool checked)
    {
        SetCheckState(checked ? CheckState::Checked : CheckState::Unchecked);
    }

    void CRadixCheckbox::SetLabel(const std::wstring& label)
    {
        if (m_label != label)
        {
            m_label = label;
            m_accessibleName = label;
            InvalidateVisual();
        }
    }

    void CRadixCheckbox::OnClick()
    {
        // 체크 상태 토글
        switch (m_checkState)
        {
        case CheckState::Unchecked:
        case CheckState::Indeterminate:
            SetCheckState(CheckState::Checked);
            break;
        case CheckState::Checked:
            SetCheckState(CheckState::Unchecked);
            break;
        }

        CRadixControl::OnClick();
    }

    float CRadixCheckbox::GetBoxSize() const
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

    Color CRadixCheckbox::GetBoxBackgroundColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetSurfaceColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_checkState != CheckState::Unchecked)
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
                return Colors::Gray::Gray4;
            if (m_bHovered)
                return Colors::Gray::Gray3;
            return Colors::White;
        }
    }

    Color CRadixCheckbox::GetBoxBorderColor() const
    {
        if (!m_bEnabled)
        {
            return m_pTheme->GetBorderColor().WithAlpha(Tokens::Opacity::Disabled);
        }

        if (m_checkState != CheckState::Unchecked)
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

    HRESULT CRadixCheckbox::CreateDeviceResources()
    {
        HRESULT hr = CRadixControl::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(m_size),
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pCheckboxTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pCheckboxTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pCheckboxTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixCheckbox::DiscardDeviceResources()
    {
        m_pCheckboxTextFormat.Reset();
        CRadixControl::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixCheckbox::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float boxSize = GetBoxSize();
        float height = boxSize + m_padding.Top + m_padding.Bottom;

        if (m_label.empty())
        {
            return D2D1::SizeF(boxSize + m_padding.Left + m_padding.Right, height);
        }

        if (!m_pCheckboxTextFormat)
        {
            CreateDeviceResources();
        }

        if (m_pCheckboxTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_label.c_str(),
                static_cast<UINT32>(m_label.length()),
                m_pCheckboxTextFormat.Get(),
                10000.0f, 10000.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                float gap = Tokens::Space::SM;
                return D2D1::SizeF(
                    boxSize + gap + metrics.width + m_padding.Left + m_padding.Right,
                    max(height, metrics.height + m_padding.Top + m_padding.Bottom));
            }
        }

        return D2D1::SizeF(boxSize, height);
    }

    void CRadixCheckbox::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        // 체크박스는 OnRender에서 박스를 그림
    }

    void CRadixCheckbox::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float boxSize = GetBoxSize();

        // 박스 위치 계산 (세로 중앙)
        float boxTop = (bounds.top + bounds.bottom - boxSize) / 2.0f;
        D2D1_RECT_F boxRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            boxTop,
            bounds.left + m_padding.Left + boxSize,
            boxTop + boxSize);

        // 박스 배경
        Color bgColor = GetBoxBackgroundColor();
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            float radius = Tokens::Radius::SM;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(boxRect, radius, radius);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 박스 테두리
        Color borderColor = GetBoxBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            float radius = Tokens::Radius::SM;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(boxRect, radius, radius);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }

        // 체크마크 또는 인디터미넷 표시
        if (m_checkState == CheckState::Checked)
        {
            DrawCheckmark(pRenderTarget, boxRect);
        }
        else if (m_checkState == CheckState::Indeterminate)
        {
            DrawIndeterminate(pRenderTarget, boxRect);
        }

        // 레이블 텍스트
        if (!m_label.empty() && m_pCheckboxTextFormat)
        {
            float gap = Tokens::Space::SM;
            D2D1_RECT_F textRect = D2D1::RectF(
                boxRect.right + gap,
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
                    m_pCheckboxTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

    void CRadixCheckbox::DrawCheckmark(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& boxRect)
    {
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(Colors::White);
        if (!pBrush)
            return;

        float width = boxRect.right - boxRect.left;
        float height = boxRect.bottom - boxRect.top;
        float cx = (boxRect.left + boxRect.right) / 2.0f;
        float cy = (boxRect.top + boxRect.bottom) / 2.0f;

        // 체크마크 경로
        ComPtr<ID2D1PathGeometry> pPath;
        HRESULT hr = CD2DFactory::GetInstance().CreatePathGeometry(pPath.GetAddressOf());
        if (SUCCEEDED(hr))
        {
            ComPtr<ID2D1GeometrySink> pSink;
            hr = pPath->Open(pSink.GetAddressOf());
            if (SUCCEEDED(hr))
            {
                float scale = width / 16.0f;
                D2D1_POINT_2F start = D2D1::Point2F(cx - 3.5f * scale, cy);
                D2D1_POINT_2F mid = D2D1::Point2F(cx - 1.0f * scale, cy + 2.5f * scale);
                D2D1_POINT_2F end = D2D1::Point2F(cx + 3.5f * scale, cy - 2.5f * scale);

                pSink->BeginFigure(start, D2D1_FIGURE_BEGIN_HOLLOW);
                pSink->AddLine(mid);
                pSink->AddLine(end);
                pSink->EndFigure(D2D1_FIGURE_END_OPEN);
                pSink->Close();

                pRenderTarget->DrawGeometry(pPath.Get(), pBrush, 2.0f * scale);
            }
        }
    }

    void CRadixCheckbox::DrawIndeterminate(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& boxRect)
    {
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(Colors::White);
        if (!pBrush)
            return;

        float width = boxRect.right - boxRect.left;
        float inset = width * 0.25f;

        D2D1_RECT_F lineRect = D2D1::RectF(
            boxRect.left + inset,
            (boxRect.top + boxRect.bottom) / 2.0f - 1.0f,
            boxRect.right - inset,
            (boxRect.top + boxRect.bottom) / 2.0f + 1.0f);

        pRenderTarget->FillRectangle(lineRect, pBrush);
    }

} // namespace Radix
