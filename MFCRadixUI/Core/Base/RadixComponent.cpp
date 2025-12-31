#include "pch.h"
#include "RadixComponent.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixComponent, CWnd)

    BEGIN_MESSAGE_MAP(CRadixComponent, CWnd)
        ON_WM_PAINT()
        ON_WM_SIZE()
        ON_WM_MOUSEMOVE()
        ON_WM_MOUSELEAVE()
        ON_WM_LBUTTONDOWN()
        ON_WM_LBUTTONUP()
        ON_WM_SETFOCUS()
        ON_WM_KILLFOCUS()
        ON_WM_ERASEBKGND()
        ON_WM_KEYDOWN()
        ON_WM_KEYUP()
        ON_WM_TIMER()
        ON_WM_DESTROY()
        ON_MESSAGE(WM_MOUSELEAVE, &CRadixComponent::OnMouseLeaveMessage)
    END_MESSAGE_MAP()

    CRadixComponent::CRadixComponent()
        : m_state(ComponentState::Normal)
        , m_bEnabled(true)
        , m_bFocused(false)
        , m_bHovered(false)
        , m_bPressed(false)
        , m_bFocusable(true)
        , m_bVisible(true)
        , m_desiredSize{ 0, 0 }
        , m_pTheme(&CRadixTheme::GetDefault())
        , m_bMouseTracking(false)
        , m_bDeviceResourcesValid(false)
        , m_accessibleRole(L"component")
    {
    }

    CRadixComponent::~CRadixComponent()
    {
        DiscardDeviceResources();
    }

    BOOL CRadixComponent::Create(CWnd* pParentWnd, const CRect& rect, UINT nID)
    {
        // 윈도우 클래스 등록
        static CString className;
        if (className.IsEmpty())
        {
            className = AfxRegisterWndClass(
                CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS,
                ::LoadCursor(nullptr, IDC_ARROW),
                nullptr,
                nullptr);
        }

        DWORD dwStyle = WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;
        if (m_bFocusable)
        {
            dwStyle |= WS_TABSTOP;
        }

        return CWnd::Create(className, nullptr, dwStyle, rect, pParentWnd, nID);
    }

    // IRenderable
    void CRadixComponent::Render(ID2D1RenderTarget* pRenderTarget)
    {
        if (!pRenderTarget)
            return;

        // 템플릿 메서드 패턴 - 렌더링 순서 정의
        OnRenderBackground(pRenderTarget);
        OnRender(pRenderTarget);
        OnRenderBorder(pRenderTarget);
        OnRenderForeground(pRenderTarget);
        OnRenderOverlay(pRenderTarget);
    }

    void CRadixComponent::InvalidateVisual()
    {
        if (m_hWnd)
        {
            Invalidate(FALSE);
        }

        for (auto* pObserver : m_observers)
        {
            pObserver->OnVisualInvalidated(this);
        }
    }

    // IInteractive
    void CRadixComponent::SetEnabled(bool enabled)
    {
        if (m_bEnabled != enabled)
        {
            m_bEnabled = enabled;
            UpdateState();
            OnEnabledChanged(enabled);
            InvalidateVisual();
        }
    }

    void CRadixComponent::SetFocus()
    {
        if (m_hWnd && m_bFocusable && m_bEnabled)
        {
            ::SetFocus(m_hWnd);
        }
    }

    void CRadixComponent::KillFocus()
    {
        if (m_hWnd && m_bFocused)
        {
            ::SetFocus(nullptr);
        }
    }

    // ILayoutable
    void CRadixComponent::Measure(D2D1_SIZE_F availableSize)
    {
        m_desiredSize = MeasureOverride(availableSize);
    }

    void CRadixComponent::Arrange(D2D1_RECT_F finalRect)
    {
        ArrangeOverride(finalRect);
    }

    D2D1_RECT_F CRadixComponent::GetBounds() const
    {
        CRect rect;
        if (m_hWnd)
        {
            GetClientRect(&rect);
        }
        return D2D1::RectF(
            static_cast<float>(rect.left),
            static_cast<float>(rect.top),
            static_cast<float>(rect.right),
            static_cast<float>(rect.bottom));
    }

    // IThemeable
    void CRadixComponent::SetTheme(ITheme* pTheme)
    {
        if (m_pTheme != pTheme)
        {
            m_pTheme = pTheme ? pTheme : &CRadixTheme::GetDefault();
            OnThemeChanged();
            InvalidateVisual();
        }
    }

    void CRadixComponent::OnThemeChanged()
    {
        // 브러시 캐시 초기화 (색상 변경됨)
        m_brushCache.clear();
    }

    // 상태 관리
    void CRadixComponent::UpdateState()
    {
        ComponentState oldState = m_state;

        if (!m_bEnabled)
        {
            m_state = ComponentState::Disabled;
        }
        else if (m_bPressed)
        {
            m_state = ComponentState::Pressed;
        }
        else if (m_bFocused)
        {
            m_state = ComponentState::Focused;
        }
        else if (m_bHovered)
        {
            m_state = ComponentState::Hovered;
        }
        else
        {
            m_state = ComponentState::Normal;
        }

        if (oldState != m_state)
        {
            OnStateChanged(oldState, m_state);
            NotifyObservers(m_state);
        }
    }

    void CRadixComponent::OnStateChanged(ComponentState oldState, ComponentState newState)
    {
        InvalidateVisual();
    }

    void CRadixComponent::NotifyObservers(ComponentState newState)
    {
        for (auto* pObserver : m_observers)
        {
            pObserver->OnStateChanged(this, newState);
        }
    }

    void CRadixComponent::AddObserver(IComponentObserver* pObserver)
    {
        if (pObserver)
        {
            m_observers.push_back(pObserver);
        }
    }

    void CRadixComponent::RemoveObserver(IComponentObserver* pObserver)
    {
        m_observers.erase(
            std::remove(m_observers.begin(), m_observers.end(), pObserver),
            m_observers.end());
    }

    // 가시성
    void CRadixComponent::SetVisible(bool visible)
    {
        if (m_bVisible != visible)
        {
            m_bVisible = visible;
            if (m_hWnd)
            {
                ShowWindow(visible ? SW_SHOW : SW_HIDE);
            }
            InvalidateVisual();
        }
    }

    // 자식 컴포넌트 관리
    void CRadixComponent::AddChild(CRadixComponent* pChild)
    {
        if (pChild)
        {
            m_children.push_back(pChild);
        }
    }

    void CRadixComponent::RemoveChild(CRadixComponent* pChild)
    {
        m_children.erase(
            std::remove(m_children.begin(), m_children.end(), pChild),
            m_children.end());
    }

    // 레이아웃
    D2D1_SIZE_F CRadixComponent::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 기본 구현 - 사용 가능한 크기 반환
        return availableSize;
    }

    void CRadixComponent::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 기본 구현 - MoveWindow 호출
        if (m_hWnd)
        {
            MoveWindow(
                static_cast<int>(finalRect.left),
                static_cast<int>(finalRect.top),
                static_cast<int>(finalRect.right - finalRect.left),
                static_cast<int>(finalRect.bottom - finalRect.top));
        }
    }

    D2D1_RECT_F CRadixComponent::GetContentRect() const
    {
        D2D1_RECT_F bounds = GetBounds();
        return D2D1::RectF(
            bounds.left + m_padding.Left,
            bounds.top + m_padding.Top,
            bounds.right - m_padding.Right,
            bounds.bottom - m_padding.Bottom);
    }

    // Direct2D 리소스
    HRESULT CRadixComponent::CreateDeviceResources()
    {
        if (m_bDeviceResourcesValid)
            return S_OK;

        HRESULT hr = CD2DFactory::GetInstance().CreateHwndRenderTarget(
            m_hWnd, m_pRenderTarget.GetAddressOf());

        if (SUCCEEDED(hr))
        {
            m_bDeviceResourcesValid = true;

            // 기본 텍스트 포맷 생성
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                m_pTheme->GetFontSize(Size::Medium),
                Tokens::FontWeight::Regular,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());
        }

        return hr;
    }

    void CRadixComponent::DiscardDeviceResources()
    {
        m_brushCache.clear();
        m_pTextFormat.Reset();
        m_pRenderTarget.Reset();
        m_bDeviceResourcesValid = false;
    }

    ID2D1SolidColorBrush* CRadixComponent::GetCachedBrush(const Color& color)
    {
        if (!m_pRenderTarget)
            return nullptr;

        // 색상을 UINT32로 변환하여 키로 사용
        UINT32 key = (static_cast<UINT32>(color.R * 255) << 24) |
                     (static_cast<UINT32>(color.G * 255) << 16) |
                     (static_cast<UINT32>(color.B * 255) << 8) |
                     static_cast<UINT32>(color.A * 255);

        auto it = m_brushCache.find(key);
        if (it != m_brushCache.end())
        {
            return it->second.Get();
        }

        ComPtr<ID2D1SolidColorBrush> pBrush;
        HRESULT hr = m_pRenderTarget->CreateSolidColorBrush(color.ToD2DColor(), pBrush.GetAddressOf());
        if (SUCCEEDED(hr))
        {
            m_brushCache[key] = pBrush;
            return pBrush.Get();
        }

        return nullptr;
    }

    // 기본 렌더링
    void CRadixComponent::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        // 기본 배경 - 서브클래스에서 오버라이드
    }

    void CRadixComponent::OnRenderBorder(ID2D1RenderTarget* pRenderTarget)
    {
        // 기본 테두리 - 서브클래스에서 오버라이드
    }

    // 메시지 핸들러
    void CRadixComponent::OnPaint()
    {
        CPaintDC dc(this);

        HRESULT hr = CreateDeviceResources();
        if (FAILED(hr))
            return;

        m_pRenderTarget->BeginDraw();
        m_pRenderTarget->Clear(m_pTheme->GetBackgroundColor().ToD2DColor());

        Render(m_pRenderTarget.Get());

        hr = m_pRenderTarget->EndDraw();
        if (hr == D2DERR_RECREATE_TARGET)
        {
            DiscardDeviceResources();
        }
    }

    void CRadixComponent::OnSize(UINT nType, int cx, int cy)
    {
        CWnd::OnSize(nType, cx, cy);

        if (m_pRenderTarget)
        {
            D2D1_SIZE_U size = D2D1::SizeU(cx, cy);
            m_pRenderTarget->Resize(size);
            InvalidateVisual();
        }
    }

    void CRadixComponent::OnMouseMove(UINT nFlags, CPoint point)
    {
        if (!m_bMouseTracking)
        {
            TRACKMOUSEEVENT tme = { sizeof(TRACKMOUSEEVENT) };
            tme.dwFlags = TME_LEAVE;
            tme.hwndTrack = m_hWnd;
            TrackMouseEvent(&tme);
            m_bMouseTracking = true;
        }

        if (!m_bHovered)
        {
            m_bHovered = true;
            OnHoverChanged(true);
            UpdateState();
        }

        CWnd::OnMouseMove(nFlags, point);
    }

    void CRadixComponent::OnMouseLeave()
    {
        m_bMouseTracking = false;
        if (m_bHovered)
        {
            m_bHovered = false;
            m_bPressed = false;
            OnHoverChanged(false);
            UpdateState();
        }

        CWnd::OnMouseLeave();
    }

    LRESULT CRadixComponent::OnMouseLeaveMessage(WPARAM wParam, LPARAM lParam)
    {
        OnMouseLeave();
        return 0;
    }

    void CRadixComponent::OnLButtonDown(UINT nFlags, CPoint point)
    {
        if (m_bEnabled)
        {
            m_bPressed = true;
            OnPressedChanged(true);
            UpdateState();
            SetCapture();

            if (m_bFocusable)
            {
                SetFocus();
            }
        }

        CWnd::OnLButtonDown(nFlags, point);
    }

    void CRadixComponent::OnLButtonUp(UINT nFlags, CPoint point)
    {
        if (m_bPressed)
        {
            ReleaseCapture();
            m_bPressed = false;
            OnPressedChanged(false);
            UpdateState();
        }

        CWnd::OnLButtonUp(nFlags, point);
    }

    void CRadixComponent::OnSetFocus(CWnd* pOldWnd)
    {
        CWnd::OnSetFocus(pOldWnd);

        m_bFocused = true;
        OnFocusChanged(true);
        UpdateState();
    }

    void CRadixComponent::OnKillFocus(CWnd* pNewWnd)
    {
        CWnd::OnKillFocus(pNewWnd);

        m_bFocused = false;
        m_bPressed = false;
        OnFocusChanged(false);
        UpdateState();
    }

    BOOL CRadixComponent::OnEraseBkgnd(CDC* pDC)
    {
        // Direct2D가 배경을 처리하므로 깜빡임 방지
        return TRUE;
    }

    void CRadixComponent::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        CWnd::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    void CRadixComponent::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        CWnd::OnKeyUp(nChar, nRepCnt, nFlags);
    }

    void CRadixComponent::OnTimer(UINT_PTR nIDEvent)
    {
        // 서브클래스에서 오버라이드
        CWnd::OnTimer(nIDEvent);
    }

    void CRadixComponent::OnDestroy()
    {
        // 리소스 정리
        DiscardDeviceResources();
        CWnd::OnDestroy();
    }

} // namespace Radix
