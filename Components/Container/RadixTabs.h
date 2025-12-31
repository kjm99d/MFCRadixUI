#pragma once

#include "../../Core/Base/RadixComponent.h"
#include <vector>

namespace Radix
{
    // Forward declarations
    class CRadixTabs;

    // Tab Trigger - 탭 버튼
    class CRadixTabTrigger : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTabTrigger)

    public:
        CRadixTabTrigger();
        virtual ~CRadixTabTrigger() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        bool IsActive() const { return m_bActive; }
        void SetActive(bool active);

        void SetTabs(CRadixTabs* pTabs) { m_pTabs = pTabs; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_text;
        bool m_bActive;
        CRadixTabs* m_pTabs;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Tab Content - 탭 콘텐츠
    class CRadixTabContent : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTabContent)

    public:
        CRadixTabContent();
        virtual ~CRadixTabContent() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        bool IsActive() const { return m_bActive; }
        void SetActive(bool active);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        bool m_bActive;
    };

    // Tab List - 탭 트리거 컨테이너
    class CRadixTabList : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTabList)

    public:
        CRadixTabList();
        virtual ~CRadixTabList() = default;

        void AddTrigger(CRadixTabTrigger* pTrigger);
        void RemoveTrigger(CRadixTabTrigger* pTrigger);
        size_t GetTriggerCount() const { return m_triggers.size(); }
        CRadixTabTrigger* GetTrigger(size_t index) const;

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixTabTrigger*> m_triggers;
    };

    // Tabs 컴포넌트 - 탭 네비게이션
    // https://www.radix-ui.com/primitives/docs/components/tabs
    class CRadixTabs : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixTabs)

    public:
        CRadixTabs();
        virtual ~CRadixTabs() = default;

        // 현재 활성 탭
        std::wstring GetValue() const { return m_activeValue; }
        void SetValue(const std::wstring& value);

        // 기본 탭
        void SetDefaultValue(const std::wstring& value) { m_defaultValue = value; }

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        // 하위 컴포넌트
        void SetTabList(CRadixTabList* pList);
        void AddContent(CRadixTabContent* pContent);

        // 내부 사용
        void OnTriggerActivated(const std::wstring& value);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_activeValue;
        std::wstring m_defaultValue;
        Orientation m_orientation;
        CRadixTabList* m_pTabList;
        std::vector<CRadixTabContent*> m_contents;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;

        void UpdateActiveStates();
    };

} // namespace Radix
