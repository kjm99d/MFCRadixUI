#include "pch.h"
#include "RadixDirectionProvider.h"

namespace Radix
{
    // DirectionContext 싱글톤
    DirectionContext& DirectionContext::GetInstance()
    {
        static DirectionContext instance;
        return instance;
    }

    DirectionContext::DirectionContext()
        : m_direction(Direction::LTR)
    {
    }

    void DirectionContext::SetDirection(Direction direction)
    {
        if (m_direction != direction)
        {
            Direction oldDirection = m_direction;
            m_direction = direction;

            if (m_onDirectionChangeHandler)
            {
                ValueChangedEventArgs<Direction> args;
                args.OldValue = oldDirection;
                args.NewValue = direction;
                m_onDirectionChangeHandler(args);
            }
        }
    }

    // CRadixDirectionProvider
    IMPLEMENT_DYNAMIC(CRadixDirectionProvider, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixDirectionProvider, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixDirectionProvider::CRadixDirectionProvider()
        : m_direction(Direction::LTR)
        , m_pContent(nullptr)
    {
        m_bFocusable = false;
        m_accessibleRole = L"presentation";
    }

    void CRadixDirectionProvider::SetDirection(Direction direction)
    {
        if (m_direction != direction)
        {
            m_direction = direction;
            PropagateDirection();
            InvalidateVisual();
        }
    }

    std::wstring CRadixDirectionProvider::GetDirectionString() const
    {
        return m_direction == Direction::LTR ? L"ltr" : L"rtl";
    }

    void CRadixDirectionProvider::SetContent(CRadixComponent* pContent)
    {
        m_pContent = pContent;
        if (m_pContent)
        {
            PropagateDirection();
        }
    }

    void CRadixDirectionProvider::PropagateDirection()
    {
        // 자식 컴포넌트에 방향 전파
        // TextFormat의 ReadingDirection 설정에 사용됨
        if (m_pContent)
        {
            // 텍스트 방향에 따른 레이아웃 조정
            // RTL의 경우 좌우가 뒤바뀜
        }
    }

    void CRadixDirectionProvider::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        // DirectionProvider 자체는 렌더링하지 않음
        // 자식 컴포넌트의 방향만 관리
    }

    D2D1_SIZE_F CRadixDirectionProvider::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        if (m_pContent)
        {
            m_pContent->Measure(availableSize);
            return m_pContent->GetDesiredSize();
        }
        return D2D1::SizeF(0, 0);
    }

    void CRadixDirectionProvider::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pContent)
        {
            m_pContent->Arrange(finalRect);
        }
    }

} // namespace Radix
