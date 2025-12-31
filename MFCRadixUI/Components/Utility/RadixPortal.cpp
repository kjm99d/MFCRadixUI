#include "pch.h"
#include "RadixPortal.h"

namespace Radix
{
    // CRadixPortalHost
    IMPLEMENT_DYNAMIC(CRadixPortalHost, CWnd)

    BEGIN_MESSAGE_MAP(CRadixPortalHost, CWnd)
        ON_WM_PAINT()
        ON_WM_SIZE()
    END_MESSAGE_MAP()

    CRadixPortalHost::CRadixPortalHost()
        : m_pContent(nullptr)
    {
    }

    CRadixPortalHost::~CRadixPortalHost()
    {
    }

    void CRadixPortalHost::SetContent(CRadixComponent* pContent)
    {
        m_pContent = pContent;
        if (GetSafeHwnd())
        {
            Invalidate();
        }
    }

    void CRadixPortalHost::OnPaint()
    {
        CPaintDC dc(this);
        // 실제 렌더링은 컨텐츠 컴포넌트가 수행
    }

    void CRadixPortalHost::OnSize(UINT nType, int cx, int cy)
    {
        CWnd::OnSize(nType, cx, cy);

        if (m_pContent)
        {
            m_pContent->Measure(D2D1::SizeF(static_cast<float>(cx), static_cast<float>(cy)));
            m_pContent->Arrange(D2D1::RectF(0, 0, static_cast<float>(cx), static_cast<float>(cy)));
        }
    }

    // CRadixPortal
    IMPLEMENT_DYNAMIC(CRadixPortal, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixPortal, CRadixComponent)
        ON_WM_DESTROY()
    END_MESSAGE_MAP()

    CRadixPortal::CRadixPortal()
        : m_pContainer(nullptr)
        , m_pContent(nullptr)
        , m_bOpen(false)
        , m_position(0, 0)
        , m_size(200, 100)
        , m_pPortalWindow(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"presentation";
    }

    CRadixPortal::~CRadixPortal()
    {
        DestroyPortalWindow();
    }

    void CRadixPortal::SetContainer(CWnd* pContainer)
    {
        m_pContainer = pContainer;
        if (m_bOpen)
        {
            UpdatePortalWindow();
        }
    }

    void CRadixPortal::SetContent(CRadixComponent* pContent)
    {
        m_pContent = pContent;
        if (m_pPortalWindow && m_pContent)
        {
            CRadixPortalHost* pHost = static_cast<CRadixPortalHost*>(m_pPortalWindow);
            pHost->SetContent(m_pContent);
        }
    }

    void CRadixPortal::Open()
    {
        if (!m_bOpen)
        {
            m_bOpen = true;
            CreatePortalWindow();
        }
    }

    void CRadixPortal::Close()
    {
        if (m_bOpen)
        {
            m_bOpen = false;
            DestroyPortalWindow();
        }
    }

    void CRadixPortal::SetPosition(int x, int y)
    {
        m_position.x = x;
        m_position.y = y;
        UpdatePortalWindow();
    }

    void CRadixPortal::SetPortalSize(int width, int height)
    {
        m_size.cx = width;
        m_size.cy = height;
        UpdatePortalWindow();
    }

    void CRadixPortal::CreatePortalWindow()
    {
        if (m_pPortalWindow)
            return;

        CRadixPortalHost* pHost = new CRadixPortalHost();

        DWORD dwStyle = WS_POPUP;
        DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_TOOLWINDOW;

        CWnd* pParent = m_pContainer ? m_pContainer : AfxGetMainWnd();

        pHost->CreateEx(dwExStyle, AfxRegisterWndClass(CS_DROPSHADOW),
            L"", dwStyle,
            m_position.x, m_position.y, m_size.cx, m_size.cy,
            pParent ? pParent->GetSafeHwnd() : nullptr, nullptr);

        if (m_pContent)
        {
            pHost->SetContent(m_pContent);

            // 컨텐츠를 포탈 윈도우의 자식으로 설정
            if (m_pContent->GetSafeHwnd())
            {
                m_pContent->SetParent(pHost);
            }
            else
            {
                m_pContent->Create(L"RadixComponent", L"", WS_CHILD | WS_VISIBLE,
                    CRect(0, 0, m_size.cx, m_size.cy), pHost, 0);
            }
        }

        pHost->ShowWindow(SW_SHOWNOACTIVATE);
        m_pPortalWindow = pHost;
    }

    void CRadixPortal::DestroyPortalWindow()
    {
        if (m_pPortalWindow)
        {
            // 컨텐츠를 원래 부모로 복원
            if (m_pContent && m_pContent->GetSafeHwnd())
            {
                m_pContent->ShowWindow(SW_HIDE);
            }

            m_pPortalWindow->DestroyWindow();
            delete m_pPortalWindow;
            m_pPortalWindow = nullptr;
        }
    }

    void CRadixPortal::UpdatePortalWindow()
    {
        if (m_pPortalWindow && m_pPortalWindow->GetSafeHwnd())
        {
            m_pPortalWindow->SetWindowPos(nullptr,
                m_position.x, m_position.y, m_size.cx, m_size.cy,
                SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }

    void CRadixPortal::OnDestroy()
    {
        DestroyPortalWindow();
        CRadixComponent::OnDestroy();
    }

    void CRadixPortal::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 포탈 자체는 렌더링하지 않음
        // 컨텐츠는 포탈 윈도우에서 렌더링됨
    }

    D2D1_SIZE_F CRadixPortal::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        // 포탈은 레이아웃에서 공간을 차지하지 않음
        return D2D1::SizeF(0, 0);
    }

    void CRadixPortal::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        // 컨텐츠는 포탈 윈도우에서 배치됨
    }

} // namespace Radix
