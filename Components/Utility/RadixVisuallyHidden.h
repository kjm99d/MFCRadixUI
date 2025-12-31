#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // VisuallyHidden 컴포넌트 - 시각적으로 숨기지만 스크린 리더에서 접근 가능
    // https://www.radix-ui.com/primitives/docs/utilities/visually-hidden
    //
    // 접근성을 위해 시각적으로는 숨기되 스크린 리더가 읽을 수 있도록
    // 컨텐츠를 유지합니다. 레이아웃에서 공간을 차지하지 않습니다.
    class CRadixVisuallyHidden : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixVisuallyHidden)

    public:
        CRadixVisuallyHidden();
        virtual ~CRadixVisuallyHidden() = default;

        // 컨텐츠 설정
        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        // 자식 컴포넌트
        void SetContent(CRadixComponent* pContent);
        CRadixComponent* GetContent() const { return m_pContent; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixComponent* m_pContent;
    };

} // namespace Radix
