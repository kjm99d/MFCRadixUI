#pragma once

#include "../RadixTypes.h"

namespace Radix
{
    // Forward declarations
    class ITheme;

    // 렌더링 인터페이스 (SRP - 렌더링 책임만)
    class IRenderable
    {
    public:
        virtual ~IRenderable() = default;
        virtual void Render(ID2D1RenderTarget* pRenderTarget) = 0;
        virtual void InvalidateVisual() = 0;
    };

    // 상호작용 인터페이스 (SRP - 상호작용 책임만)
    class IInteractive
    {
    public:
        virtual ~IInteractive() = default;
        virtual bool IsEnabled() const = 0;
        virtual void SetEnabled(bool enabled) = 0;
        virtual bool IsFocusable() const = 0;
        virtual void SetFocusable(bool focusable) = 0;
        virtual bool HasFocus() const = 0;
        virtual void SetFocus() = 0;
        virtual void KillFocus() = 0;
    };

    // 레이아웃 인터페이스 (SRP - 레이아웃 책임만)
    class ILayoutable
    {
    public:
        virtual ~ILayoutable() = default;
        virtual D2D1_SIZE_F GetDesiredSize() const = 0;
        virtual void Measure(D2D1_SIZE_F availableSize) = 0;
        virtual void Arrange(D2D1_RECT_F finalRect) = 0;
        virtual D2D1_RECT_F GetBounds() const = 0;
    };

    // 테마 적용 인터페이스 (SRP - 테마 책임만)
    class IThemeable
    {
    public:
        virtual ~IThemeable() = default;
        virtual void SetTheme(ITheme* pTheme) = 0;
        virtual ITheme* GetTheme() const = 0;
        virtual void OnThemeChanged() = 0;
    };

    // 자식 컴포넌트 관리 인터페이스 (SRP - 자식 관리 책임만)
    class IContainer
    {
    public:
        virtual ~IContainer() = default;
        virtual void AddChild(class CRadixComponent* pChild) = 0;
        virtual void RemoveChild(class CRadixComponent* pChild) = 0;
        virtual size_t GetChildCount() const = 0;
        virtual class CRadixComponent* GetChild(size_t index) const = 0;
    };

    // 컴포넌트 상태 변경 옵저버 (옵저버 패턴)
    class IComponentObserver
    {
    public:
        virtual ~IComponentObserver() = default;
        virtual void OnStateChanged(class CRadixComponent* pComponent, ComponentState newState) = 0;
        virtual void OnVisualInvalidated(class CRadixComponent* pComponent) = 0;
    };

    // 애니메이션 인터페이스
    class IAnimatable
    {
    public:
        virtual ~IAnimatable() = default;
        virtual void StartAnimation(const std::wstring& propertyName, float fromValue, float toValue, int durationMs) = 0;
        virtual void StopAnimation(const std::wstring& propertyName) = 0;
        virtual void UpdateAnimations(float deltaTime) = 0;
    };

    // 접근성 인터페이스
    class IAccessible
    {
    public:
        virtual ~IAccessible() = default;
        virtual std::wstring GetAccessibleName() const = 0;
        virtual void SetAccessibleName(const std::wstring& name) = 0;
        virtual std::wstring GetAccessibleDescription() const = 0;
        virtual void SetAccessibleDescription(const std::wstring& description) = 0;
        virtual std::wstring GetAccessibleRole() const = 0;
    };

} // namespace Radix
