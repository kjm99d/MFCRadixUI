#include "pch.h"
#include "RadixCollapsible.h"

namespace Radix
{
    // CRadixCollapsibleTrigger
    IMPLEMENT_DYNAMIC(CRadixCollapsibleTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixCollapsibleTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixCollapsibleTrigger::CRadixCollapsibleTrigger()
        : m_bOpen(false)
    {
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixCollapsibleTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixCollapsibleTrigger::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;
            InvalidateVisual();
        }
    }

    HRESULT CRadixCollapsibleTrigger::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(Size::Medium),
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixCollapsibleTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixCollapsibleTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float iconSize = Tokens::IconSize::MD;
        float height = Tokens::Height::MD;

        if (m_text.empty())
        {
            return D2D1::SizeF(iconSize + m_padding.Left + m_padding.Right, height);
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
                float gap = Tokens::Space::SM;
                return D2D1::SizeF(
                    iconSize + gap + metrics.width + m_padding.Left + m_padding.Right,
                    height);
            }
        }

        return D2D1::SizeF(100.0f, height);
    }

    void CRadixCollapsibleTrigger::DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush)
            return;

        float cx = (rect.left + rect.right) / 2.0f;
        float cy = (rect.top + rect.bottom) / 2.0f;
        float size = min(rect.right - rect.left, rect.bottom - rect.top) * 0.4f;

        ComPtr<ID2D1PathGeometry> pPath;
        HRESULT hr = CD2DFactory::GetInstance().CreatePathGeometry(pPath.GetAddressOf());
        if (SUCCEEDED(hr))
        {
            ComPtr<ID2D1GeometrySink> pSink;
            hr = pPath->Open(pSink.GetAddressOf());
            if (SUCCEEDED(hr))
            {
                if (m_bOpen)
                {
                    // 아래 방향 화살표 (V)
                    pSink->BeginFigure(D2D1::Point2F(cx - size, cy - size * 0.5f), D2D1_FIGURE_BEGIN_HOLLOW);
                    pSink->AddLine(D2D1::Point2F(cx, cy + size * 0.5f));
                    pSink->AddLine(D2D1::Point2F(cx + size, cy - size * 0.5f));
                }
                else
                {
                    // 오른쪽 방향 화살표 (>)
                    pSink->BeginFigure(D2D1::Point2F(cx - size * 0.5f, cy - size), D2D1_FIGURE_BEGIN_HOLLOW);
                    pSink->AddLine(D2D1::Point2F(cx + size * 0.5f, cy));
                    pSink->AddLine(D2D1::Point2F(cx - size * 0.5f, cy + size));
                }
                pSink->EndFigure(D2D1_FIGURE_END_OPEN);
                pSink->Close();

                pRenderTarget->DrawGeometry(pPath.Get(), pBrush, 1.5f);
            }
        }
    }

    void CRadixCollapsibleTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float iconSize = Tokens::IconSize::MD;

        // 배경 (호버 효과)
        if (m_bHovered || m_bPressed)
        {
            Color bgColor = m_bPressed ? Colors::Gray::Gray4 : Colors::Gray::Gray3;
            ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
            if (pBgBrush)
            {
                float radius = Tokens::Radius::MD;
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
            }
        }

        // 아이콘 (Chevron)
        float iconTop = (bounds.top + bounds.bottom - iconSize) / 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            iconTop,
            bounds.left + m_padding.Left + iconSize,
            iconTop + iconSize);
        DrawChevron(pRenderTarget, iconRect);

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            float gap = Tokens::Space::SM;
            D2D1_RECT_F textRect = D2D1::RectF(
                iconRect.right + gap,
                bounds.top,
                bounds.right - m_padding.Right,
                bounds.bottom);

            Color textColor = m_pTheme->GetTextColor();
            ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
            if (pTextBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

    void CRadixCollapsibleTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRect rect;
        GetClientRect(&rect);

        if (rect.PtInRect(point) && m_onToggleHandler)
        {
            EventArgs args;
            m_onToggleHandler(args);
        }

        CRadixComponent::OnLButtonUp(nFlags, point);
    }

    // CRadixCollapsibleContent
    IMPLEMENT_DYNAMIC(CRadixCollapsibleContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixCollapsibleContent, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixCollapsibleContent::CRadixCollapsibleContent()
        : m_bOpen(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"region";
        m_padding = Thickness(Tokens::Space::SM);
    }

    void CRadixCollapsibleContent::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;
            ShowWindow(open ? SW_SHOW : SW_HIDE);
            InvalidateVisual();
        }
    }

    D2D1_SIZE_F CRadixCollapsibleContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (!m_bOpen)
            return D2D1::SizeF(0, 0);

        // 콘텐츠 크기 반환 (자식 컴포넌트에 따라)
        return D2D1::SizeF(
            availableSize.width,
            100.0f + m_padding.Top + m_padding.Bottom);
    }

    void CRadixCollapsibleContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bOpen)
            return;

        // 콘텐츠 배경
        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    // CRadixCollapsible
    IMPLEMENT_DYNAMIC(CRadixCollapsible, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixCollapsible, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixCollapsible::CRadixCollapsible()
        : m_bOpen(false)
        , m_bDefaultOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"group";
    }

    void CRadixCollapsible::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (m_pTrigger)
                m_pTrigger->SetOpen(open);
            if (m_pContent)
                m_pContent->SetOpen(open);

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = open;
                m_onOpenChangeHandler(args);
            }

            InvalidateVisual();
        }
    }

    void CRadixCollapsible::SetTrigger(CRadixCollapsibleTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetOpen(m_bOpen);
            m_pTrigger->SetOnToggle([this](EventArgs&) {
                OnTriggerToggle();
            });
        }
    }

    void CRadixCollapsible::SetContent(CRadixCollapsibleContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetOpen(m_bOpen);
        }
    }

    void CRadixCollapsible::OnTriggerToggle()
    {
        if (m_bEnabled)
        {
            SetOpen(!m_bOpen);
        }
    }

    D2D1_SIZE_F CRadixCollapsible::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;
        float maxWidth = 0;

        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            D2D1_SIZE_F triggerSize = m_pTrigger->GetDesiredSize();
            totalHeight += triggerSize.height;
            maxWidth = max(maxWidth, triggerSize.width);
        }

        if (m_pContent && m_bOpen)
        {
            m_pContent->Measure(availableSize);
            D2D1_SIZE_F contentSize = m_pContent->GetDesiredSize();
            totalHeight += contentSize.height;
            maxWidth = max(maxWidth, contentSize.width);
        }

        return D2D1::SizeF(maxWidth, totalHeight);
    }

    void CRadixCollapsible::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;

        if (m_pTrigger)
        {
            D2D1_SIZE_F triggerSize = m_pTrigger->GetDesiredSize();
            D2D1_RECT_F triggerRect = D2D1::RectF(
                finalRect.left, y,
                finalRect.right, y + triggerSize.height);
            m_pTrigger->Arrange(triggerRect);
            y += triggerSize.height;
        }

        if (m_pContent)
        {
            D2D1_SIZE_F contentSize = m_pContent->GetDesiredSize();
            D2D1_RECT_F contentRect = D2D1::RectF(
                finalRect.left, y,
                finalRect.right, y + contentSize.height);
            m_pContent->Arrange(contentRect);
        }
    }

    void CRadixCollapsible::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Collapsible 자체는 렌더링할 것이 없음
        // 개별 Trigger와 Content가 자체 렌더링함
    }

} // namespace Radix
