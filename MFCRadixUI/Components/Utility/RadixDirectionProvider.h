#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // 텍스트 방향
    enum class Direction
    {
        LTR,    // Left to Right (왼쪽에서 오른쪽)
        RTL     // Right to Left (오른쪽에서 왼쪽)
    };

    // DirectionProvider 컴포넌트 - 텍스트 방향 제공자
    // https://www.radix-ui.com/primitives/docs/utilities/direction-provider
    //
    // 하위 컴포넌트에 대해 텍스트 방향을 제공합니다.
    // RTL(Right-to-Left) 언어 지원에 사용됩니다.
    class CRadixDirectionProvider : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixDirectionProvider)

    public:
        CRadixDirectionProvider();
        virtual ~CRadixDirectionProvider() = default;

        // 방향 설정
        Direction GetDirection() const { return m_direction; }
        void SetDirection(Direction direction);

        // 방향 문자열 반환
        std::wstring GetDirectionString() const;

        // 자식 컴포넌트
        void SetContent(CRadixComponent* pContent);
        CRadixComponent* GetContent() const { return m_pContent; }

        // 현재 방향이 RTL인지 확인
        bool IsRTL() const { return m_direction == Direction::RTL; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        Direction m_direction;
        CRadixComponent* m_pContent;

        void PropagateDirection();
    };

    // 방향 컨텍스트 - 전역 방향 관리
    class DirectionContext
    {
    public:
        static DirectionContext& GetInstance();

        Direction GetDirection() const { return m_direction; }
        void SetDirection(Direction direction);

        bool IsRTL() const { return m_direction == Direction::RTL; }

        // 방향 변경 이벤트 핸들러
        void SetOnDirectionChange(EventHandler<ValueChangedEventArgs<Direction>> handler)
        {
            m_onDirectionChangeHandler = handler;
        }

    private:
        DirectionContext();
        ~DirectionContext() = default;
        DirectionContext(const DirectionContext&) = delete;
        DirectionContext& operator=(const DirectionContext&) = delete;

        Direction m_direction;
        EventHandler<ValueChangedEventArgs<Direction>> m_onDirectionChangeHandler;
    };

} // namespace Radix
