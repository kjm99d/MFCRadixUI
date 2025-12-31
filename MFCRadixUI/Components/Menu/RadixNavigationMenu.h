#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixNavigationMenu;
    class CRadixNavigationMenuItem;

    // NavigationMenu Trigger - 네비게이션 트리거
    class CRadixNavigationMenuTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuTrigger)

    public:
        CRadixNavigationMenuTrigger();
        virtual ~CRadixNavigationMenuTrigger() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetMenuItem(CRadixNavigationMenuItem* pItem) { m_pItem = pItem; }

        bool IsActive() const { return m_bActive; }
        void SetActive(bool active);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_text;
        CRadixNavigationMenuItem* m_pItem;
        bool m_bActive;
        bool m_bMouseTracking;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        static const UINT_PTR TIMER_OPEN_DELAY = 1;
        static const UINT_PTR TIMER_CLOSE_DELAY = 2;

        void DrawChevron(ID2D1RenderTarget* pRenderTarget, const D2D1_RECT_F& rect);
    };

    // NavigationMenu Content - 드롭다운 컨텐츠
    class CRadixNavigationMenuContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuContent)

    public:
        CRadixNavigationMenuContent();
        virtual ~CRadixNavigationMenuContent();

        void SetMenuItem(CRadixNavigationMenuItem* pItem) { m_pItem = pItem; }

        void Show(CRect anchorRect, CWnd* pParent);
        void Hide();

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        afx_msg void OnMouseMove(UINT nFlags, CPoint point);
        afx_msg void OnMouseLeave();
        afx_msg void OnTimer(UINT_PTR nIDEvent);

        DECLARE_MESSAGE_MAP()

    private:
        CRadixNavigationMenuItem* m_pItem;
        bool m_bMouseTracking;

        static const UINT_PTR TIMER_CLOSE_DELAY = 1;
    };

    // NavigationMenu Link - 링크 아이템
    class CRadixNavigationMenuLink : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuLink)

    public:
        CRadixNavigationMenuLink();
        virtual ~CRadixNavigationMenuLink() = default;

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        std::wstring GetDescription() const { return m_description; }
        void SetDescription(const std::wstring& description);

        std::wstring GetHref() const { return m_href; }
        void SetHref(const std::wstring& href) { m_href = href; }

        bool IsActive() const { return m_bLinkActive; }
        void SetLinkActive(bool active);

        void SetOnSelect(EventHandler<EventArgs> handler) { m_onSelectHandler = handler; }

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
        std::wstring m_description;
        std::wstring m_href;
        bool m_bLinkActive;
        ComPtr<IDWriteTextFormat> m_pTitleFormat;
        ComPtr<IDWriteTextFormat> m_pDescFormat;
        EventHandler<EventArgs> m_onSelectHandler;
    };

    // NavigationMenu Item - 개별 메뉴 아이템
    class CRadixNavigationMenuItem : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuItem)

    public:
        CRadixNavigationMenuItem();
        virtual ~CRadixNavigationMenuItem();

        bool IsOpen() const { return m_bOpen; }
        void SetOpen(bool open);
        void Open();
        void Close();

        void SetTrigger(CRadixNavigationMenuTrigger* pTrigger);
        void SetContent(CRadixNavigationMenuContent* pContent);
        void SetNavigationMenu(CRadixNavigationMenu* pMenu) { m_pMenu = pMenu; }

        CRadixNavigationMenuTrigger* GetTrigger() const { return m_pTrigger; }
        CRadixNavigationMenuContent* GetContent() const { return m_pContent; }
        CRadixNavigationMenu* GetNavigationMenu() const { return m_pMenu; }

        void AddLink(CRadixNavigationMenuLink* pLink);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        bool m_bOpen;
        CRadixNavigationMenuTrigger* m_pTrigger;
        CRadixNavigationMenuContent* m_pContent;
        CRadixNavigationMenu* m_pMenu;
        std::vector<CRadixNavigationMenuLink*> m_links;

        void UpdateContentPosition();
    };

    // NavigationMenu List - 메뉴 아이템들의 컨테이너
    class CRadixNavigationMenuList : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuList)

    public:
        CRadixNavigationMenuList();
        virtual ~CRadixNavigationMenuList() = default;

        void AddItem(CRadixNavigationMenuItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixNavigationMenuItem*> m_items;
    };

    // NavigationMenu Indicator - 활성 표시기
    class CRadixNavigationMenuIndicator : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuIndicator)

    public:
        CRadixNavigationMenuIndicator();
        virtual ~CRadixNavigationMenuIndicator() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // NavigationMenu Viewport - 컨텐츠 표시 영역
    class CRadixNavigationMenuViewport : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenuViewport)

    public:
        CRadixNavigationMenuViewport();
        virtual ~CRadixNavigationMenuViewport() = default;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()
    };

    // NavigationMenu 컴포넌트 - 네비게이션 메뉴
    // https://www.radix-ui.com/primitives/docs/components/navigation-menu
    class CRadixNavigationMenu : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixNavigationMenu)

    public:
        CRadixNavigationMenu();
        virtual ~CRadixNavigationMenu();

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 현재 열린 아이템
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value);

        // 딜레이
        int GetDelayDuration() const { return m_delayDuration; }
        void SetDelayDuration(int ms) { m_delayDuration = ms; }

        int GetSkipDelayDuration() const { return m_skipDelayDuration; }
        void SetSkipDelayDuration(int ms) { m_skipDelayDuration = ms; }

        // 하위 컴포넌트
        void SetList(CRadixNavigationMenuList* pList);
        void SetViewport(CRadixNavigationMenuViewport* pViewport);
        void SetIndicator(CRadixNavigationMenuIndicator* pIndicator);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        // 내부 사용
        void OnItemOpened(CRadixNavigationMenuItem* pItem);
        void OnItemClosed(CRadixNavigationMenuItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        Orientation m_orientation;
        std::wstring m_value;
        int m_delayDuration;
        int m_skipDelayDuration;

        CRadixNavigationMenuList* m_pList;
        CRadixNavigationMenuViewport* m_pViewport;
        CRadixNavigationMenuIndicator* m_pIndicator;

        CRadixNavigationMenuItem* m_pActiveItem;

        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;
    };

} // namespace Radix
