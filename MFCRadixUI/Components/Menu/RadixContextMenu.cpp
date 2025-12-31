#include "pch.h"
#include "RadixContextMenu.h"

namespace Radix
{
    // CRadixContextMenuTrigger
    IMPLEMENT_DYNAMIC(CRadixContextMenuTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixContextMenuTrigger, CRadixComponent)
        ON_WM_RBUTTONUP()
        ON_WM_CONTEXTMENU()
    END_MESSAGE_MAP()

    CRadixContextMenuTrigger::CRadixContextMenuTrigger()
        : m_pMenu(nullptr)
        , m_bContextMenuDisabled(false)
    {
        m_bFocusable = false;
    }

    void CRadixContextMenuTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트가 렌더링
    }

    D2D1_SIZE_F CRadixContextMenuTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 트리거는 가용 공간 전체 사용
        return availableSize;
    }

    void CRadixContextMenuTrigger::OnRButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnRButtonUp(nFlags, point);

        if (m_pMenu && !m_bContextMenuDisabled && m_bEnabled)
        {
            ClientToScreen(&point);
            m_lastContextPoint = point;
            m_pMenu->ShowAt(point);
        }
    }

    void CRadixContextMenuTrigger::OnContextMenu(CWnd* pWnd, CPoint point)
    {
        // 기본 컨텍스트 메뉴 억제
        if (m_pMenu && !m_bContextMenuDisabled && m_bEnabled)
        {
            if (point.x == -1 && point.y == -1)
            {
                // 키보드로 호출된 경우
                CRect rect;
                GetWindowRect(&rect);
                point = rect.CenterPoint();
            }
            m_pMenu->ShowAt(point);
        }
    }

    // CRadixContextMenuContent
    IMPLEMENT_DYNAMIC(CRadixContextMenuContent, CRadixMenuContent)

    BEGIN_MESSAGE_MAP(CRadixContextMenuContent, CRadixMenuContent)
    END_MESSAGE_MAP()

    CRadixContextMenuContent::CRadixContextMenuContent()
        : m_pMenu(nullptr)
    {
    }

    void CRadixContextMenuContent::ShowAt(CPoint point, CWnd* pParent)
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

        // 화면 경계 체크
        int screenWidth = GetSystemMetrics(SM_CXSCREEN);
        int screenHeight = GetSystemMetrics(SM_CYSCREEN);

        int x = point.x;
        int y = point.y;

        // 오른쪽 경계 체크
        if (x + static_cast<int>(contentSize.width) > screenWidth)
        {
            x = screenWidth - static_cast<int>(contentSize.width);
        }

        // 아래쪽 경계 체크
        if (y + static_cast<int>(contentSize.height) > screenHeight)
        {
            y = screenHeight - static_cast<int>(contentSize.height);
        }

        // 왼쪽/위쪽 경계 체크
        if (x < 0) x = 0;
        if (y < 0) y = 0;

        // 팝업 윈도우로 생성
        if (!::IsWindow(m_hWnd))
        {
            DWORD dwStyle = WS_POPUP | WS_VISIBLE;
            DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

            CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
                L"", dwStyle,
                x, y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                pParent->GetSafeHwnd(), nullptr);
        }
        else
        {
            SetWindowPos(&CWnd::wndTopMost, x, y,
                static_cast<int>(contentSize.width),
                static_cast<int>(contentSize.height),
                SWP_SHOWWINDOW);
        }

        // 아이템 배치
        Arrange(D2D1::RectF(0, 0, contentSize.width, contentSize.height));

        SetFocus();
        m_focusedIndex = -1;
        FocusNextItem(1);
    }

    void CRadixContextMenuContent::CloseMenu()
    {
        CRadixMenuContent::CloseMenu();

        if (m_pMenu)
        {
            m_pMenu->Close();
        }
    }

    // CRadixContextMenu
    IMPLEMENT_DYNAMIC(CRadixContextMenu, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixContextMenu, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixContextMenu::CRadixContextMenu()
        : m_bOpen(false)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixContextMenu::~CRadixContextMenu()
    {
    }

    void CRadixContextMenu::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (!m_bOpen && m_pContent)
            {
                m_pContent->Hide();
            }

            if (m_onOpenChangeHandler)
            {
                ValueChangedEventArgs<bool> args;
                args.OldValue = oldValue;
                args.NewValue = m_bOpen;
                m_onOpenChangeHandler(args);
            }
        }
    }

    void CRadixContextMenu::Close()
    {
        SetOpen(false);
    }

    void CRadixContextMenu::ShowAt(CPoint point)
    {
        if (!m_pContent)
            return;

        CWnd* pParent = m_pTrigger ? m_pTrigger->GetParent() : AfxGetMainWnd();
        if (!pParent) pParent = AfxGetMainWnd();

        m_pContent->ShowAt(point, pParent);

        bool oldValue = m_bOpen;
        m_bOpen = true;

        if (m_onOpenChangeHandler && !oldValue)
        {
            ValueChangedEventArgs<bool> args;
            args.OldValue = false;
            args.NewValue = true;
            m_onOpenChangeHandler(args);
        }
    }

    void CRadixContextMenu::SetTrigger(CRadixContextMenuTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetContextMenu(this);
        }
    }

    void CRadixContextMenu::SetContent(CRadixContextMenuContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetContextMenu(this);
        }
    }

    void CRadixContextMenu::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링
    }

    D2D1_SIZE_F CRadixContextMenu::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixContextMenu::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
