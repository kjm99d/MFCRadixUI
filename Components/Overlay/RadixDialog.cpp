#include "pch.h"
#include "RadixDialog.h"

namespace Radix
{
    // CRadixDialogOverlay
    IMPLEMENT_DYNAMIC(CRadixDialogOverlay, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialogOverlay, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixDialogOverlay::CRadixDialogOverlay()
        : m_pDialog(nullptr)
        , m_bCloseOnClick(true)
    {
        m_bFocusable = false;
        m_accessibleRole = L"presentation";
    }

    D2D1_SIZE_F CRadixDialogOverlay::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    void CRadixDialogOverlay::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 반투명 검정 배경
        Color overlayColor = Colors::Black.WithAlpha(0.5f);
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(overlayColor);
        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    void CRadixDialogOverlay::OnLButtonUp(UINT nFlags, CPoint point)
    {
        if (m_bCloseOnClick && m_pDialog)
        {
            m_pDialog->Close();
        }

        CRadixComponent::OnLButtonUp(nFlags, point);
    }

    // CRadixDialogContent
    IMPLEMENT_DYNAMIC(CRadixDialogContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialogContent, CRadixComponent)
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixDialogContent::CRadixDialogContent()
        : m_pDialog(nullptr)
    {
        m_accessibleRole = L"dialog";
        m_padding = Thickness(Tokens::Space::XL);
        m_cornerRadius = CornerRadius(Tokens::Radius::LG);
    }

    D2D1_SIZE_F CRadixDialogContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 기본 다이얼로그 크기
        float width = min(450.0f, availableSize.width - 40.0f);
        float height = 200.0f;

        return D2D1::SizeF(
            width + m_padding.Left + m_padding.Right,
            height + m_padding.Top + m_padding.Bottom);
    }

    void CRadixDialogContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 그림자 효과 (간단한 오프셋 박스)
        Color shadowColor = Colors::Black.WithAlpha(0.15f);
        ID2D1SolidColorBrush* pShadowBrush = GetCachedBrush(shadowColor);
        if (pShadowBrush)
        {
            D2D1_RECT_F shadowRect = D2D1::RectF(
                bounds.left + 2, bounds.top + 4,
                bounds.right + 2, bounds.bottom + 4);
            D2D1_ROUNDED_RECT roundedShadow = D2D1::RoundedRect(
                shadowRect, m_cornerRadius.TopLeft, m_cornerRadius.TopLeft);
            pRenderTarget->FillRoundedRectangle(roundedShadow, pShadowBrush);
        }

