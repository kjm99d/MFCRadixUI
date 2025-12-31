#include "pch.h"
#include "RadixMenuBase.h"

namespace Radix
{
    // CRadixMenuItemBase
    IMPLEMENT_DYNAMIC(CRadixMenuItemBase, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenuItemBase, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixMenuItemBase::CRadixMenuItemBase()
        : m_itemType(MenuItemType::Item)
        , m_itemBounds(D2D1::RectF(0, 0, 0, 0))
    {
        m_bFocusable = true;
    }

    // CRadixMenuItem
    IMPLEMENT_DYNAMIC(CRadixMenuItem, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuItem, CRadixMenuItemBase)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixMenuItem::CRadixMenuItem()
        : m_pMenuContent(nullptr)
    {
        m_itemType = MenuItemType::Item;
        m_accessibleRole = L"menuitem";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixMenuItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixMenuItem::SetShortcut(const std::wstring& shortcut)
    {
        if (m_shortcut != shortcut)
        {
            m_shortcut = shortcut;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenuItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixMenuItemBase::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixMenuItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixMenuItemBase::DiscardDeviceResources();
    }

    void CRadixMenuItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bEnabled)
            return;

        if (m_bHovered || m_bFocused)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                pRenderTarget->FillRectangle(bounds, pBrush);
            }
        }
    }

    void CRadixMenuItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        D2D1_RECT_F textRect = D2D1::RectF(
            bounds.left + m_padding.Left + 24,  // 체크마크 공간
            bounds.top,
            bounds.right - m_padding.Right,
            bounds.bottom);

        Color textColor = m_bEnabled ?
            m_pTheme->GetTextColor() :
            m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                textRect,
                pBrush);

            // 단축키 표시
            if (!m_shortcut.empty())
            {
                Color shortcutColor = m_pTheme->GetTextSecondaryColor();
                if (!m_bEnabled)
                    shortcutColor = shortcutColor.WithAlpha(Tokens::Opacity::Disabled);

                ID2D1SolidColorBrush* pShortcutBrush = GetCachedBrush(shortcutColor);
                if (pShortcutBrush)
                {
                    m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                    pRenderTarget->DrawText(
                        m_shortcut.c_str(),
                        static_cast<UINT32>(m_shortcut.length()),
                        m_pTextFormat.Get(),
                        textRect,
                        pShortcutBrush);
                    m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                }
            }
        }
    }

    D2D1_SIZE_F CRadixMenuItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = 150;

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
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
                width = metrics.width + m_padding.Left + m_padding.Right + 24 + 60;  // 체크공간 + 단축키공간
            }
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixMenuItem::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixMenuItemBase::OnLButtonUp(nFlags, point);

        if (m_bEnabled)
        {
            if (m_onSelectHandler)
            {
                EventArgs args;
                m_onSelectHandler(args);
            }

            if (m_pMenuContent)
            {
                m_pMenuContent->CloseMenu();
            }
        }
    }

    // CRadixMenuCheckboxItem
    IMPLEMENT_DYNAMIC(CRadixMenuCheckboxItem, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuCheckboxItem, CRadixMenuItemBase)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixMenuCheckboxItem::CRadixMenuCheckboxItem()
        : m_bChecked(false)
        , m_pMenuContent(nullptr)
    {
        m_itemType = MenuItemType::CheckboxItem;
        m_accessibleRole = L"menuitemcheckbox";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixMenuCheckboxItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixMenuCheckboxItem::SetChecked(bool checked)
    {
        if (m_bChecked != checked)
        {
            m_bChecked = checked;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenuCheckboxItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixMenuItemBase::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixMenuCheckboxItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixMenuItemBase::DiscardDeviceResources();
    }

    void CRadixMenuCheckboxItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bEnabled)
            return;

        if (m_bHovered || m_bFocused)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                pRenderTarget->FillRectangle(bounds, pBrush);
            }
        }
    }

    void CRadixMenuCheckboxItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 체크마크
        if (m_bChecked)
        {
            D2D1_RECT_F checkRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                bounds.top,
                bounds.left + m_padding.Left + 20,
                bounds.bottom);
            DrawCheckmark(pRenderTarget, checkRect);
        }

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left + 24,
                bounds.top,
                bounds.right - m_padding.Right,
                bounds.bottom);

            Color textColor = m_bEnabled ?
                m_pTheme->GetTextColor() :
                m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pBrush);
            }
        }
    }

    void CRadixMenuCheckboxItem::DrawCheckmark(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color checkColor = m_pTheme->GetPrimaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(checkColor);
        if (!pBrush) return;

        float cx = (rect.left + rect.right) / 2;
        float cy = (rect.top + rect.bottom) / 2;

        pRenderTarget->DrawLine(
            D2D1::Point2F(cx - 4, cy),
            D2D1::Point2F(cx - 1, cy + 3),
            pBrush, 2.0f);
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx - 1, cy + 3),
            D2D1::Point2F(cx + 5, cy - 3),
            pBrush, 2.0f);
    }

    D2D1_SIZE_F CRadixMenuCheckboxItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = 150;

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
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
                width = metrics.width + m_padding.Left + m_padding.Right + 24;
            }
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixMenuCheckboxItem::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixMenuItemBase::OnLButtonUp(nFlags, point);

        if (m_bEnabled)
        {
            bool oldValue = m_bChecked;
            m_bChecked = !m_bChecked;

            if (m_onCheckedChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = m_bChecked;
                m_onCheckedChangeHandler(args);
            }

            InvalidateVisual();
        }
    }

    // CRadixMenuRadioItem
    IMPLEMENT_DYNAMIC(CRadixMenuRadioItem, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuRadioItem, CRadixMenuItemBase)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixMenuRadioItem::CRadixMenuRadioItem()
        : m_bChecked(false)
        , m_pMenuContent(nullptr)
    {
        m_itemType = MenuItemType::RadioItem;
        m_accessibleRole = L"menuitemradio";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixMenuRadioItem::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixMenuRadioItem::SetChecked(bool checked)
    {
        if (m_bChecked != checked)
        {
            m_bChecked = checked;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenuRadioItem::CreateDeviceResources()
    {
        HRESULT hr = CRadixMenuItemBase::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixMenuRadioItem::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixMenuItemBase::DiscardDeviceResources();
    }

    void CRadixMenuRadioItem::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bEnabled)
            return;

        if (m_bHovered || m_bFocused)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                pRenderTarget->FillRectangle(bounds, pBrush);
            }
        }
    }

    void CRadixMenuRadioItem::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 라디오 dot
        if (m_bChecked)
        {
            D2D1_RECT_F dotRect = D2D1::RectF(
                bounds.left + m_padding.Left,
                bounds.top,
                bounds.left + m_padding.Left + 20,
                bounds.bottom);
            DrawRadioDot(pRenderTarget, dotRect);
        }

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left + 24,
                bounds.top,
                bounds.right - m_padding.Right,
                bounds.bottom);

            Color textColor = m_bEnabled ?
                m_pTheme->GetTextColor() :
                m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pBrush);
            }
        }
    }

    void CRadixMenuRadioItem::DrawRadioDot(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color dotColor = m_pTheme->GetPrimaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(dotColor);
        if (!pBrush) return;

        float cx = (rect.left + rect.right) / 2;
        float cy = (rect.top + rect.bottom) / 2;

        D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F(cx, cy), 3, 3);
        pRenderTarget->FillEllipse(ellipse, pBrush);
    }

    D2D1_SIZE_F CRadixMenuRadioItem::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = 150;

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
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
                width = metrics.width + m_padding.Left + m_padding.Right + 24;
            }
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixMenuRadioItem::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixMenuItemBase::OnLButtonUp(nFlags, point);
        // 라디오 그룹에서 처리
    }

    // CRadixMenuRadioGroup
    IMPLEMENT_DYNAMIC(CRadixMenuRadioGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenuRadioGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixMenuRadioGroup::CRadixMenuRadioGroup()
    {
        m_bFocusable = false;
    }

    void CRadixMenuRadioGroup::SetValue(const std::wstring& value)
    {
        if (m_value != value)
        {
            std::wstring oldValue = m_value;
            m_value = value;

            for (auto* pItem : m_items)
            {
                pItem->SetChecked(pItem->GetValue() == m_value);
            }

            if (m_onValueChangeHandler)
            {
                ValueChangedEventArgs<std::wstring> args;
                args.OldValue = oldValue;
                args.NewValue = m_value;
                m_onValueChangeHandler(args);
            }
        }
    }

    void CRadixMenuRadioGroup::AddItem(CRadixMenuRadioItem* pItem)
    {
        if (pItem)
        {
            m_items.push_back(pItem);
        }
    }

    void CRadixMenuRadioGroup::RemoveItem(CRadixMenuRadioItem* pItem)
    {
        if (pItem)
        {
            m_items.erase(std::remove(m_items.begin(), m_items.end(), pItem), m_items.end());
        }
    }

    void CRadixMenuRadioGroup::OnItemSelected(CRadixMenuRadioItem* pItem)
    {
        if (pItem)
        {
            SetValue(pItem->GetValue());
        }
    }

    void CRadixMenuRadioGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 그룹은 보이지 않음
    }

    D2D1_SIZE_F CRadixMenuRadioGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(0, 0);
    }

    // CRadixMenuSeparator
    IMPLEMENT_DYNAMIC(CRadixMenuSeparator, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuSeparator, CRadixMenuItemBase)
    END_MESSAGE_MAP()

    CRadixMenuSeparator::CRadixMenuSeparator()
    {
        m_itemType = MenuItemType::Separator;
        m_bFocusable = false;
        m_accessibleRole = L"separator";
        m_margin = Thickness(0, Tokens::Space::XS);
    }

    void CRadixMenuSeparator::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color lineColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(lineColor);

        if (pBrush)
        {
            float y = (bounds.top + bounds.bottom) / 2;
            pRenderTarget->DrawLine(
                D2D1::Point2F(bounds.left + 4, y),
                D2D1::Point2F(bounds.right - 4, y),
                pBrush, 1.0f);
        }
    }

    D2D1_SIZE_F CRadixMenuSeparator::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(availableSize.width, 1 + m_margin.Top + m_margin.Bottom);
    }

    // CRadixMenuLabel
    IMPLEMENT_DYNAMIC(CRadixMenuLabel, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuLabel, CRadixMenuItemBase)
    END_MESSAGE_MAP()

    CRadixMenuLabel::CRadixMenuLabel()
    {
        m_itemType = MenuItemType::Label;
        m_bFocusable = false;
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixMenuLabel::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenuLabel::CreateDeviceResources()
    {
        HRESULT hr = CRadixMenuItemBase::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::XS,
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixMenuLabel::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixMenuItemBase::DiscardDeviceResources();
    }

    void CRadixMenuLabel::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        D2D1_RECT_F textRect = D2D1::RectF(
            bounds.left + m_padding.Left,
            bounds.top,
            bounds.right - m_padding.Right,
            bounds.bottom);

        Color textColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                textRect,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixMenuLabel::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = 24;
        float width = 150;

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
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
                width = metrics.width + m_padding.Left + m_padding.Right;
            }
        }

        return D2D1::SizeF(width, height);
    }

    // CRadixMenuGroup
    IMPLEMENT_DYNAMIC(CRadixMenuGroup, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenuGroup, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixMenuGroup::CRadixMenuGroup()
    {
        m_bFocusable = false;
    }

    void CRadixMenuGroup::AddItem(CRadixMenuItemBase* pItem)
    {
        if (pItem)
        {
            m_items.push_back(pItem);
        }
    }

    void CRadixMenuGroup::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 그룹은 컨테이너 역할만
    }

    D2D1_SIZE_F CRadixMenuGroup::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;
        float maxWidth = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            maxWidth = max(maxWidth, size.width);
            totalHeight += size.height;
        }

        return D2D1::SizeF(maxWidth, totalHeight);
    }

    void CRadixMenuGroup::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            pItem->Arrange(D2D1::RectF(finalRect.left, y, finalRect.right, y + size.height));
            y += size.height;
        }
    }

    // CRadixMenuContent
    IMPLEMENT_DYNAMIC(CRadixMenuContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenuContent, CRadixComponent)
        ON_WM_KILLFOCUS()
        ON_WM_KEYDOWN()
        ON_WM_MOUSEMOVE()
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixMenuContent::CRadixMenuContent()
        : m_side(MenuSide::Bottom)
        , m_align(MenuAlign::Start)
        , m_sideOffset(4)
        , m_focusedIndex(-1)
        , m_hoveredIndex(-1)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::XS);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
        m_accessibleRole = L"menu";
    }

    CRadixMenuContent::~CRadixMenuContent()
    {
        if (::IsWindow(m_hWnd))
        {
            DestroyWindow();
        }
    }

    void CRadixMenuContent::AddItem(CRadixMenuItemBase* pItem)
    {
        if (pItem)
        {
            m_items.push_back(pItem);

            // 아이템에 테마 설정
            if (m_pTheme)
            {
                pItem->SetTheme(m_pTheme);
            }

            // MenuItem 계열은 메뉴 컨텐츠 참조 설정
            if (auto* pMenuItem = dynamic_cast<CRadixMenuItem*>(pItem))
            {
                pMenuItem->SetMenuContent(this);
            }
            else if (auto* pCheckItem = dynamic_cast<CRadixMenuCheckboxItem*>(pItem))
            {
                pCheckItem->SetMenuContent(this);
            }
        }
    }

    void CRadixMenuContent::Show(CRect anchorRect, CWnd* pParent)
    {
        if (!pParent)
            return;

        // 기본 테마 설정
        if (!m_pTheme)
        {
            m_pTheme = &CRadixTheme::GetDefault();
        }

        // 아이템들에 테마 전파
        for (auto* pItem : m_items)
        {
            if (pItem && !pItem->GetTheme())
            {
                pItem->SetTheme(m_pTheme);
            }
        }

        // 크기 측정
        Measure(D2D1::SizeF(300.0f, 400.0f));
        D2D1_SIZE_F contentSize = GetDesiredSize();

        // 위치 계산
        CPoint pos = CalculatePosition(anchorRect, contentSize);

        // 팝업 윈도우로 생성
        if (!::IsWindow(m_hWnd))
        {
            DWORD dwStyle = WS_POPUP | WS_VISIBLE;
            DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

            CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
                L"", dwStyle,
                pos.x, pos.y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                pParent->GetSafeHwnd(), nullptr);
        }
        else
        {
            SetWindowPos(&CWnd::wndTopMost, pos.x, pos.y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                SWP_SHOWWINDOW);
        }

        // 아이템 배치
        Arrange(D2D1::RectF(0, 0, contentSize.width, contentSize.height));

        SetFocus();
        m_focusedIndex = -1;
        FocusNextItem(1);  // 첫 번째 아이템 포커스
    }

    void CRadixMenuContent::Hide()
    {
        if (::IsWindow(m_hWnd))
        {
            ShowWindow(SW_HIDE);
        }
    }

    void CRadixMenuContent::CloseMenu()
    {
        Hide();
    }

    CPoint CRadixMenuContent::CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize)
    {
        CPoint pos;

        switch (m_side)
        {
        case MenuSide::Top:
            pos.y = anchorRect.top - static_cast<int>(contentSize.height) - m_sideOffset;
            break;
        case MenuSide::Bottom:
            pos.y = anchorRect.bottom + m_sideOffset;
            break;
        case MenuSide::Left:
            pos.x = anchorRect.left - static_cast<int>(contentSize.width) - m_sideOffset;
            break;
        case MenuSide::Right:
            pos.x = anchorRect.right + m_sideOffset;
            break;
        }

        if (m_side == MenuSide::Top || m_side == MenuSide::Bottom)
        {
            switch (m_align)
            {
            case MenuAlign::Start:
                pos.x = anchorRect.left;
                break;
            case MenuAlign::Center:
                pos.x = anchorRect.left + (anchorRect.Width() - static_cast<int>(contentSize.width)) / 2;
                break;
            case MenuAlign::End:
                pos.x = anchorRect.right - static_cast<int>(contentSize.width);
                break;
            }
        }
        else
        {
            switch (m_align)
            {
            case MenuAlign::Start:
                pos.y = anchorRect.top;
                break;
            case MenuAlign::Center:
                pos.y = anchorRect.top + (anchorRect.Height() - static_cast<int>(contentSize.height)) / 2;
                break;
            case MenuAlign::End:
                pos.y = anchorRect.bottom - static_cast<int>(contentSize.height);
                break;
            }
        }

        return pos;
    }

    void CRadixMenuContent::FocusNextItem(int direction)
    {
        if (m_items.empty())
            return;

        int startIndex = m_focusedIndex;
        int nextIndex = m_focusedIndex;

        do
        {
            nextIndex += direction;
            if (nextIndex < 0)
                nextIndex = static_cast<int>(m_items.size()) - 1;
            else if (nextIndex >= static_cast<int>(m_items.size()))
                nextIndex = 0;

            // 포커스 가능한 아이템 찾기
            auto* pItem = m_items[nextIndex];
            if (pItem->IsFocusable() && pItem->IsEnabled())
            {
                m_focusedIndex = nextIndex;
                InvalidateVisual();
                return;
            }
        } while (nextIndex != startIndex);
    }

    void CRadixMenuContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 배경
        Color bgColor = m_pTheme->GetSurfaceColor();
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

    void CRadixMenuContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 텍스트 포맷이 없으면 생성
        if (!m_pTextFormat)
        {
            CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme ? m_pTheme->GetFontFamily() : L"Segoe UI",
                m_pTheme ? m_pTheme->GetFontSize(Size::Medium) : 14.0f,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }

        // 아이템들 렌더링 - MenuContent의 브러시 캐시 사용
        int index = 0;
        for (auto* pItem : m_items)
        {
            if (!pItem) { index++; continue; }

            D2D1_RECT_F bounds = pItem->GetBounds();
            bool isFocused = (index == m_focusedIndex);

            // 아이템 타입에 따라 렌더링
            if (auto* pMenuItem = dynamic_cast<CRadixMenuItem*>(pItem))
            {
                // 호버/포커스 배경
                if (isFocused && pMenuItem->IsEnabled())
                {
                    Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
                    ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
                    if (pBgBrush)
                    {
                        pRenderTarget->FillRectangle(bounds, pBgBrush);
                    }
                }

                // 텍스트
                std::wstring text = pMenuItem->GetText();
                if (!text.empty())
                {
                    Color textColor = pMenuItem->IsEnabled() ?
                        m_pTheme->GetTextColor() :
                        m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

                    ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
                    if (pTextBrush && m_pTextFormat)
                    {
                        D2D1_RECT_F textRect = D2D1::RectF(
                            bounds.left + 32,
                            bounds.top,
                            bounds.right - 8,
                            bounds.bottom);

                        m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                        pRenderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.length()),
                            m_pTextFormat.Get(), textRect, pTextBrush);

                        // 단축키
                        std::wstring shortcut = pMenuItem->GetShortcut();
                        if (!shortcut.empty())
                        {
                            Color shortcutColor = m_pTheme->GetTextSecondaryColor();
                            ID2D1SolidColorBrush* pShortcutBrush = GetCachedBrush(shortcutColor);
                            if (pShortcutBrush)
                            {
                                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_TRAILING);
                                pRenderTarget->DrawText(shortcut.c_str(), static_cast<UINT32>(shortcut.length()),
                                    m_pTextFormat.Get(), textRect, pShortcutBrush);
                            }
                        }
                    }
                }
            }
            else if (auto* pCheckItem = dynamic_cast<CRadixMenuCheckboxItem*>(pItem))
            {
                // 호버/포커스 배경
                if (isFocused && pCheckItem->IsEnabled())
                {
                    Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
                    ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
                    if (pBgBrush)
                    {
                        pRenderTarget->FillRectangle(bounds, pBgBrush);
                    }
                }

                // 체크마크
                if (pCheckItem->IsChecked())
                {
                    Color checkColor = m_pTheme->GetTextColor();
                    ID2D1SolidColorBrush* pCheckBrush = GetCachedBrush(checkColor);
                    if (pCheckBrush && m_pTextFormat)
                    {
                        D2D1_RECT_F checkRect = D2D1::RectF(
                            bounds.left + 8,
                            bounds.top,
                            bounds.left + 28,
                            bounds.bottom);
                        m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                        m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                        pRenderTarget->DrawText(L"\x2713", 1, m_pTextFormat.Get(), checkRect, pCheckBrush);
                    }
                }

                // 텍스트
                std::wstring text = pCheckItem->GetText();
                if (!text.empty())
                {
                    Color textColor = pCheckItem->IsEnabled() ?
                        m_pTheme->GetTextColor() :
                        m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

                    ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
                    if (pTextBrush && m_pTextFormat)
                    {
                        D2D1_RECT_F textRect = D2D1::RectF(
                            bounds.left + 32,
                            bounds.top,
                            bounds.right - 8,
                            bounds.bottom);

                        m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                        pRenderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.length()),
                            m_pTextFormat.Get(), textRect, pTextBrush);
                    }
                }
            }
            else if (auto* pLabel = dynamic_cast<CRadixMenuLabel*>(pItem))
            {
                std::wstring text = pLabel->GetText();
                if (!text.empty())
                {
                    Color textColor = m_pTheme->GetTextSecondaryColor();
                    ID2D1SolidColorBrush* pTextBrush = GetCachedBrush(textColor);
                    if (pTextBrush && m_pTextFormat)
                    {
                        D2D1_RECT_F textRect = D2D1::RectF(
                            bounds.left + 8,
                            bounds.top,
                            bounds.right - 8,
                            bounds.bottom);

                        m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                        m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
                        pRenderTarget->DrawText(text.c_str(), static_cast<UINT32>(text.length()),
                            m_pTextFormat.Get(), textRect, pTextBrush);
                    }
                }
            }
            else if (dynamic_cast<CRadixMenuSeparator*>(pItem))
            {
                // 구분선
                Color sepColor = m_pTheme->GetBorderColor();
                ID2D1SolidColorBrush* pSepBrush = GetCachedBrush(sepColor);
                if (pSepBrush)
                {
                    float y = (bounds.top + bounds.bottom) / 2.0f;
                    pRenderTarget->DrawLine(
                        D2D1::Point2F(bounds.left + 8, y),
                        D2D1::Point2F(bounds.right - 8, y),
                        pSepBrush, 1.0f);
                }
            }

            index++;
        }
    }

    D2D1_SIZE_F CRadixMenuContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = m_padding.Top + m_padding.Bottom;
        float maxWidth = 0;

        for (auto* pItem : m_items)
        {
            pItem->Measure(availableSize);
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            maxWidth = max(maxWidth, size.width);
            totalHeight += size.height;
        }

        return D2D1::SizeF(
            maxWidth + m_padding.Left + m_padding.Right,
            totalHeight);
    }

    void CRadixMenuContent::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top + m_padding.Top;
        float left = finalRect.left + m_padding.Left;
        float right = finalRect.right - m_padding.Right;

        for (auto* pItem : m_items)
        {
            D2D1_SIZE_F size = pItem->GetDesiredSize();
            pItem->Arrange(D2D1::RectF(left, y, right, y + size.height));
            y += size.height;
        }
    }

    void CRadixMenuContent::OnKillFocus(CWnd* pNewWnd)
    {
        CRadixComponent::OnKillFocus(pNewWnd);

        // 자식 윈도우로 포커스가 이동한 경우는 제외
        if (pNewWnd && !IsChild(pNewWnd))
        {
            CloseMenu();
        }
    }

    void CRadixMenuContent::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        switch (nChar)
        {
        case VK_UP:
            FocusNextItem(-1);
            break;
        case VK_DOWN:
            FocusNextItem(1);
            break;
        case VK_ESCAPE:
            CloseMenu();
            break;
        case VK_RETURN:
        case VK_SPACE:
            if (m_focusedIndex >= 0 && m_focusedIndex < static_cast<int>(m_items.size()))
            {
                // 클릭 시뮬레이션
                m_items[m_focusedIndex]->SendMessage(WM_LBUTTONUP, 0, MAKELPARAM(0, 0));
            }
            break;
        default:
            CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
            break;
        }
    }

    void CRadixMenuContent::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnMouseMove(nFlags, point);

        int newHoveredIndex = HitTestItem(point);
        if (newHoveredIndex != m_hoveredIndex)
        {
            m_hoveredIndex = newHoveredIndex;
            m_focusedIndex = newHoveredIndex;
            InvalidateVisual();
        }
    }

    void CRadixMenuContent::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        int index = HitTestItem(point);
        if (index >= 0 && index < static_cast<int>(m_items.size()))
        {
            auto* pItem = m_items[index];
            if (pItem->IsEnabled() && pItem->IsFocusable())
            {
                // 아이템 타입에 따라 동작
                if (auto* pMenuItem = dynamic_cast<CRadixMenuItem*>(pItem))
                {
                    if (pMenuItem->GetOnSelectHandler())
                    {
                        EventArgs args;
                        pMenuItem->GetOnSelectHandler()(args);
                    }
                    CloseMenu();
                }
                else if (auto* pCheckItem = dynamic_cast<CRadixMenuCheckboxItem*>(pItem))
                {
                    bool oldValue = pCheckItem->IsChecked();
                    pCheckItem->SetChecked(!oldValue);
                    if (pCheckItem->GetOnCheckedChangeHandler())
                    {
                        ValueChangedEventArgs<bool> args;
                        args.OldValue = oldValue;
                        args.NewValue = !oldValue;
                        pCheckItem->GetOnCheckedChangeHandler()(args);
                    }
                    InvalidateVisual();
                }
            }
        }
    }

    int CRadixMenuContent::HitTestItem(CPoint point)
    {
        D2D1_POINT_2F pt = D2D1::Point2F(static_cast<float>(point.x), static_cast<float>(point.y));

        for (int i = 0; i < static_cast<int>(m_items.size()); ++i)
        {
            D2D1_RECT_F bounds = m_items[i]->GetBounds();
            if (pt.x >= bounds.left && pt.x <= bounds.right &&
                pt.y >= bounds.top && pt.y <= bounds.bottom)
            {
                return i;
            }
        }
        return -1;
    }

    // CRadixMenuSubTrigger
    IMPLEMENT_DYNAMIC(CRadixMenuSubTrigger, CRadixMenuItemBase)

    BEGIN_MESSAGE_MAP(CRadixMenuSubTrigger, CRadixMenuItemBase)
        ON_WM_MOUSEMOVE()
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixMenuSubTrigger::CRadixMenuSubTrigger()
        : m_pSubMenu(nullptr)
        , m_pMenuContent(nullptr)
    {
        m_itemType = MenuItemType::Sub;
        m_accessibleRole = L"menuitem";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
    }

    void CRadixMenuSubTrigger::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixMenuSubTrigger::CreateDeviceResources()
    {
        HRESULT hr = CRadixMenuItemBase::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixMenuSubTrigger::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixMenuItemBase::DiscardDeviceResources();
    }

    void CRadixMenuSubTrigger::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bEnabled)
            return;

        if (m_bHovered || m_bFocused)
        {
            D2D1_RECT_F bounds = GetBounds();
            Color bgColor = m_pTheme->GetPrimaryColor().WithAlpha(0.1f);
            ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);
            if (pBrush)
            {
                pRenderTarget->FillRectangle(bounds, pBrush);
            }
        }
    }

    void CRadixMenuSubTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 텍스트
        if (!m_text.empty() && m_pTextFormat)
        {
            D2D1_RECT_F textRect = D2D1::RectF(
                bounds.left + m_padding.Left + 24,
                bounds.top,
                bounds.right - m_padding.Right - 16,
                bounds.bottom);

            Color textColor = m_bEnabled ?
                m_pTheme->GetTextColor() :
                m_pTheme->GetTextColor().WithAlpha(Tokens::Opacity::Disabled);

            ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);
            if (pBrush)
            {
                pRenderTarget->DrawText(
                    m_text.c_str(),
                    static_cast<UINT32>(m_text.length()),
                    m_pTextFormat.Get(),
                    textRect,
                    pBrush);
            }
        }

        // 화살표
        D2D1_RECT_F arrowRect = D2D1::RectF(
            bounds.right - m_padding.Right - 12,
            bounds.top,
            bounds.right - m_padding.Right,
            bounds.bottom);
        DrawArrow(pRenderTarget, arrowRect);
    }

    void CRadixMenuSubTrigger::DrawArrow(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color arrowColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(arrowColor);
        if (!pBrush) return;

        float cx = (rect.left + rect.right) / 2;
        float cy = (rect.top + rect.bottom) / 2;

        pRenderTarget->DrawLine(
            D2D1::Point2F(cx - 2, cy - 4),
            D2D1::Point2F(cx + 2, cy),
            pBrush, 1.5f);
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx + 2, cy),
            D2D1::Point2F(cx - 2, cy + 4),
            pBrush, 1.5f);
    }

    D2D1_SIZE_F CRadixMenuSubTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float height = Tokens::Height::SM;
        float width = 150;

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat && !m_text.empty())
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
                width = metrics.width + m_padding.Left + m_padding.Right + 24 + 16;
            }
        }

        return D2D1::SizeF(width, height);
    }

    void CRadixMenuSubTrigger::OnMouseMove(UINT nFlags, CPoint point)
    {
        CRadixMenuItemBase::OnMouseMove(nFlags, point);

        if (m_bEnabled && m_bHovered)
        {
            SetTimer(TIMER_OPEN_SUBMENU, 200, nullptr);
        }
    }

    void CRadixMenuSubTrigger::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_OPEN_SUBMENU)
        {
            KillTimer(TIMER_OPEN_SUBMENU);
            if (m_pSubMenu && m_bHovered)
            {
                m_pSubMenu->Open();
            }
        }
        else
        {
            CRadixMenuItemBase::OnTimer(nIDEvent);
        }
    }

    // CRadixMenuSubContent
    IMPLEMENT_DYNAMIC(CRadixMenuSubContent, CRadixMenuContent)

    BEGIN_MESSAGE_MAP(CRadixMenuSubContent, CRadixMenuContent)
    END_MESSAGE_MAP()

    CRadixMenuSubContent::CRadixMenuSubContent()
        : m_pParentMenu(nullptr)
    {
        m_side = MenuSide::Right;
        m_align = MenuAlign::Start;
    }

    void CRadixMenuSubContent::CloseMenu()
    {
        Hide();
        if (m_pParentMenu)
        {
            m_pParentMenu->CloseMenu();
        }
    }

    // CRadixMenuSub
    IMPLEMENT_DYNAMIC(CRadixMenuSub, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixMenuSub, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixMenuSub::CRadixMenuSub()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
    {
        m_bFocusable = false;
    }

    void CRadixMenuSub::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            m_bOpen = open;

            if (m_bOpen)
            {
                UpdateContentPosition();
            }
            else if (m_pContent)
            {
                m_pContent->Hide();
            }
        }
    }

    void CRadixMenuSub::Open()
    {
        SetOpen(true);
    }

    void CRadixMenuSub::Close()
    {
        SetOpen(false);
    }

    void CRadixMenuSub::SetTrigger(CRadixMenuSubTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetSubMenu(this);
        }
    }

    void CRadixMenuSub::SetContent(CRadixMenuSubContent* pContent)
    {
        m_pContent = pContent;
    }

    void CRadixMenuSub::UpdateContentPosition()
    {
        if (!m_pContent || !m_pTrigger)
            return;

        CRect triggerRect;
        if (m_pTrigger->GetSafeHwnd())
        {
            m_pTrigger->GetWindowRect(&triggerRect);
        }
        else
        {
            return;
        }

        CWnd* pParent = m_pTrigger->GetParent();
        if (!pParent) pParent = AfxGetMainWnd();

        m_pContent->Show(triggerRect, pParent);
    }

    void CRadixMenuSub::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링
    }

    D2D1_SIZE_F CRadixMenuSub::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

} // namespace Radix
