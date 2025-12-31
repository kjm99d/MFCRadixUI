#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // AccessibleIcon 컴포넌트 - 접근 가능한 아이콘
    // https://www.radix-ui.com/primitives/docs/utilities/accessible-icon
    //
    // 장식용 아이콘을 스크린 리더에서 숨기고
    // 접근 가능한 레이블을 제공합니다.
    class CRadixAccessibleIcon : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccessibleIcon)

    public:
        CRadixAccessibleIcon();
        virtual ~CRadixAccessibleIcon() = default;

        // 접근 가능한 레이블
        std::wstring GetLabel() const { return m_label; }
        void SetLabel(const std::wstring& label);

        // 아이콘 컨텐츠 (자식 컴포넌트로 아이콘 제공)
        void SetIcon(CRadixComponent* pIcon);
        CRadixComponent* GetIcon() const { return m_pIcon; }

        // 아이콘 크기
        float GetIconSize() const { return m_iconSize; }
        void SetIconSize(float size);

        // 아이콘 색상
        Color GetIconColor() const { return m_iconColor; }
        void SetIconColor(const Color& color);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_label;
        CRadixComponent* m_pIcon;
        float m_iconSize;
        Color m_iconColor;
    };

} // namespace Radix
