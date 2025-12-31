#include "pch.h"
#include "RadixControl.h"

namespace Radix
{
    // CRadixControl
    IMPLEMENT_DYNAMIC(CRadixControl, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixControl, CRadixComponent)
        ON_WM_LBUTTONUP()
    END_MESSAGE_MAP()

    CRadixControl::CRadixControl()
        : m_size(Size::Medium)
        , m_variant(Variant::Default)
    {
    }

    CRadixControl::~CRadixControl()
    {
    }

    void CRadixControl::SetSize(Size size)
    {
        if (m_size != size)
        {
            m_size = size;
            InvalidateVisual();
        }
    }

    void CRadixControl::SetVariant(Variant variant)
    {
        if (m_variant != variant)
        {
            m_variant = variant;
            InvalidateVisual();
        }
    }

    void CRadixControl::OnClick()
    {
        if (m_onClickHandler)
        {
            ClickEventArgs args;
            args.X = 0;
            args.Y = 0;
            m_onClickHandler(args);
        }
    }

    bool CRadixControl::HitTest(CPoint point)
    {
        CRect rect;
        GetClientRect(&rect);
        return rect.PtInRect(point) != FALSE;
    }

    void CRadixControl::OnLButtonUp(UINT nFlags, CPoint point)
    {
        bool wasPressed = m_bPressed;

        CRadixComponent::OnLButtonUp(nFlags, point);

        if (wasPressed && m_bEnabled && HitTest(point))
        {
            OnClick();
        }
    }

    void CRadixControl::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (nChar == VK_SPACE || nChar == VK_RETURN)
        {
            if (m_bEnabled && !m_bPressed)
            {
                m_bPressed = true;
                OnPressedChanged(true);
                UpdateState();
            }
        }

        CRadixComponent::OnKeyDown(nChar, nRepCnt, nFlags);
    }

    void CRadixControl::OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags)
    {
        if (nChar == VK_SPACE || nChar == VK_RETURN)
        {
            if (m_bEnabled && m_bPressed)
            {
                m_bPressed = false;
                OnPressedChanged(false);
                UpdateState();
                OnClick();
            }
        }

        CRadixComponent::OnKeyUp(nChar, nRepCnt, nFlags);
    }

    // CRadixToggleable
    IMPLEMENT_DYNAMIC(CRadixToggleable, CRadixControl)

    BEGIN_MESSAGE_MAP(CRadixToggleable, CRadixControl)
    END_MESSAGE_MAP()

    CRadixToggleable::CRadixToggleable()
        : m_bChecked(false)
    {
    }

    void CRadixToggleable::SetChecked(bool checked)
    {
        if (m_bChecked != checked)
        {
            bool oldValue = m_bChecked;
            m_bChecked = checked;
            OnCheckedChanged(oldValue, checked);
            InvalidateVisual();
        }
    }

    void CRadixToggleable::OnCheckedChanged(bool oldValue, bool newValue)
    {
        if (m_onCheckedChangedHandler)
        {
            ValueChangedEventArgs<bool> args;
            args.OldValue = oldValue;
            args.NewValue = newValue;
            m_onCheckedChangedHandler(args);
        }
    }

    void CRadixToggleable::OnClick()
    {
        SetChecked(!m_bChecked);
        CRadixControl::OnClick();
    }

} // namespace Radix
