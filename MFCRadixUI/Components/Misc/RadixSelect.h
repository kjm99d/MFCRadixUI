#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixSelect;
    class CRadixSelectContent;

    // Select Item 데이터
    struct SelectItem
    {
        std::wstring value;
        std::wstring text;
        std::wstring description;
        bool disabled;

        SelectItem() : disabled(false) {}
        SelectItem(const std::wstring& v, const std::wstring& t)
            : value(v), text(t), disabled(false) {}
    };

    // Select Trigger - 선택 트리거 버튼
    class CRadixSelectTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectTrigger)

    public:
        CRadixSelectTrigger();
        virtual ~CRadixSelectTrigger() = default;

        void SetSelect(CRadixSelect* pSelect) { m_pSelect = pSelect; }

        std::wstring GetPlaceholder() const { return m_placeholder; }
        void SetPlaceholder(const std::wstring& placeholder);

        void UpdateDisplayText(const std::wstring& text);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixSelect* m_pSelect;
        std::wstring m_placeholder;
        std::wstring m_displayText;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        void DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // Select Value - 선택된 값 표시
    class CRadixSelectValue : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectValue)

    public:
        CRadixSelectValue();
        virtual ~CRadixSelectValue() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
    };

    // Select Icon - 아이콘
    class CRadixSelectIcon : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectIcon)

    public:
        CRadixSelectIcon();
        virtual ~CRadixSelectIcon() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // Select Content - 드롭다운 컨텐츠
    class CRadixSelectContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectContent)

    public:
        CRadixSelectContent();
        virtual ~CRadixSelectContent();

        void SetSelect(CRadixSelect* pSelect) { m_pSelect = pSelect; }

        void Show(CRect anchorRect, CWnd* pParent);
        void Hide();

        int GetHighlightedIndex() const { return m_highlightedIndex; }
        void SetHighlightedIndex(int index);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
        afx_msg void OnKillFocus(CWnd* pNewWnd);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixSelect* m_pSelect;
        int m_highlightedIndex;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        ComPtr<IDWriteTextFormat> m_pDescFormat;

        CRect GetItemRect(int index) const;
        int GetItemAtPoint(CPoint pt) const;
    };

    // Select Item - 선택 아이템
    class CRadixSelectItem : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectItem)

    public:
        CRadixSelectItem();
        virtual ~CRadixSelectItem() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsHighlighted() const { return m_bHighlighted; }
        void SetHighlighted(bool highlighted);

        bool IsSelected() const { return m_bSelected; }
        void SetSelected(bool selected);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_text;
        bool m_bHighlighted;
        bool m_bSelected;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Select Group - 아이템 그룹
    class CRadixSelectGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectGroup)

    public:
        CRadixSelectGroup();
        virtual ~CRadixSelectGroup() = default;

        std::wstring GetLabel() const { return m_label; }
        void SetLabel(const std::wstring& label);

        void AddItem(CRadixSelectItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_label;
        std::vector<CRadixSelectItem*> m_items;
        ComPtr<IDWriteTextFormat> m_pLabelFormat;
    };

    // Select Separator - 구분선
    class CRadixSelectSeparator : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelectSeparator)

    public:
        CRadixSelectSeparator();
        virtual ~CRadixSelectSeparator() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // Select 컴포넌트 - 드롭다운 선택
    // https://www.radix-ui.com/primitives/docs/components/select
    class CRadixSelect : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixSelect)

    public:
        CRadixSelect();
        virtual ~CRadixSelect();

        // 값
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        std::wstring GetDefaultValue() const { return m_defaultValue; }
        void SetDefaultValue(const std::wstring& value) { m_defaultValue = value; }

        // 상태
        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        // 아이템 관리
        void AddItem(const SelectItem& item);
        void RemoveItem(const std::wstring& value);
        void ClearItems();
        const std::vector<SelectItem>& GetItems() const { return m_items; }
        int GetItemCount() const { return static_cast<int>(m_items.size()); }
        const SelectItem* GetItemByValue(const std::wstring& value) const;
        int GetItemIndex(const std::wstring& value) const;

        // 하위 컴포넌트
        void SetTrigger(CRadixSelectTrigger* pTrigger);
        void SetContent(CRadixSelectContent* pContent);

        CRadixSelectTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixSelectContent* GetContent() const { return m_pContent; }

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        void SetOnOpenChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onOpenChangeHandler = handler;
        }

        // 내부 사용
        void SelectValue(const std::wstring& value);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_defaultValue;
        bool m_bOpen;

        std::vector<SelectItem> m_items;

        CRadixSelectTrigger* m_pTrigger;
        CRadixSelectContent* m_pContent;

        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;
        EventHandler<ValueChangedEventArgs<bool>> m_onOpenChangeHandler;

        void UpdateTriggerDisplay();
    };

} // namespace Radix
