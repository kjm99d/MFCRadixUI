#include "pch.h"
#include "RadixTabs.h"

namespace Radix
{
    // CRadixTabTrigger
    IMPLEMENT_DYNAMIC(CRadixTabTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTabTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixTabTrigger::CRadixTabTrigger()
        : m_bActive(false)
        , m_pTabs(nullptr)
    {
        m_accessibleRole = L"tab";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
    }

    void CRadixTabTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixTabTrigger::SetActive(bool active)
    {
        if (m_bActive != active)
        {
            m_bActive = active;
            InvalidateVisual();
        }
    }

    HRESULT CRadixTabTrigger::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(Size::Medium),
                m_bActive ? Tokens::FontWeight::SemiBold : Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixTabTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixTabTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_text.empty())
        {
            return D2D1::SizeF(60.0f, Tokens::Height::MD);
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
                return D2D1::SizeF(
                    metrics.width + m_padding.Left + m_padding.Right,
                    Tokens::Height::MD);
            }
        }

        return D2D1::SizeF(60.0f, Tokens::Height::MD);
    }

    void CRadixTabTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        if (m_bActive || m_bHovered || m_bPressed)
        {
            Color bgColor;
            if (m_bActive)
                bgColor = m_pTheme->GetBackgroundColor();
            else if (m_bPressed)
                bgColor = Colors::Gray::Gray4;
            else
                bgColor = Colors::Gray::Gray3;

            ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
            if (pBgBrush)
            {
                pRenderTarget->FillRectangle(bounds, pBgBrush);
            }
        }

        // 활성 탭 하단 인디케이터
        if (m_bActive)
        {
            Color accentColor = m_pTheme->GetAccentColor();
            ID2D1SolidColorBrush* pAccentBrush = GetCachedBrush(accentColor);
            if (pAccentBrush)
            {
                D2D1_RECT_F indicatorRect = D2D1::RectF(
                    bounds.left, bounds.bottom - 2.0f,
                    bounds.right, bounds.bottom);
                pRenderTarget->FillRectangle(indicatorRect, pAccentBrush);
            }
        }

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            Color textColor = m_bActive
                ? m_pTheme->GetTextColor()
                : m_pTheme->GetTextSecondaryColor();

            ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
            if (pTextBrush)
            {
                D2D1_RECT_F textRect = GetContentRect();
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pTextBrush);
            }
        }
    }

    void CRadixTabTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRect rect;
        GetClientRect(&rect);

        if (rect.PtInRect(point) && m_pTabs && !m_bActive)
        {
            m_pTabs->OnTriggerActivated(m_value);
        }

        CRadixComponent::OnLButtonUp(nFlags, point);
    }

    // CRadixTabContent
    IMPLEMENT_DYNAMIC(CRadixTabContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTabContent, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixTabContent::CRadixTabContent()
        : m_bActive(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"tabpanel";
        m_padding = Thickness(Tokens::Space::MD);
    }

    void CRadixTabContent::SetActive(bool active)
    {
        if (m_bActive != active)
        {
            m_bActive = active;
            ShowWindow(active ? SW_SHOW : SW_HIDE);
            InvalidateVisual();
        }
    }

    D2D1_SIZE_F CRadixTabContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (!m_bActive)
            return D2D1::SizeF(0, 0);

        return D2D1::SizeF(
            availableSize.width,
            150.0f + m_padding.Top + m_padding.Bottom);
    }

    void CRadixTabContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bActive)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color bgColor = m_pTheme->GetBackgroundColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    // CRadixTabList
    IMPLEMENT_DYNAMIC(CRadixTabList, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTabList, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixTabList::CRadixTabList()
    {
        m_bFocusable = false;
        m_accessibleRole = L"tablist";
    }

    void CRadixTabList::AddTrigger(CRadixTabTrigger* pTrigger)
    {
        if (pTrigger)
        {
            m_triggers.push_back(pTrigger);
        }
    }

    void CRadixTabList::RemoveTrigger(CRadixTabTrigger* pTrigger)
    {
        m_triggers.erase(
            std::remove(m_triggers.begin(), m_triggers.end(), pTrigger),
            m_triggers.end());
    }

    CRadixTabTrigger* CRadixTabList::GetTrigger(size_t index) const
    {
        if (index < m_triggers.size())
        {
            return m_triggers[index];
        }
        return nullptr;
    }

    D2D1_SIZE_F CRadixTabList::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalWidth = 0;
        float maxHeight = 0;

        for (auto* pTrigger : m_triggers)
        {
            pTrigger->Measure(availableSize);
            D2D1_SIZE_F triggerSize = pTrigger->GetDesiredSize();
            totalWidth += triggerSize.width;
            maxHeight = max(maxHeight, triggerSize.height);
        }

        return D2D1::SizeF(totalWidth, maxHeight);
    }

    void CRadixTabList::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float x = finalRect.left;

        for (auto* pTrigger : m_triggers)
        {
            D2D1_SIZE_F triggerSize = pTrigger->GetDesiredSize();
            D2D1_RECT_F triggerRect = D2D1::RectF(
                x, finalRect.top,
                x + triggerSize.width, finalRect.bottom);
            pTrigger->Arrange(triggerRect);
            x += triggerSize.width;
        }
    }

    void CRadixTabList::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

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

    // CRadixTabs
    IMPLEMENT_DYNAMIC(CRadixTabs, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixTabs, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixTabs::CRadixTabs()
        : m_orientation(Orientation::Horizontal)
        , m_pTabList(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"tabs";
    }

    void CRadixTabs::SetValue(const std::wstring& value)
    {
        if (m_activeValue != value)
        {
            std::wstring oldValue = m_activeValue;
            m_activeValue = value;

            UpdateActiveStates();

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = value;
                m_onValueChangeHandler(args);
            }

            InvalidateVisual();
        }
    }

    void CRadixTabs::SetOrientation(Orientation orientation)
    {
        if (m_orientation != orientation)
        {
            m_orientation = orientation;
            InvalidateVisual();
        }
    }

    void CRadixTabs::SetTabList(CRadixTabList* pList)
    {
        m_pTabList = pList;
        if (m_pTabList)
        {
            for (size_t i = 0; i < m_pTabList->GetTriggerCount(); i++)
            {
                auto* pTrigger = m_pTabList->GetTrigger(i);
                if (pTrigger)
                {
                    pTrigger->SetTabs(this);
                }
            }
        }
        UpdateActiveStates();
    }

    void CRadixTabs::AddContent(CRadixTabContent* pContent)
    {
        if (pContent)
        {
            m_contents.push_back(pContent);
            pContent->SetActive(pContent->GetValue() == m_activeValue);
        }
    }

    void CRadixTabs::OnTriggerActivated(const std::wstring& value)
    {
        SetValue(value);
    }

    void CRadixTabs::UpdateActiveStates()
    {
        if (m_pTabList)
        {
            for (size_t i = 0; i < m_pTabList->GetTriggerCount(); i++)
            {
                auto* pTrigger = m_pTabList->GetTrigger(i);
                if (pTrigger)
                {
                    pTrigger->SetActive(pTrigger->GetValue() == m_activeValue);
                }
            }
        }

        for (auto* pContent : m_contents)
        {
            pContent->SetActive(pContent->GetValue() == m_activeValue);
        }
    }

    D2D1_SIZE_F CRadixTabs::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;
        float maxWidth = 0;

        if (m_pTabList)
        {
            m_pTabList->Measure(availableSize);
            D2D1_SIZE_F listSize = m_pTabList->GetDesiredSize();
            totalHeight += listSize.height;
            maxWidth = max(maxWidth, listSize.width);
        }

        for (auto* pContent : m_contents)
        {
            if (pContent->GetValue() == m_activeValue)
            {
                pContent->Measure(availableSize);
                D2D1_SIZE_F contentSize = pContent->GetDesiredSize();
                totalHeight += contentSize.height;
                maxWidth = max(maxWidth, contentSize.width);
                break;
            }
        }

        return D2D1::SizeF(maxWidth, totalHeight);
    }

    void CRadixTabs::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;

        if (m_pTabList)
        {
            D2D1_SIZE_F listSize = m_pTabList->GetDesiredSize();
            D2D1_RECT_F listRect = D2D1::RectF(
                finalRect.left, y,
                finalRect.right, y + listSize.height);
            m_pTabList->Arrange(listRect);
            y += listSize.height;
        }

        for (auto* pContent : m_contents)
        {
            D2D1_RECT_F contentRect = D2D1::RectF(
                finalRect.left, y,
                finalRect.right, finalRect.bottom);
            pContent->Arrange(contentRect);
        }
    }

    void CRadixTabs::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Tabs 자체는 렌더링할 것이 없음
    }

} // namespace Radix
