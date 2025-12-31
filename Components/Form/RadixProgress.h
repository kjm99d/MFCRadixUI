#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Progress 컴포넌트 - 진행률 표시
    // https://www.radix-ui.com/primitives/docs/components/progress
    class CRadixProgress : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixProgress)

    public:
        CRadixProgress();
        virtual ~CRadixProgress() = default;

        // 값 (0-100 또는 사용자 정의 범위)
        double GetValue() const { return m_value; }
        void SetValue(double value);

        double GetMaxValue() const { return m_maxValue; }
        void SetMaxValue(double value);

        // 불확정 상태 (로딩 애니메이션)
        bool IsIndeterminate() const { return m_bIndeterminate; }
        void SetIndeterminate(bool indeterminate);

        // 크기
        Size GetSize() const { return m_size; }
        void SetSize(Size size);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        double m_value;
        double m_maxValue;
        bool m_bIndeterminate;
        Size m_size;

        float GetTrackHeight() const;
        Color GetTrackColor() const;
        Color GetIndicatorColor() const;
    };

} // namespace Radix
