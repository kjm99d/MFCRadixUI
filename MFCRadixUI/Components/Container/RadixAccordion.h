#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixAccordion;

    // Accordion Item Header
    class CRadixAccordionHeader : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccordionHeader)

    public:
        CRadixAccordionHeader();
        virtual ~CRadixAccordionHeader() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // Accordion Item Trigger
    class CRadixAccordionTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccordionTrigger)

    public:
        CRadixAccordionTrigger();
        virtual ~CRadixAccordionTrigger() = default;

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

    // Accordion Item Content
    class CRadixAccordionContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccordionContent)

    public:
        CRadixAccordionContent();
        virtual ~CRadixAccordionContent() = default;

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
    };

    // Accordion Item - 개별 아이템
    class CRadixAccordionItem : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccordionItem)

    public:
        CRadixAccordionItem();
        virtual ~CRadixAccordionItem() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);

        void SetTrigger(CRadixAccordionTrigger* pTrigger);
        void SetContent(CRadixAccordionContent* pContent);

        void SetAccordion(CRadixAccordion* pAccordion) { m_pAccordion = pAccordion; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        bool m_bOpen;
        CRadixAccordionTrigger* m_pTrigger;
        CRadixAccordionContent* m_pContent;
        CRadixAccordion* m_pAccordion;

        void OnTriggerToggle();
    };

    // Accordion Type
    enum class AccordionType
    {
        Single,     // 하나만 열림
        Multiple    // 여러 개 열림 가능
    };

    // Accordion 컴포넌트
    // https://www.radix-ui.com/primitives/docs/components/accordion
    class CRadixAccordion : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAccordion)

    public:
        CRadixAccordion();
        virtual ~CRadixAccordion() = default;

        // 타입 (single/multiple)
        AccordionType GetType() const { return m_type; }
        void SetType(AccordionType type) { m_type = type; }

        // 접을 수 있음 (single 타입에서 모두 닫기 허용)
        bool IsCollapsible() const { return m_bCollapsible; }
        void SetCollapsible(bool collapsible) { m_bCollapsible = collapsible; }

        // 현재 열린 항목 (single 모드)
        std::wstring GetValue() const;
        void SetValue(const std::wstring& value);

        // 현재 열린 항목들 (multiple 모드)
        std::vector<std::wstring> GetValues() const;
        void SetValues(const std::vector<std::wstring>& values);

        // 아이템 관리
        void AddItem(CRadixAccordionItem* pItem);
        void RemoveItem(CRadixAccordionItem* pItem);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        // 내부 사용
        void OnItemToggled(CRadixAccordionItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        AccordionType m_type;
        bool m_bCollapsible;
        std::vector<CRadixAccordionItem*> m_items;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;
    };

} // namespace Radix
