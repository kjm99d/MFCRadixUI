#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Collapsible Trigger - 펼침/접힘 트리거 버튼
    class CRadixCollapsibleTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixCollapsibleTrigger)

    public:
        CRadixCollapsibleTrigger();
        virtual ~CRadixCollapsibleTrigger() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);

        void SetOnToggle(EventHandler<EventArgs> handler) { m_onToggleHandler = handler; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        bool m_bOpen;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onToggleHandler;

        void DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // Collapsible Content - 접힐 수 있는 콘텐츠 영역
    class CRadixCollapsibleContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixCollapsibleContent)

    public:
        CRadixCollapsibleContent();
        virtual ~CRadixCollapsibleContent() = default;

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
    };

    // Collapsible 컴포넌트 - 펼침/접힘 가능한 컨테이너
    // https://www.radix-ui.com/primitives/docs/components/collapsible
    class CRadixCollapsible : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixCollapsible)

    public:
        CRadixCollapsible();
        virtual ~CRadixCollapsible() = default;

        // 열림/닫힘 상태
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);

        // 기본 열림 상태
        void SetDefaultOpen(bool defaultOpen) { m_bDefaultOpen = defaultOpen; }

        // 비활성화
        bool IsDisabled() const { return !m_bEnabled; }
        void SetDisabled(bool disabled) { SetEnabled(!disabled); }

        // 이벤트
        void SetOnOpenChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onOpenChangeHandler = handler;
        }

        // 하위 컴포넌트 설정
        void SetTrigger(CRadixCollapsibleTrigger* pTrigger);
        void SetContent(CRadixCollapsibleContent* pContent);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        bool m_bDefaultOpen;
        CRadixCollapsibleTrigger* m_pTrigger;
        CRadixCollapsibleContent* m_pContent;
        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;

        void OnTriggerToggle();
    };

} // namespace Radix