        // 배경
        Color bgColor = m_pTheme->GetBackgroundColor();
        ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
        if (pBgBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, m_cornerRadius.TopLeft, m_cornerRadius.TopLeft);
            pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
        }

        // 테두리
        Color borderColor = m_pTheme->GetBorderColor();
        ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
        if (pBorderBrush)
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds, m_cornerRadius.TopLeft, m_cornerRadius.TopLeft);
            pRenderTarget->DrawRoundedRectangle(roundedRect, pBorderBrush, 1.0f);
        }
    }

    void CRadixDialogContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Content 자체는 자식 컴포넌트가 렌더링
    }

    void CRadixDialogContent::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        // ESC 키로 닫기
        if (nChar == VK_ESCAPE && m_pDialog)
        {
            m_pDialog->Close();
            return;
        }

        CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    // CRadixDialogTitle
    IMPLEMENT_DYNAMIC(CRadixDialogTitle, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialogTitle, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixDialogTitle::CRadixDialogTitle()
    {
        m_bFocusable = false;
        m_accessibleRole = L"heading";
        m_padding = Thickness(0, 0, 0, Tokens::Space::SM);
    }

    void CRadixDialogTitle::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixDialogTitle::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::LG,
                Tokens::FontWeight::SemiBold,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        }
        return hr;
    }

    void CRadixDialogTitle::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixDialogTitle::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_text.empty())
            return D2D1::SizeF(0, 0);

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                availableSize.width, 100.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(
                    metrics.width,
                    metrics.height + m_padding.Bottom);
            }
        }

        return D2D1::SizeF(0, 24.0f);
    }

    void CRadixDialogTitle::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    // CRadixDialogDescription
    IMPLEMENT_DYNAMIC(CRadixDialogDescription, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialogDescription, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixDialogDescription::CRadixDialogDescription()
    {
        m_bFocusable = false;
        m_accessibleRole = L"paragraph";
        m_padding = Thickness(0, 0, 0, Tokens::Space::MD);
    }

    void CRadixDialogDescription::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleDescription = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixDialogDescription::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::MD,
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
            }
        }
        return hr;
    }

    void CRadixDialogDescription::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    D2D1_SIZE_F CRadixDialogDescription::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_text.empty())
            return D2D1::SizeF(0, 0);

        if (!m_pTextFormat)
            CreateDeviceResources();

        if (m_pTextFormat)
        {
            ComPtr<IDWriteTextLayout> pLayout;
            CD2DFactory::GetInstance().GetDWriteFactory()->CreateTextLayout(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                availableSize.width, 200.0f,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(
                    metrics.width,
                    metrics.height + m_padding.Bottom);
            }
        }

        return D2D1::SizeF(0, 20.0f);
    }

    void CRadixDialogDescription::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    // CRadixDialogClose
    IMPLEMENT_DYNAMIC(CRadixDialogClose, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialogClose, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixDialogClose::CRadixDialogClose()
        : m_pDialog(nullptr)
    {
        m_accessibleRole = L"button";
        m_accessibleName = L"Close";
        m_cornerRadius = CornerRadius(Tokens::Radius::SM);
    }

    D2D1_SIZE_F CRadixDialogClose::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(24.0f, 24.0f);
    }

    void CRadixDialogClose::DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_pTheme->GetTextSecondaryColor();
        if (m_bHovered)
            iconColor = m_pTheme->GetTextColor();

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush)
            return;

        float cx = (rect.left + rect.right) / 2.0f;
        float cy = (rect.top + rect.bottom) / 2.0f;
        float size = 5.0f;

        // X 아이콘
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx - size, cy - size),
            D2D1::Point2F(cx + size, cy + size),
            pBrush, 1.5f);
        pRenderTarget->DrawLine(
            D2D1::Point2F(cx + size, cy - size),
            D2D1::Point2F(cx - size, cy + size),
            pBrush, 1.5f);
    }

    void CRadixDialogClose::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        // 호버 배경
        if (m_bHovered || m_bPressed)
        {
            Color bgColor = m_bPressed ? Colors::Gray::Gray4 : Colors::Gray::Gray3;
            ID2D1SolidColorBrush* pBgBrush = GetCachedBrush(bgColor);
            if (pBgBrush)
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds, m_cornerRadius.TopLeft, m_cornerRadius.TopLeft);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBgBrush);
            }
        }

        DrawCloseIcon(pRenderTarget, bounds);
    }

    void CRadixDialogClose::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRect rect;
        GetClientRect(&rect);

        if (rect.PtInRect(point) && m_pDialog)
        {
            m_pDialog->Close();
        }

        CRadixComponent::OnLButtonUp(nFlags, point);
    }

    // CRadixDialog
    IMPLEMENT_DYNAMIC(CRadixDialog, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDialog, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixDialog::CRadixDialog()
        : m_bOpen(false)
        , m_bModal(true)
        , m_pOverlay(nullptr)
        , m_pContent(nullptr)
        , m_pTitle(nullptr)
        , m_pDescription(nullptr)
        , m_pCloseButton(nullptr)
        , m_hPreviousFocus(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"dialog";
    }

    CRadixDialog::~CRadixDialog()
    {
    }

    void CRadixDialog::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (open)
            {
                // 이전 포커스 저장
                m_hPreviousFocus = ::GetFocus();
            }

            UpdateVisibility();

            if (!open && m_hPreviousFocus && ::IsWindow(m_hPreviousFocus))
            {
                // 이전 포커스로 복원
                ::SetFocus(m_hPreviousFocus);
                m_hPreviousFocus = nullptr;
            }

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

    void CRadixDialog::Open()
    {
        SetOpen(true);
    }

    void CRadixDialog::Close()
    {
        SetOpen(false);
    }

    void CRadixDialog::SetOverlay(CRadixDialogOverlay* pOverlay)
    {
        m_pOverlay = pOverlay;
        if (m_pOverlay)
        {
            m_pOverlay->SetDialog(this);
        }
        UpdateVisibility();
    }

    void CRadixDialog::SetContent(CRadixDialogContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetDialog(this);
        }
        UpdateVisibility();
    }

    void CRadixDialog::SetTitle(CRadixDialogTitle* pTitle)
    {
        m_pTitle = pTitle;
    }

    void CRadixDialog::SetDescription(CRadixDialogDescription* pDescription)
    {
        m_pDescription = pDescription;
    }

    void CRadixDialog::SetCloseButton(CRadixDialogClose* pClose)
    {
        m_pCloseButton = pClose;
        if (m_pCloseButton)
        {
            m_pCloseButton->SetDialog(this);
        }
    }

    void CRadixDialog::UpdateVisibility()
    {
        if (m_pOverlay && m_pOverlay->m_hWnd)
        {
            m_pOverlay->ShowWindow(m_bOpen ? SW_SHOW : SW_HIDE);
        }
        if (m_pContent && m_pContent->m_hWnd)
        {
            m_pContent->ShowWindow(m_bOpen ? SW_SHOW : SW_HIDE);
            if (m_bOpen)
            {
                m_pContent->SetFocus();
            }
        }
    }

    D2D1_SIZE_F CRadixDialog::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    void CRadixDialog::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 오버레이는 전체 영역
        if (m_pOverlay)
        {
            m_pOverlay->Arrange(finalRect);
        }

        // 콘텐츠는 중앙에
        if (m_pContent)
        {
            D2D1_SIZE_F contentSize = m_pContent->GetDesiredSize();
            float x = (finalRect.left + finalRect.right - contentSize.width) / 2.0f;
            float y = (finalRect.top + finalRect.bottom - contentSize.height) / 2.0f;

            D2D1_RECT_F contentRect = D2D1::RectF(
                x, y,
                x + contentSize.width, y + contentSize.height);
            m_pContent->Arrange(contentRect);
        }
    }

    void CRadixDialog::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Dialog 자체는 렌더링 없음 - 하위 컴포넌트가 렌더링
    }

} // namespace Radix
