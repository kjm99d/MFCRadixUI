#include "pch.h"
#include "RadixSlot.h"

namespace Radix
{
    IMPLEMENT_DYNAMIC(CRadixSlot, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixSlot, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixSlot::CRadixSlot()
        : m_pSlotChild(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"presentation";
    }

    void CRadixSlot::SetSlotChild(CRadixComponent* pChild)
    {
        // 이전 자식에서 슬롯 연결 해제
        if (m_pSlotChild)
        {
            ISlottable* pSlottable = dynamic_cast<ISlottable*>(m_pSlotChild);
            if (pSlottable)
            {
                pSlottable->OnUnslotted();
            }
        }

        m_pSlotChild = pChild;

        // 새 자식에 슬롯 연결
        if (m_pSlotChild)
        {
            ISlottable* pSlottable = dynamic_cast<ISlottable*>(m_pSlotChild);
            if (pSlottable)
            {
                pSlottable->OnSlotted(this);
            }

            MergeEventHandlers();
        }

        InvalidateVisual();
    }

    void CRadixSlot::SetSlotEnabled(bool enabled)
    {
        SetEnabled(enabled);
        if (m_pSlotChild)
        {
            m_pSlotChild->SetEnabled(enabled);
        }
    }

    void CRadixSlot::SetSlotVisible(bool visible)
    {
        SetVisible(visible);
        if (m_pSlotChild)
        {
            m_pSlotChild->SetVisible(visible);
        }
    }

    void CRadixSlot::MergeEventHandlers()
    {
        if (!m_pSlotChild)
            return;

        // 이벤트 핸들러 병합
        // 슬롯의 핸들러가 먼저 호출되고, 그 다음 자식의 핸들러가 호출됨
        // 여기서는 간단히 슬롯의 속성만 전달
    }

    void CRadixSlot::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // Slot 자체는 렌더링하지 않음
        // 자식 컴포넌트가 직접 렌더링
    }

    D2D1_SIZE_F CRadixSlot::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pSlotChild)
        {
            m_pSlotChild->Measure(availableSize);
            return m_pSlotChild->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixSlot::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pSlotChild)
        {
            m_pSlotChild->Arrange(finalRect);
        }
    }

} // namespace Radix
