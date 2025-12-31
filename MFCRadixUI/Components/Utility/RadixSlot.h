#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Slot 컴포넌트 - 자식 컴포넌트 프록시
    // https://www.radix-ui.com/primitives/docs/utilities/slot
    //
    // Slot은 자식 컴포넌트의 프록시로 작동하여
    // props와 이벤트 핸들러를 자식에게 전달합니다.
    // 컴포넌트 합성(composition) 패턴을 지원합니다.
    class CRadixSlot : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSlot)

    public:
        CRadixSlot();
        virtual ~CRadixSlot() = default;

        // 슬롯 자식 설정
        void SetSlotChild(CRadixComponent* pChild);
        CRadixComponent* GetSlotChild() const { return m_pSlotChild; }

        // 이벤트 핸들러 병합
        void SetOnClick(EventHandler<EventArgs> handler) { m_onClickHandler = handler; }
        void SetOnFocus(EventHandler<EventArgs> handler) { m_onFocusHandler = handler; }
        void SetOnBlur(EventHandler<EventArgs> handler) { m_onBlurHandler = handler; }

        // 속성 전달
        void SetSlotEnabled(bool enabled);
        void SetSlotVisible(bool visible);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        CRadixComponent* m_pSlotChild;
        EventHandler<EventArgs> m_onClickHandler;
        EventHandler<EventArgs> m_onFocusHandler;
        EventHandler<EventArgs> m_onBlurHandler;

        void MergeEventHandlers();
    };

    // Slottable - 슬롯에 삽입 가능한 컴포넌트 표시 인터페이스
    // Slot의 자식으로 사용될 수 있는 컴포넌트는 이 인터페이스를 구현합니다.
    class ISlottable
    {
    public:
        virtual ~ISlottable() = default;

        // 슬롯에서 호출되는 콜백
        virtual void OnSlotted(CRadixSlot* pSlot) = 0;
        virtual void OnUnslotted() = 0;
    };

} // namespace Radix
