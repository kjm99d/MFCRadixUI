#pragma once

#include "../../Core/Base/RadixControl.h"
#include <vector>

namespace Radix
{
    // Forward declaration
    class CRadixToggleGroup;

    // Toggle Group Item
    class CRadixToggleGroupItem : public CRadixToggleable
    {
        DECLARE_DYNAMIC(CRadixToggleGroupItem)

    public:
        CRadixToggleGroupItem();
        virtual ~CRadixToggleGroupItem() = default;

        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        std::wstring GetText() const { return m_text; }
        void SetText(const std::wstring& text);

        void SetToggleGroup(CRadixToggleGroup* pGroup) { m_pGroup = pGroup; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;
        void OnClick() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_text;
        CRadixToggleGroup* m_pGroup;
        ComPtr<IDWriteTextFormat> m_pTextFormat;

        Color GetBackgroundColor() const;
        Color GetTextColor() const;
    };

    // Toggle Group Type
    enum class ToggleGroupType
    {
        Single,     // 하나만 선택
        Multiple    // 여러 개 선택 가능
    };

    // Toggle Group 컴포넌트
    // https://www.radix-ui.com/primitives/docs/components/toggle-group
    class CRadixToggleGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixToggleGroup)

    public:
        CRadixToggleGroup();
        virtual ~CRadixToggleGroup() = default;

        // 타입
        ToggleGroupType GetType() const { return m_type; }
        void SetType(ToggleGroupType type) { m_type = type; }

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 현재 값 (single 모드)
        std::wstring GetValue() const;
        void SetValue(const std::wstring& value);

        // 현재 값들 (multiple 모드)
        std::vector<std::wstring> GetValues() const;
        void SetValues(const std::vector<std::wstring>& values);

        // 아이템 관리
        void AddItem(CRadixToggleGroupItem* pItem);
        void RemoveItem(CRadixToggleGroupItem* pItem);

        // 이벤트
        void SetOnValueChange(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangeHandler = handler;
        }

        // 내부 사용
        void OnItemToggled(CRadixToggleGroupItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        ToggleGroupType m_type;
        Orientation m_orientation;
        std::vector<CRadixToggleGroupItem*> m_items;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangeHandler;
    };

} // namespace Radix
