#include "pch.h"
#include "RadixDropdownMenu.h"

namespace Radix
{
    // CRadixDropdownMenuTrigger
    IMPLEMENT_DYNAMIC(CRadixDropdownMenuTrigger, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDropdownMenuTrigger, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixDropdownMenuTrigger::CRadixDropdownMenuTrigger()
        : m_pMenu(nullptr)
    {
        m_bFocusable = true;
        m_accessibleRole = L"button";
    }

    void CRadixDropdownMenuTrigger::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 자식 컴포넌트가 렌더링
    }

    D2D1_SIZE_F CRadixDropdownMenuTrigger::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return D2D1::SizeF(Tokens::Height::MD, Tokens::Height::MD);
    }

    void CRadixDropdownMenuTrigger::OnLButtonUp(UINT nFlags, CPoint point)
    {
        CRadixComponent::OnLButtonUp(nFlags, point);

        if (m_pMenu && m_bEnabled)
        {
            m_pMenu->Toggle();
        }
    }

    // CRadixDropdownMenuContent
    IMPLEMENT_DYNAMIC(CRadixDropdownMenuContent, CRadixMenuContent)

    BEGIN_MESSAGE_MAP(CRadixDropdownMenuContent, CRadixMenuContent)
    END_MESSAGE_MAP()

    CRadixDropdownMenuContent::CRadixDropdownMenuContent()
        : m_pMenu(nullptr)
    {
    }

    void CRadixDropdownMenuContent::CloseMenu()
    {
        CRadixMenuContent::CloseMenu();

        if (m_pMenu)
        {
            m_pMenu->Close();
        }
    }

    // CRadixDropdownMenu
    IMPLEMENT_DYNAMIC(CRadixDropdownMenu, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDropdownMenu, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixDropdownMenu::CRadixDropdownMenu()
        : m_bOpen(false)
        , m_bModal(true)
        , m_pTrigger(nullptr)
        , m_pContent(nullptr)
    {
        m_bFocusable = false;
    }

    CRadixDropdownMenu::~CRadixDropdownMenu()
    {
    }

    void CRadixDropdownMenu::SetOpen(bool open)
    {
        if (m_bOpen != open)
        {
            bool oldValue = m_bOpen;
            m_bOpen = open;

            if (m_bOpen)
            {
                UpdateContentPosition();
            }
            else if (m_pContent)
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

    void CRadixDropdownMenu::Open()
    {
        SetOpen(true);
    }

    void CRadixDropdownMenu::Close()
    {
        SetOpen(false);
    }

    void CRadixDropdownMenu::Toggle()
    {
        SetOpen(!m_bOpen);
    }

    void CRadixDropdownMenu::SetTrigger(CRadixDropdownMenuTrigger* pTrigger)
    {
        m_pTrigger = pTrigger;
        if (m_pTrigger)
        {
            m_pTrigger->SetDropdownMenu(this);
        }
    }

    void CRadixDropdownMenu::SetContent(CRadixDropdownMenuContent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            m_pContent->SetDropdownMenu(this);
        }
    }

    void CRadixDropdownMenu::UpdateContentPosition()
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

    void CRadixDropdownMenu::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // 트리거만 렌더링
    }

    D2D1_SIZE_F CRadixDropdownMenu::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Measure(availableSize);
            return m_pTrigger->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixDropdownMenu::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pTrigger)
        {
            m_pTrigger->Arrange(finalRect);
        }
    }

} // namespace Radix
