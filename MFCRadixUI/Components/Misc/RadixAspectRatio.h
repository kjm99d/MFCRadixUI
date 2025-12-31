#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // AspectRatio 컴포넌트 - 고정 비율 컨테이너
    // https://www.radix-ui.com/primitives/docs/components/aspect-ratio
    class CRadixAspectRatio : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAspectRatio)

    public:
        CRadixAspectRatio();
        virtual ~CRadixAspectRatio() = default;

        // 비율 (width / height)
        float GetRatio() const { return m_ratio; }
        void SetRatio(float ratio);

        // 일반적인 비율 설정
        void SetRatio16x9() { SetRatio(16.0f / 9.0f); }
        void SetRatio4x3() { SetRatio(4.0f / 3.0f); }
        void SetRatio1x1() { SetRatio(1.0f); }
        void SetRatio21x9() { SetRatio(21.0f / 9.0f); }

        // 자식 컴포넌트 설정
        void SetChild(CRadixComponent* pChild);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        float m_ratio;
        CRadixComponent* m_pChild;
    };

} // namespace Radix
