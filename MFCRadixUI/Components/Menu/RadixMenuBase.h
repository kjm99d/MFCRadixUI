#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixMenuContent;
    class CRadixMenuItem;
    class CRadixMenuSub;

    // 메뉴 아이템 타입
    enum class MenuItemType
    {
        Item,           // 일반 아이템
        CheckboxItem,   // 체크박스 아이템
        RadioItem,      // 라디오 아이템
        Separator,      // 구분선
        Label,          // 레이블
        Sub             // 서브메뉴
    };

    // 메뉴 위치
    enum class MenuSide
    {
        Top,
        Right,
        Bottom,
        Left
    };

    enum class MenuAlign
    {
        Start,
        Center,
        End
    };

    // 메뉴 아이템 기본 클래스
    class CRadixMenuItemBase : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenuItemBase)

    public:
        CRadixMenuItemBase();
        virtual ~CRadixMenuItemBase() = default;

        MenuItemType GetItemType() const { return m_itemType; }

        bool IsDisabled() const { return !m_bEnabled; }
        void SetDisabled(bool disabled) { SetEnabled(!disabled); }

        // 아이템 경계 (윈도우가 없으므로 별도 저장)
        D2D1_RECT_F GetBounds() const override { return m_itemBounds; }
        void SetItemBounds(const D2D1_RECT_F& bounds) { m_itemBounds = bounds; }

    protected:
        void ArrangeOverride(D2D1_RECT_F finalRect) override { m_itemBounds = finalRect; }

        MenuItemType m_itemType;
        D2D1_RECT_F m_itemBounds;

        DECLARE_MESSAGE_MAP()
    };

    // 메뉴 아이템 - 일반
    class CRadixMenuItem : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuItem)

    public:
        CRadixMenuItem();
        virtual ~CRadixMenuItem() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        std::wstring GetShortcut() const { return m_shortcut; }
        void SetShortcut(const std::wstring& shortcut);

        void SetOnSelect(EventHandler<EventArgs> handler) { m_onSelectHandler = handler; }
        EventHandler<EventArgs> GetOnSelectHandler() const { return m_onSelectHandler; }

        void SetMenuContent(CRadixMenuContent* pContent) { m_pMenuContent = pContent; }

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
        std::wstring m_shortcut;
        CRadixMenuContent* m_pMenuContent;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<EventArgs> m_onSelectHandler;
    };

    // 메뉴 체크박스 아이템
    class CRadixMenuCheckboxItem : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuCheckboxItem)

    public:
        CRadixMenuCheckboxItem();
        virtual ~CRadixMenuCheckboxItem() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsChecked() const { return m_bChecked; }
        void SetChecked(bool checked);

        void SetOnCheckedChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onCheckedChangeHandler = handler;
        }
        EventHandler<ValueChangedEventArgs<bool>> GetOnCheckedChangeHandler() const { return m_onCheckedChangeHandler; }

        void SetMenuContent(CRadixMenuContent* pContent) { m_pMenuContent = pContent; }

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
        bool m_bChecked;
        CRadixMenuContent* m_pMenuContent;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
        EventHandler<ValueChangedEventArgs<bool>> m_onCheckedChangeHandler;

        void DrawCheckmark(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // 메뉴 라디오 아이템
    class CRadixMenuRadioItem : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuRadioItem)

    public:
        CRadixMenuRadioItem();
        virtual ~CRadixMenuRadioItem() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        bool IsChecked() const { return m_bChecked; }
        void SetChecked(bool checked);

        void SetMenuContent(CRadixMenuContent* pContent) { m_pMenuContent = pContent; }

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
        std::wstring m_value;
        bool m_bChecked;
        CRadixMenuContent* m_pMenuContent;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        void DrawRadioDot(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // 메뉴 라디오 그룹
    class CRadixMenuRadioGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenuRadioGroup)

    public:
        CRadixMenuRadioGroup();
        virtual ~CRadixMenuRadioGroup() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        void AddItem(CRadixMenuRadioItem* pItem);
        void RemoveItem(CRadixMenuRadioItem* pItem);

        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        void OnItemSelected(CRadixMenuRadioItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::vector<CRadixMenuRadioItem*> m_items;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;
    };

    // 메뉴 구분선
    class CRadixMenuSeparator : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuSeparator)

    public:
        CRadixMenuSeparator();
        virtual ~CRadixMenuSeparator() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // 메뉴 레이블
    class CRadixMenuLabel : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuLabel)

    public:
        CRadixMenuLabel();
        virtual ~CRadixMenuLabel() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // 메뉴 그룹
    class CRadixMenuGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenuGroup)

    public:
        CRadixMenuGroup();
        virtual ~CRadixMenuGroup() = default;

        void AddItem(CRadixMenuItemBase* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixMenuItemBase*> m_items;
    };

    // 메뉴 컨텐츠 - 실제 메뉴 표시 영역
    class CRadixMenuContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenuContent)

    public:
        CRadixMenuContent();
        virtual ~CRadixMenuContent();

        MenuSide GetSide() const { return m_side; }
        void SetSide(MenuSide side) { m_side = side; }

        MenuAlign GetAlign() const { return m_align; }
        void SetAlign(MenuAlign align) { m_align = align; }

        int GetSideOffset() const { return m_sideOffset; }
        void SetSideOffset(int offset) { m_sideOffset = offset; }

        void AddItem(CRadixMenuItemBase* pItem);

        void Show(CRect anchorRect, CWnd* pParent);
        void Hide();

        // 메뉴를 닫을 때 호출
        virtual void CloseMenu();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnKillFocus(CWnd* pNewWnd);
        afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    protected:
        MenuSide m_side;
        MenuAlign m_align;
        int m_sideOffset;
        std::vector<CRadixMenuItemBase*> m_items;
        int m_focusedIndex;
        int m_hoveredIndex;

        CPoint CalculatePosition(CRect anchorRect, D2D1_SIZE_F contentSize);
        void FocusNextItem(int direction);
        int HitTestItem(CPoint point);
    };

    // 서브메뉴 트리거
    class CRadixMenuSubTrigger : public CRadixMenuItemBase
    {
        DECLARE_DYNAMIC(CRadixMenuSubTrigger)

    public:
        CRadixMenuSubTrigger();
        virtual ~CRadixMenuSubTrigger() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetSubMenu(CRadixMenuSub* pSubMenu) { m_pSubMenu = pSubMenu; }
        void SetMenuContent(CRadixMenuContent* pContent) { m_pMenuContent = pContent; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixMenuSub* m_pSubMenu;
        CRadixMenuContent* m_pMenuContent;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        static const UINT_PTR TIMER_OPEN_SUBMENU = 1;

        void DrawArrow(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // 서브메뉴 컨텐츠
    class CRadixMenuSubContent : public CRadixMenuContent
    {
        DECLARE_DYNAMIC(CRadixMenuSubContent)

    public:
        CRadixMenuSubContent();
        virtual ~CRadixMenuSubContent() = default;

        void SetParentMenu(CRadixMenuContent* pParent) { m_pParentMenu = pParent; }

        void CloseMenu() override;

    protected:
        DECLARE_MESSAGE_MAP()

    private:
        CRadixMenuContent* m_pParentMenu;
    };

    // 서브메뉴
    class CRadixMenuSub : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixMenuSub)

    public:
        CRadixMenuSub();
        virtual ~CRadixMenuSub() = default;

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        void SetTrigger(CRadixMenuSubTrigger* pTrigger);
        void SetContent(CRadixMenuSubContent* pContent);

        CRadixMenuSubTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixMenuSubContent* GetContent() const { return m_pContent; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        CRadixMenuSubTrigger* m_pTrigger;
        CRadixMenuSubContent* m_pContent;

        void UpdateContentPosition();
    };

} // namespace Radix
