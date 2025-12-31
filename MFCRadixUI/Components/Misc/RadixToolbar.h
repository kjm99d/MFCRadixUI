#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixToolbar;

    // Toolbar Button - 툴바 버튼
    class CRadixToolbarButton : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbarButton)

    public:
        CRadixToolbarButton();
        virtual ~CRadixToolbarButton() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsPressed() const { return m_bPressed; }
        void SetPressed(bool pressed);

        void SetOnClick(EventHandler<EventArgs> handler) { m_onClickHandler = handler; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        bool m_bPressed;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onClickHandler;
    };

    // Toolbar Separator - 구분선
    class CRadixToolbarSeparator : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbarSeparator)

    public:
        CRadixToolbarSeparator();
        virtual ~CRadixToolbarSeparator() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // Toolbar Link - 링크
    class CRadixToolbarLink : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbarLink)

    public:
        CRadixToolbarLink();
        virtual ~CRadixToolbarLink() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        std::wstring GetHref() const { return m_href; }
        void SetHref(const std::wstring& href) { m_href = href; }

        void SetOnClick(EventHandler<EventArgs> handler) { m_onClickHandler = handler; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        std::wstring m_href;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onClickHandler;
    };

    // Toolbar Toggle Group - 토글 그룹
    class CRadixToolbarToggleGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbarToggleGroup)

    public:
        CRadixToolbarToggleGroup();
        virtual ~CRadixToolbarToggleGroup() = default;

        // 단일/다중 선택
        bool IsSingleSelect() const { return m_bSingleSelect; }
        void SetSingleSelect(bool single) { m_bSingleSelect = single; }

        // 값 관리
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        std::vector<std::wstring> GetValues() const { return m_values; }
        void SetValues(const std::vector<std::wstring>& values);

        void AddItem(class CRadixToolbarToggleItem* pItem);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        // 내부 사용
        void OnItemToggled(class CRadixToolbarToggleItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bSingleSelect;
        std::wstring m_value;
        std::vector<std::wstring> m_values;
        std::vector<class CRadixToolbarToggleItem*> m_items;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;

        void UpdateItemStates();
    };

    // Toolbar Toggle Item - 토글 아이템
    class CRadixToolbarToggleItem : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbarToggleItem)

    public:
        CRadixToolbarToggleItem();
        virtual ~CRadixToolbarToggleItem() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsOn() const { return m_bOn; }
        void SetOn(bool on);

        void SetToggleGroup(CRadixToolbarToggleGroup* pGroup) { m_pGroup = pGroup; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_text;
        bool m_bOn;
        CRadixToolbarToggleGroup* m_pGroup;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Toolbar 컴포넌트 - 수평 툴바
    // https://www.radix-ui.com/primitives/docs/components/toolbar
    class CRadixToolbar : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToolbar)

    public:
        CRadixToolbar();
        virtual ~CRadixToolbar();

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 아이템 관리
        void AddButton(CRadixToolbarButton* pButton);
        void AddSeparator(CRadixToolbarSeparator* pSeparator);
        void AddLink(CRadixToolbarLink* pLink);
        void AddToggleGroup(CRadixToolbarToggleGroup* pGroup);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);

        DECLARE_MESSAGE_MAP()

    private:
        Orientation m_orientation;
        std::vector<CRadixComponent*> m_items;
        int m_focusedIndex;

        void NavigateNext();
        void NavigatePrev();
    };

} // namespace Radix
