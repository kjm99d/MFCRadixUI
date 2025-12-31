#include "pch.h"
#include "RadixToast.h"

namespace Radix
{
    // CRadixToastTitle
    IMPLEMENT_DYNAMIC(CRadixToastTitle, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToastTitle, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToastTitle::CRadixToastTitle()
    {
        m_bFocusable = false;
    }

    void CRadixToastTitle::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToastTitle::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::MD,
                Tokens::FontWeight::SemiBold,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }
        return hr;
    }

    void CRadixToastTitle::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToastTitle::OnRender(ID2D1RenderTarget* pRenderTarget)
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

    D2D1_SIZE_F CRadixToastTitle::MeasureOverride(D2D1_SIZE_F availableSize)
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

        return D2D1::SizeF(100, 20);
    }

    // CRadixToastDescription
    IMPLEMENT_DYNAMIC(CRadixToastDescription, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToastDescription, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToastDescription::CRadixToastDescription()
    {
        m_bFocusable = false;
    }

    void CRadixToastDescription::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToastDescription::CreateDeviceResources()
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

    void CRadixToastDescription::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToastDescription::OnRender(ID2D1RenderTarget* pRenderTarget)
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

    D2D1_SIZE_F CRadixToastDescription::MeasureOverride(D2D1_SIZE_F availableSize)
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

        return D2D1::SizeF(100, 16);
    }

    // CRadixToastAction
    IMPLEMENT_DYNAMIC(CRadixToastAction, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToastAction, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixToastAction::CRadixToastAction()
        : m_pToast(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_padding = Thickness(Tokens::Space::SM, Tokens::Space::XS);
        m_cornerRadius = CornerRadius(Tokens::Radius::SM);
    }

    void CRadixToastAction::SetText(const std::wstring& text)
    {
        if (m_text != text)
        {
            m_text = text;
            m_accessibleName = text;
            InvalidateVisual();
        }
    }

    HRESULT CRadixToastAction::CreateDeviceResources()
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

    void CRadixToastAction::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixToastAction::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();

        Color bgColor = m_bPressed ?
            m_pTheme->GetPrimaryColor().Darken(0.1f) :
            (m_bHovered ? m_pTheme->GetPrimaryColor().Lighten(0.1f) : m_pTheme->GetPrimaryColor());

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

    void CRadixToastAction::OnRender(ID2D1RenderTarget* pRenderTarget)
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

    D2D1_SIZE_F CRadixToastAction::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (!m_pTextFormat)
            CreateDeviceResources();

        float width = 60;
        float height = 28;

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

    void CRadixToastAction::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_bEnabled)
        {
            if (m_onActionHandler)
            {
                EventArgs args;
                m_onActionHandler(args);
            }

            if (m_pToast)
            {
                m_pToast->Close();
            }
        }
    }

    // CRadixToastClose
    IMPLEMENT_DYNAMIC(CRadixToastClose, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToastClose, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixToastClose::CRadixToastClose()
        : m_pToast(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
        m_accessibleName = L"Close";
    }

    void CRadixToastClose::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        DrawCloseIcon(pRenderTarget, bounds);
    }

    D2D1_SIZE_F CRadixToastClose::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(20.0f, 20.0f);
    }

    void CRadixToastClose::DrawCloseIcon(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect)
    {
        Color iconColor = m_bHovered ?
            m_pTheme->GetTextColor() :
            m_pTheme->GetTextSecondaryColor();

        ID2D1SolidColorBrush* pBrush = GetCachedBrush(iconColor);
        if (!pBrush) return;

        float centerX = (rect.left + rect.right) / 2;
        float centerY = (rect.top + rect.bottom) / 2;
        float size = 4.0f;

        pRenderTarget->DrawLine(
            D2D1::Point2F(centerX - size, centerY - size),
            D2D1::Point2F(centerX + size, centerY + size),
            pBrush, 1.5f);

        pRenderTarget->DrawLine(
            D2D1::Point2F(centerX + size, centerY - size),
            D2D1::Point2F(centerX - size, centerY + size),
            pBrush, 1.5f);
    }

    void CRadixToastClose::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pToast && m_bEnabled)
        {
            m_pToast->Close();
        }
    }

    // CRadixToast
    IMPLEMENT_DYNAMIC(CRadixToast, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToast, CRadixComponent)
        ON_WM_TIMER()
    END_MESSAGE_MAP()

    CRadixToast::CRadixToast()
        : m_bOpen(false)
        , m_type(ToastType::Default)
        , m_duration(5000)
        , m_pTitle(nullptr)
        , m_pDescription(nullptr)
        , m_pAction(nullptr)
        , m_pCloseButton(nullptr)
        , m_pViewport(nullptr)
    {
        m_bFocusable = true;
        m_padding = Thickness(Tokens::Space::MD);
        m_cornerRadius = CornerRadius(Tokens::Radius::MD);
        m_accessibleRole = L"alert";
    }

    CRadixToast::~CRadixToast()
    {
        StopAutoCloseTimer();
    }

    void CRadixToast::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (m_bOpen)
            {
                StartAutoCloseTimer();
                ShowWindow(SW_SHOW);
            }
            else
            {
                StopAutoCloseTimer();
                ShowWindow(SW_HIDE);

                if (m_onCloseHandler)
                {
                    EventArgs args;
                    m_onCloseHandler(args);
                }
            }

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = m_bOpen;
                m_onOpenChangeHandler(args);
            }

            InvalidateVisual();
        }
    }

    void CRadixToast::Open()
    {
        SetOpen(true);
    }

    void CRadixToast::Close()
    {
        SetOpen(false);

        if (m_pViewport)
        {
            m_pViewport->RemoveToast(this);
        }
    }

    void CRadixToast::SetType(ToastType type)
    {
        if (m_type != type)
        {
            m_type = type;
            InvalidateVisual();
        }
    }

    void CRadixToast::SetTitle(CRadixToastTitle* pTitle)
    {
        m_pTitle = pTitle;
    }

    void CRadixToast::SetDescription(CRadixToastDescription* pDescription)
    {
        m_pDescription = pDescription;
    }

    void CRadixToast::SetAction(CRadixToastAction* pAction)
    {
        m_pAction = pAction;
        if (m_pAction)
        {
            m_pAction->SetToast(this);
        }
    }

    void CRadixToast::SetCloseButton(CRadixToastClose* pClose)
    {
        m_pCloseButton = pClose;
        if (m_pCloseButton)
        {
            m_pCloseButton->SetToast(this);
        }
    }

    Color CRadixToast::GetTypeColor() const
    {
        switch (m_type)
        {
        case ToastType::Success:
            return Colors::Green::Green9;
        case ToastType::Error:
            return Colors::Red::Red9;
        case ToastType::Warning:
            return Colors::Yellow::Yellow9;
        case ToastType::Info:
            return Colors::Blue::Blue9;
        default:
            return m_pTheme->GetBorderColor();
        }
    }

    void CRadixToast::StartAutoCloseTimer()
    {
        if (m_duration > 0 && ::IsWindow(m_hWnd))
        {
            SetTimer(TIMER_AUTO_CLOSE, m_duration, nullptr);
        }
    }

    void CRadixToast::StopAutoCloseTimer()
    {
        if (::IsWindow(m_hWnd))
        {
            KillTimer(TIMER_AUTO_CLOSE);
        }
    }

    void CRadixToast::OnTimer(UINT_PTR nIDEvent)
    {
        if (nIDEvent == TIMER_AUTO_CLOSE)
        {
            Close();
        }
        else
        {
            CRadixComponent::OnTimer(nIDEvent);
        }
    }

    void CRadixToast::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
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

        // 왼쪽 타입 표시선
        Color typeColor = GetTypeColor();
        ID2D1SolidColorBrush* pTypeBrush = GetCachedBrush(typeColor);
        if (pTypeBrush)
        {
            D2D1_RECT_F lineRect = D2D1::RectF(
                bounds.left, bounds.top + m_cornerRadius.TopLeft,
                bounds.left + 3, bounds.bottom - m_cornerRadius.BottomLeft);
            pRenderTarget->FillRectangle(lineRect, pTypeBrush);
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

    void CRadixToast::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트들이 렌더링
    }

    D2D1_SIZE_F CRadixToast::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float width = 320;
        float height = m_padding.Top + m_padding.Bottom;

        if (m_pTitle)
        {
            m_pTitle->Measure(D2D1::SizeF(width - m_padding.Left - m_padding.Right - 24, 1000));
            height += m_pTitle->GetDesiredSize().height;
        }

        if (m_pDescription)
        {
            m_pDescription->Measure(D2D1::SizeF(width - m_padding.Left - m_padding.Right - 24, 1000));
            height += m_pDescription->GetDesiredSize().height + Tokens::Space::XS;
        }

        if (m_pAction)
        {
            m_pAction->Measure(availableSize);
            height += m_pAction->GetDesiredSize().height + Tokens::Space::SM;
        }

        return D2D1::SizeF(width, max(height, 60.0f));
    }

    void CRadixToast::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top + m_padding.Top;
        float contentWidth = (finalRect.right - finalRect.left) - m_padding.Left - m_padding.Right - 24;

        if (m_pTitle)
        {
            D2D1_SIZE_F size = m_pTitle->GetDesiredSize();
            m_pTitle->Arrange(D2D1::RectF(
                finalRect.left + m_padding.Left,
                y,
                finalRect.left + m_padding.Left + contentWidth,
                y + size.height));
            y += size.height + Tokens::Space::XS;
        }

        if (m_pDescription)
        {
            D2D1_SIZE_F size = m_pDescription->GetDesiredSize();
            m_pDescription->Arrange(D2D1::RectF(
                finalRect.left + m_padding.Left,
                y,
                finalRect.left + m_padding.Left + contentWidth,
                y + size.height));
            y += size.height + Tokens::Space::SM;
        }

        if (m_pAction)
        {
            D2D1_SIZE_F size = m_pAction->GetDesiredSize();
            m_pAction->Arrange(D2D1::RectF(
                finalRect.left + m_padding.Left,
                y,
                finalRect.left + m_padding.Left + size.width,
                y + size.height));
        }

        if (m_pCloseButton)
        {
            D2D1_SIZE_F size = m_pCloseButton->GetDesiredSize();
            m_pCloseButton->Arrange(D2D1::RectF(
                finalRect.right - m_padding.Right - size.width,
                finalRect.top + m_padding.Top,
                finalRect.right - m_padding.Right,
                finalRect.top + m_padding.Top + size.height));
        }
    }

    // CRadixToastViewport
    IMPLEMENT_DYNAMIC(CRadixToastViewport, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixToastViewport, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixToastViewport::CRadixToastViewport()
        : m_position(ToastPosition::BottomRight)
        , m_hotkey(VK_F8)
        , m_bNewestOnTop(true)
        , m_maxToasts(5)
        , m_gap(Tokens::Space::SM)
    {
        m_bFocusable = false;
        m_accessibleRole = L"region";
        m_accessibleName = L"Notifications";
    }

    CRadixToastViewport::~CRadixToastViewport()
    {
        m_toasts.clear();
    }

    void CRadixToastViewport::SetPosition(ToastPosition position)
    {
        if (m_position != position)
        {
            m_position = position;
            UpdateLayout();
        }
    }

    void CRadixToastViewport::AddToast(CRadixToast* pToast)
    {
        if (!pToast)
            return;

        pToast->SetViewport(this);

        if (m_bNewestOnTop)
        {
            m_toasts.insert(m_toasts.begin(), pToast);
        }
        else
        {
            m_toasts.push_back(pToast);
        }

        // 최대 개수 초과 시 오래된 것 제거
        while (m_toasts.size() > static_cast<size_t>(m_maxToasts))
        {
            CRadixToast* pOld = m_bNewestOnTop ? m_toasts.back() : m_toasts.front();
            if (pOld)
            {
                pOld->Close();
            }
        }

        UpdateLayout();
    }

    void CRadixToastViewport::RemoveToast(CRadixToast* pToast)
    {
        if (!pToast)
            return;

        m_toasts.erase(std::remove(m_toasts.begin(), m_toasts.end(), pToast), m_toasts.end());
        UpdateLayout();
    }

    CRadixToast* CRadixToastViewport::ShowToast(const ToastData& data)
    {
        CRadixToast* pToast = new CRadixToast();
        pToast->SetType(data.Type);
        pToast->SetDuration(data.Duration);

        if (!data.Title.empty())
        {
            CRadixToastTitle* pTitle = new CRadixToastTitle();
            pTitle->SetText(data.Title);
            pToast->SetTitle(pTitle);
        }

        if (!data.Description.empty())
        {
            CRadixToastDescription* pDesc = new CRadixToastDescription();
            pDesc->SetText(data.Description);
            pToast->SetDescription(pDesc);
        }

        if (data.Closable)
        {
            CRadixToastClose* pClose = new CRadixToastClose();
            pToast->SetCloseButton(pClose);
        }

        AddToast(pToast);
        pToast->Open();

        return pToast;
    }

    void CRadixToastViewport::UpdateLayout()
    {
        InvalidateVisual();
    }

    void CRadixToastViewport::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Viewport 자체는 보이지 않음
    }

    D2D1_SIZE_F CRadixToastViewport::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float totalHeight = 0;
        float maxWidth = 0;

        for (auto* pToast : m_toasts)
        {
            if (pToast->IsOpen())
            {
                pToast->Measure(availableSize);
                D2D1_SIZE_F size = pToast->GetDesiredSize();
                maxWidth = max(maxWidth, size.width);
                totalHeight += size.height + m_gap;
            }
        }

        if (totalHeight > 0)
        {
            totalHeight -= m_gap; // 마지막 gap 제거
        }

        return D2D1::SizeF(maxWidth, totalHeight);
    }

    void CRadixToastViewport::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        float y = finalRect.top;

        for (auto* pToast : m_toasts)
        {
            if (pToast->IsOpen())
            {
                D2D1_SIZE_F size = pToast->GetDesiredSize();

                float x = finalRect.left;
                if (m_position == ToastPosition::TopCenter ||
                    m_position == ToastPosition::BottomCenter)
                {
                    x = finalRect.left + ((finalRect.right - finalRect.left) - size.width) / 2;
                }
                else if (m_position == ToastPosition::TopRight ||
                    m_position == ToastPosition::BottomRight)
                {
                    x = finalRect.right - size.width;
                }

                pToast->Arrange(D2D1::RectF(x, y, x + size.width, y + size.height));
                y += size.height + m_gap;
            }
        }
    }

    // CRadixToastProvider
    CRadixToastProvider& CRadixToastProvider::GetInstance()
    {
        static CRadixToastProvider instance;
        return instance;
    }

    void CRadixToastProvider::SetViewport(CRadixToastViewport* pViewport)
    {
        m_pViewport = pViewport;
    }

    CRadixToast* CRadixToastProvider::ShowToast(ToastType type, const std::wstring& title, const std::wstring& description)
    {
        if (!m_pViewport)
            return nullptr;

        ToastData data;
        data.Type = type;
        data.Title = title;
        data.Description = description;

        return m_pViewport->ShowToast(data);
    }

    CRadixToast* CRadixToastProvider::Toast(const std::wstring& title, const std::wstring& description)
    {
        return ShowToast(ToastType::Default, title, description);
    }

    CRadixToast* CRadixToastProvider::Success(const std::wstring& title, const std::wstring& description)
    {
        return ShowToast(ToastType::Success, title, description);
    }

    CRadixToast* CRadixToastProvider::Error(const std::wstring& title, const std::wstring& description)
    {
        return ShowToast(ToastType::Error, title, description);
    }

    CRadixToast* CRadixToastProvider::Warning(const std::wstring& title, const std::wstring& description)
    {
        return ShowToast(ToastType::Warning, title, description);
    }

    CRadixToast* CRadixToastProvider::Info(const std::wstring& title, const std::wstring& description)
    {
        return ShowToast(ToastType::Info, title, description);
    }

} // namespace Radix
