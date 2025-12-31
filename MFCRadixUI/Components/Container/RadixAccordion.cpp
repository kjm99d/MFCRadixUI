#include "pch.h"
#include "RadixAccordion.h"

namespace Radix
{
    // CRadixAccordionHeader
    IMPLEMENT_DYNAMIC(CRadixAccordionHeader, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccordionHeader, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAccordionHeader::CRadixAccordionHeader()
    {
        m_bFocusable = false;
        m_accessibleRole = L"heading";
    }

    D2D1_SIZE_F CRadixAccordionHeader::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, Tokens::Height::MD);
    }

    void CRadixAccordionHeader::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 헤더 자체는 렌더링할 것이 없음
    }

    // CRadixAccordionTrigger
    IMPLEMENT_DYNAMIC(CRadixAccordionTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccordionTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixAccordionTrigger::CRadixAccordionTrigger()
        : m_bOpen(false)
    {
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixAccordionTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixAccordionTrigger::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;
            InvalidateVisual();
        }
    }

    HRESULT CRadixAccordionTrigger::CreateDeviceResources()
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

    void CRadixAccordionTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAccordionTrigger::DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush)
            return;

        float cx = (rect.left + rect.right) / 2.0f;
        float cy = (rect.top + rect.bottom) / 2.0f;
        float size = min(rect.right - rect.left, rect.bottom - rect.top) * 0.35f;

        ComPtr<ID2D1PathGeometry> pPath;
        HRESULT hr = CD2DFactory::GetInstance().CreatePathGeometry(pPath.GetAddressOf());
        if (SUCCEEDED(hr))
        {
            ComPtr<ID2D1GeometrySink> pSink;
            hr = pPath->Open(pSink.GetAddressOf());
            if (SUCCEEDED(hr))
            {
                // 아래 방향 화살표 (V) - 열림 상태일 때 회전
                if (m_bOpen)
                {
                    pSink->BeginFigure(D2D1::Point2F(cx - size, cy + size * 0.3f), D2D1_FIGURE_BEGIN_HOLLOW);
                    pSink->AddLine(D2D1::Point2F(cx, cy - size * 0.3f));
                    pSink->AddLine(D2D1::Point2F(cx + size, cy + size * 0.3f));
                }
                else
                {
                    pSink->BeginFigure(D2D1::Point2F(cx - size, cy - size * 0.3f), D2D1_FIGURE_BEGIN_HOLLOW);
                    pSink->AddLine(D2D1::Point2F(cx, cy + size * 0.3f));
                    pSink->AddLine(D2D1::Point2F(cx + size, cy - size * 0.3f));
                }
                pSink->EndFigure(D2D1_FIGURE_END_OPEN);
                pSink->Close();

                pRenderTarget->DrawGeometry(pPath.Get(), pBrush, 1.5f);
            }
        }
    }

    D2D1_SIZE_F CRadixAccordionTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, Tokens::Height::LG);
    }

    void CRadixAccordionTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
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
                pRenderTarget->FillRectangle(bounds, pBgBrush);
            }
        }

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                bounds.top,
                bounds.right - m_padding.Right - iconSize - Tokens::Space::SM,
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

        // 아이콘 (Chevron) - 오른쪽
        float iconTop = (bounds.top + bounds.bottom - iconSize) / 2.0f;
        D2D1_RECT_F iconRect = D2D1::RectF(
            bounds.right - m_padding.Right - iconSize,
            iconTop,
            bounds.right - m_padding.Right,
            iconTop + iconSize);
        DrawChevron(pRenderTarget, iconRect);

        // 하단 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            pRenderTarget->DrawLine(
                D2D1::Point2F(bounds.left, bounds.bottom),
                D2D1::Point2F(bounds.right, bounds.bottom),
                pBorderBrush, 1.0f);
        }
    }

    void CRadixAccordionTrigger::OnLButtonUp(UINT nFlags, CPoint point)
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

    // CRadixAccordionContent
    IMPLEMENT_DYNAMIC(CRadixAccordionContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccordionContent, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAccordionContent::CRadixAccordionContent()
        : m_bOpen(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"region";
        m_padding = Thickness(Tokens::Space::MD);
    }

    void CRadixAccordionContent::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;
            ShowWindow(open ? SW_SHOW : SW_HIDE);
            InvalidateVisual();
        }
    }

    D2D1_SIZE_F CRadixAccordionContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (!m_bOpen)
            return D2D1::SizeF(0, 0);

        return D2D1::SizeF(
            availableSize.width,
            80.0f + m_padding.Top + m_padding.Bottom);
    }

    void CRadixAccordionContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bOpen)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = m_pTheme->GetSurfaceColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    // CRadixAccordionItem
    IMPLEMENT_DYNAMIC(CRadixAccordionItem, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccordionItem, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAccordionItem::CRadixAccordionItem()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
        , m_pAccordion(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"listitem";
    }

    void CRadixAccordionItem::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;

            if (m_pTrigger)
                m_pTrigger->SetOpen(open);
            if (m_pContent)
                m_pContent->SetOpen(open);

            InvalidateVisual();
        }
    }

    void CRadixAccordionItem::SetTrigger(CRadixAccordionTrigger* pTrigger)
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

    void CRadixAccordionItem::SetContent(CRadixAccordionContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetOpen(m_bOpen);
        }
    }

    void CRadixAccordionItem::OnTriggerToggle()
    {
        if (m_pAccordion)
        {
            m_pAccordion->OnItemToggled(this);
        }
        else
        {
            SetOpen(!m_bOpen);
        }
    }

    D2D1_SIZE_F CRadixAccordionItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;

        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            totalHeight += m_pTrigger->GetDesiredSize().height;
        }

        if (m_pContent && m_bOpen)
        {
            m_pContent->Measure(availableSize);
            totalHeight += m_pContent->GetDesiredSize().height;
        }

        return D2D1::SizeF(availableSize.width, totalHeight);
    }

    void CRadixAccordionItem::ArrangeOverride(D2D1_RECT_F finalRect)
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

    void CRadixAccordionItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // AccordionItem 자체는 렌더링할 것이 없음
    }

    // CRadixAccordion
    IMPLEMENT_DYNAMIC(CRadixAccordion, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAccordion, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAccordion::CRadixAccordion()
        : m_type(AccordionType::Single)
        , m_bCollapsible(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"list";
    }

    std::wstring CRadixAccordion::GetValue() const
    {
        for (auto* pItem : m_items)
        {
            if (pItem->IsOpen())
            {
                return pItem->GetValue();
            }
        }
        return L"";
    }

    void CRadixAccordion::SetValue(const std::wstring& value)
    {
        for (auto* pItem : m_items)
        {
            pItem->SetOpen(pItem->GetValue() == value);
        }
        InvalidateVisual();
    }

    std::vector<std::wstring> CRadixAccordion::GetValues() const
    {
        std::vector<std::wstring> values;
        for (auto* pItem : m_items)
        {
            if (pItem->IsOpen())
            {
                values.push_back(pItem->GetValue());
            }
        }
        return values;
    }

    void CRadixAccordion::SetValues(const std::vector<std::wstring>& values)
    {
        for (auto* pItem : m_items)
        {
            bool shouldOpen = std::find(values.begin(), values.end(), pItem->GetValue()) != values.end();
            pItem->SetOpen(shouldOpen);
        }
        InvalidateVisual();
    }

    void CRadixAccordion::AddItem(CRadixAccordionItem* pItem)
    {
        if (pItem)
        {
            pItem->SetAccordion(this);
            m_items.push_back(pItem);
        }
    }

    void CRadixAccordion::RemoveItem(CRadixAccordionItem* pItem)
    {
        if (pItem)
        {
            pItem->SetAccordion(nullptr);
            m_items.erase(std::remove(m_items.begin(), m_items.end(), pItem), m_items.end());
        }
    }

    void CRadixAccordion::OnItemToggled(CRadixAccordionItem* pItem)
    {
        if (!pItem)
            return;

        std::wstring oldValue = GetValue();
        bool newOpen = !pItem->IsOpen();

        if (m_type == AccordionType::Single)
        {
            if (newOpen)
            {
                // 다른 모든 아이템 닫기
                for (auto* pOther : m_items)
                {
                    if (pOther != pItem)
                    {
                        pOther->SetOpen(false);
                    }
                }
                pItem->SetOpen(true);
            }
            else if (m_bCollapsible)
            {
                // 모두 닫기 허용
                pItem->SetOpen(false);
            }
            // m_bCollapsible이 false면 닫지 않음
        }
        else // Multiple
        {
            pItem->SetOpen(newOpen);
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

    D2D1_SIZE_F CRadixAccordion::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;
        float maxWidth = availableSize.width;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();
            totalHeight += itemSize.height;
        }

        return D2D1::SizeF(maxWidth, totalHeight);
    }

    void CRadixAccordion::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F itemSize = pItem->GetDesiredSize();
            D2D1_RECT_F itemRect = D2D1::RectF(
                finalRect.left, y,
                finalRect.right, y + itemSize.height);
            pItem->Arrange(itemRect);
            y += itemSize.height;
        }
    }

    void CRadixAccordion::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            float radius = Tokens::Radius::MD;
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(bounds, radius, radius);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

} // namespace Radix
