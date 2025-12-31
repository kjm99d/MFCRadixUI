#pragma once

#include "../../Core/Base/RadixControl.h"
#include <vector>

namespace Radix
{
    // Forward declaration
    class CRadixRadioGroup;

    // RadioItem 컴포넌트 - 라디오 버튼 개별 아이템
    class CRadixRadioItem : public CRadixControl
    {
        DECLARE_DYNAMIC(CRadixRadioItem)

    public:
        CRadixRadioItem();
        virtual ~CRadixRadioItem() = default;

        // 값 (그룹 내에서 고유)
        std::wstring GetValue() const { return m_value; }
        void SetValue(const std::wstring& value) { m_value = value; }

        // 레이블
        std::wstring GetLabel() const { return m_label; }
        void SetLabel(const std::wstring& label);

        // 선택 상태
        bool IsSelected() const { return m_bSelected; }
        void SetSelected(bool selected);

        // 부모 그룹
        void SetRadioGroup(CRadixRadioGroup* pGroup) { m_pGroup = pGroup; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;
        void OnClick() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_value;
        std::wstring m_label;
        bool m_bSelected;
        CRadixRadioGroup* m_pGroup;
        ComPtr<IDWriteTextFormat> m_pRadioTextFormat;

        float GetCircleSize() const;
        Color GetCircleBackgroundColor() const;
        Color GetCircleBorderColor() const;
    };

    // RadioGroup 컴포넌트 - 라디오 버튼 그룹
    // https://www.radix-ui.com/primitives/docs/components/radio-group
    class CRadixRadioGroup : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixRadioGroup)

    public:
        CRadixRadioGroup();
        virtual ~CRadixRadioGroup();

        // 현재 선택된 값
        std::wstring GetValue() const { return m_selectedValue; }
        void SetValue(const std::wstring& value);

        // 방향
        Orientation GetOrientation() const { return m_orientation; }
        void SetOrientation(Orientation orientation);

        // 아이템 관리
        void AddItem(CRadixRadioItem* pItem);
        void RemoveItem(CRadixRadioItem* pItem);
        size_t GetItemCount() const { return m_items.size(); }
        CRadixRadioItem* GetItem(size_t index) const;

        // 이벤트
        void SetOnValueChanged(EventHandler<ValueChangedEventArgs<std::wstring>> handler)
        {
            m_onValueChangedHandler = handler;
        }

        // 내부 사용
        void OnItemSelected(CRadixRadioItem* pItem);

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        std::vector<CRadixRadioItem*> m_items;
        std::wstring m_selectedValue;
        Orientation m_orientation;
        EventHandler<ValueChangedEventArgs<std::wstring>> m_onValueChangedHandler;
    };

} // namespace Radix
