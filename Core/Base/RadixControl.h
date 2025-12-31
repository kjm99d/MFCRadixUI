#pragma once

#include "RadixComponent.h"

namespace Radix
{
    // 클릭 이벤트 인자
    struct ClickEventArgs : EventArgs
    {
        int X;
        int Y;
    };

    // 모든 상호작용 컨트롤의 기본 클래스
    // LSP 원칙 - CRadixComponent를 대체 가능
    class CRadixControl : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixControl)

    public:
        CRadixControl();
        virtual ~CRadixControl();

        // 클릭 이벤트
        void SetOnClick(EventHandler<ClickEventArgs> handler) { m_onClickHandler = handler; }

        // 크기
        Size GetSize() const { return m_size; }
        void SetSize(Size size);

        // 변형
        Variant GetVariant() const { return m_variant; }
        void SetVariant(Variant variant);

    protected:
        // 클릭 처리
        virtual void OnClick();
        virtual bool HitTest(CPoint point);

        // 키보드 이벤트 처리
        virtual void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags) override;
        virtual void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags) override;

        // 마우스 이벤트 처리
        afx_msg void OnLButtonUp(UINT nFlags, CPoint point);

        DECLARE_MESSAGE_MAP()

    protected:
        Size m_size;
        Variant m_variant;
        EventHandler<ClickEventArgs> m_onClickHandler;
    };

    // 토글 가능한 컨트롤의 기본 클래스
    class CRadixToggleable : public CRadixControl
    {
        DECLARE_DYNAMIC(CRadixToggleable)

    public:
        CRadixToggleable();
        virtual ~CRadixToggleable() = default;

        // 체크 상태
        bool IsChecked() const { return m_bChecked; }
        void SetChecked(bool checked);

        // 값 변경 이벤트
        void SetOnCheckedChanged(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onCheckedChangedHandler = handler;
        }

    protected:
        virtual void OnCheckedChanged(bool oldValue, bool newValue);
        virtual void OnClick() override;

    protected:
        bool m_bChecked;
        EventHandler<ValueChangedEventArgs<bool>> m_onCheckedChangedHandler;

        DECLARE_MESSAGE_MAP()
    };

    // 값을 가지는 컨트롤의 기본 클래스 (템플릿)
    template<typename T>
    class CRadixValueControl : public CRadixControl
    {
    public:
        CRadixValueControl() : m_value{}, m_minValue{}, m_maxValue{} {}
        virtual ~CRadixValueControl() = default;

        T GetValue() const { return m_value; }
        virtual void SetValue(T value)
        {
            if (m_value != value)
            {
                T oldValue = m_value;
                m_value = value;
                OnValueChanged(oldValue, value);
                InvalidateVisual();
            }
        }

        T GetMinValue() const { return m_minValue; }
        void SetMinValue(T value) { m_minValue = value; }

        T GetMaxValue() const { return m_maxValue; }
        void SetMaxValue(T value) { m_maxValue = value; }

        void SetOnValueChanged(EventHandler<ValueChangedEventArgs<T>> handler)
        {
            m_onValueChangedHandler = handler;
        }

    protected:
        virtual void OnValueChanged(T oldValue, T newValue)
        {
            if (m_onValueChangedHandler)
            {
                ValueChangedEventArgs<T> args;
                args.OldValue = oldValue;
                args.NewValue = newValue;
                m_onValueChangedHandler(args);
            }
        }

    protected:
        T m_value;
        T m_minValue;
        T m_maxValue;
        EventHandler<ValueChangedEventArgs<T>> m_onValueChangedHandler;
    };

} // namespace Radix
