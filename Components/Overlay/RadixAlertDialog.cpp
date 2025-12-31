#include "pch.h"
#include "RadixAlertDialog.h"

namespace Radix
{
    // CRadixAlertDialogOverlay
    IMPLEMENT_DYNAMIC(CRadixAlertDialogOverlay, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogOverlay, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAlertDialogOverlay::CRadixAlertDialogOverlay()
        : m_pDialog(nullptr)
    {
        m_bFocusable = false;
    }

    void CRadixAlertDialogOverlay::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        Color overlayColor = Color(0, 0, 0, 0.5f);

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(overlayColor);
        if (pBrush)
        {
            pRenderTarget->FillRectangle(bounds, pBrush);
        }
    }

    D2D1_SIZE_F CRadixAlertDialogOverlay::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;
    }

    // CRadixAlertDialogContent
    IMPLEMENT_DYNAMIC(CRadixAlertDialogContent, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogContent, CRadixComponent)
        ON_WM_KEYDOWN()
    END_MESSAGE_MAP()

    CRadixAlertDialogContent::CRadixAlertDialogContent()
        : m_pDialog(nullptr)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::LG);
        m_cornerRadius = CornerRadius(Tokens::Radius::LG);
        m_accessibleRole = L"alertdialog";
    }

    void CRadixAlertDialogContent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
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

    void CRadixAlertDialogContent::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixAlertDialogContent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float width = min(450.0f, availableSize.width - 40);
        float height = 200.0f;

        return D2D1::SizeF(width, height);
    }

    void CRadixAlertDialogContent::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        // ESC 키는 AlertDialog를 닫지 않음 (Dialog와의 차이점)
        // 명시적으로 Cancel 또는 Action 버튼을 눌러야 함

        CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    // CRadixAlertDialogTitle
    IMPLEMENT_DYNAMIC(CRadixAlertDialogTitle, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogTitle, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAlertDialogTitle::CRadixAlertDialogTitle()
    {
        m_bFocusable = false;
    }

    void CRadixAlertDialogTitle::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixAlertDialogTitle::CreateDeviceResources()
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
        }
        return hr;
    }

    void CRadixAlertDialogTitle::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAlertDialogTitle::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        Color textColor = m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F bounds = GetBounds();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixAlertDialogTitle::MeasureOverride(D2D1_SIZE_F availableSize)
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
                availableSize.width, availableSize.height,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(metrics.width, metrics.height);
            }
        }

        return D2D1::SizeF(100, 24);
    }

    // CRadixAlertDialogDescription
    IMPLEMENT_DYNAMIC(CRadixAlertDialogDescription, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogDescription, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAlertDialogDescription::CRadixAlertDialogDescription()
    {
        m_bFocusable = false;
    }

    void CRadixAlertDialogDescription::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixAlertDialogDescription::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Normal,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixAlertDialogDescription::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAlertDialogDescription::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        Color textColor = m_pTheme->GetTextSecondaryColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F bounds = GetBounds();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixAlertDialogDescription::MeasureOverride(D2D1_SIZE_F availableSize)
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
                availableSize.width, availableSize.height,
                pLayout.GetAddressOf());

            if (pLayout)
            {
                DWRITE_TEXT_METRICS metrics;
                pLayout->GetMetrics(&metrics);
                return D2D1::SizeF(metrics.width, metrics.height);
            }
        }

        return D2D1::SizeF(100, 18);
    }

    // CRadixAlertDialogCancel
    IMPLEMENT_DYNAMIC(CRadixAlertDialogCancel, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogCancel, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixAlertDialogCancel::CRadixAlertDialogCancel()
        : m_pDialog(nullptr)
        , m_text(L"Cancel")
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_accessibleName = L"Cancel";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    void CRadixAlertDialogCancel::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixAlertDialogCancel::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Medium,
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

    void CRadixAlertDialogCancel::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAlertDialogCancel::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        Color bgColor = m_bPressed ?
            Colors::Gray::Gray4 :
            (m_bHovered ? Colors::Gray::Gray3 : m_pTheme->GetSurfaceColor());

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

    void CRadixAlertDialogCancel::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        Color textColor = m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F bounds = GetBounds();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixAlertDialogCancel::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float width = 80;
        float height = Tokens::Height::SM;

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

    void CRadixAlertDialogCancel::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled)
        {
            if (m_onCancelHandler)
            {
                EventArgs args;
                m_onCancelHandler(args);
            }

            if (m_pDialog)
            {
                m_pDialog->Close();
            }
        }
    }

    // CRadixAlertDialogAction
    IMPLEMENT_DYNAMIC(CRadixAlertDialogAction, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogAction, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixAlertDialogAction::CRadixAlertDialogAction()
        : m_pDialog(nullptr)
        , m_text(L"Continue")
        , m_bDestructive(false)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_accessibleName = L"Continue";
        m_padding = Thickness(Tokens::Space::MD, Tokens::Space::SM);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
    }

    void CRadixAlertDialogAction::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    void CRadixAlertDialogAction::SetDestructive(bool destructive)
    {
        if (m_bDestructive != destructive)
        {
            m_bDestructive = destructive;
            InvalidateVisual();
        }
    }

    Color CRadixAlertDialogAction::GetBackgroundColor() const
    {
        Color baseColor = m_bDestructive ? Colors::Red::Red9 : m_pTheme->GetPrimaryColor();

        if (m_bPressed)
            return baseColor.Darken(0.15f);
        if (m_bHovered)
            return baseColor.Darken(0.05f);

        return baseColor;
    }

    HRESULT CRadixAlertDialogAction::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Medium,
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

    void CRadixAlertDialogAction::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAlertDialogAction::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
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
    }

    void CRadixAlertDialogAction::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_text.empty() || !m_pTextFormat)
            return;

        Color textColor = Colors::White;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            D2D1_RECT_F bounds = GetBounds();
            pRenderTarget->DrawText(
                m_text.c_str(),
                static_cast<UINT32>(m_text.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixAlertDialogAction::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float width = 80;
        float height = Tokens::Height::SM;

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

    void CRadixAlertDialogAction::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled)
        {
            if (m_onActionHandler)
            {
                EventArgs args;
                m_onActionHandler(args);
            }

            if (m_pDialog)
            {
                m_pDialog->Close();
            }
        }
    }

    // CRadixAlertDialogTrigger
    IMPLEMENT_DYNAMIC(CRadixAlertDialogTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialogTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixAlertDialogTrigger::CRadixAlertDialogTrigger()
        : m_pDialog(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
    }

    void CRadixAlertDialogTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트 렌더링
    }

    D2D1_SIZE_F CRadixAlertDialogTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(Tokens::Height::MD, Tokens::Height::MD);
    }

    void CRadixAlertDialogTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pDialog && m_bEnabled)
        {
            m_pDialog->Open();
        }
    }

    // CRadixAlertDialog
    IMPLEMENT_DYNAMIC(CRadixAlertDialog, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAlertDialog, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAlertDialog::CRadixAlertDialog()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pOverlay(nullptr)
        , m_pContent(nullptr)
        , m_pTitle(nullptr)
        , m_pDescription(nullptr)
        , m_pCancelButton(nullptr)
        , m_pActionButton(nullptr)
        , m_hPreviousFocus(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"alertdialog";
    }

    CRadixAlertDialog::~CRadixAlertDialog()
    {
    }

    void CRadixAlertDialog::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (m_bOpen)
            {
                // 이전 포커스 저장
                m_hPreviousFocus = ::GetFocus();
            }
            else
            {
                // 이전 포커스로 복원
                if (m_hPreviousFocus && ::IsWindow(m_hPreviousFocus))
                {
                    ::SetFocus(m_hPreviousFocus);
                }
                m_hPreviousFocus = nullptr;
            }

            UpdateVisibility();

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = m_bOpen;
                m_onOpenChangeHandler(args);
            }
        }
    }

    void CRadixAlertDialog::Open()
    {
        SetOpen(true);
    }

    void CRadixAlertDialog::Close()
    {
        SetOpen(false);
    }

    void CRadixAlertDialog::SetTrigger(CRadixAlertDialogTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetDialog(this);
        }
    }

    void CRadixAlertDialog::SetOverlay(CRadixAlertDialogOverlay* pOverlay)
    {
        m_pOverlay = pOverlay;
        if (m_pOverlay)
        {
            m_pOverlay->SetDialog(this);
        }
    }

    void CRadixAlertDialog::SetContent(CRadixAlertDialogContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetDialog(this);
        }
    }

    void CRadixAlertDialog::SetTitle(CRadixAlertDialogTitle* pTitle)
    {
        m_pTitle = pTitle;
    }

    void CRadixAlertDialog::SetDescription(CRadixAlertDialogDescription* pDescription)
    {
        m_pDescription = pDescription;
    }

    void CRadixAlertDialog::SetCancelButton(CRadixAlertDialogCancel* pCancel)
    {
        m_pCancelButton = pCancel;
        if (m_pCancelButton)
        {
            m_pCancelButton->SetDialog(this);
        }
    }

    void CRadixAlertDialog::SetActionButton(CRadixAlertDialogAction* pAction)
    {
        m_pActionButton = pAction;
        if (m_pActionButton)
        {
            m_pActionButton->SetDialog(this);
        }
    }

    void CRadixAlertDialog::UpdateVisibility()
    {
        if (m_pOverlay && m_pOverlay->GetSafeHwnd())
        {
            m_pOverlay->ShowWindow(m_bOpen ? SW_SHOW : SW_HIDE);
        }

        if (m_pContent && m_pContent->GetSafeHwnd())
        {
            m_pContent->ShowWindow(m_bOpen ? SW_SHOW : SW_HIDE);
            if (m_bOpen)
            {
                m_pContent->SetFocus();
            }
        }

        InvalidateVisual();
    }

    void CRadixAlertDialog::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링 (오버레이/컨텐츠는 별도 윈도우)
    }

    D2D1_SIZE_F CRadixAlertDialog::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixAlertDialog::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
