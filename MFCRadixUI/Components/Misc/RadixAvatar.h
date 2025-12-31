#pragma once

#include "../../Core/Base/RadixComponent.h"

namespace Radix
{
    // Avatar 크기
    enum class AvatarSize
    {
        XS,     // 24px
        SM,     // 32px
        MD,     // 40px
        LG,     // 48px
        XL      // 64px
    };

    // Avatar 변형
    enum class AvatarVariant
    {
        Circle,
        Square
    };

    // Avatar Image
    class CRadixAvatarImage : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAvatarImage)

    public:
        CRadixAvatarImage();
        virtual ~CRadixAvatarImage();

        std::wstring GetSrc() const { return m_src; }
        void SetSrc(const std::wstring& src);

        std::wstring GetAlt() const { return m_alt; }
        void SetAlt(const std::wstring& alt);

        bool IsLoaded() const { return m_bLoaded; }

        // 이미지 로드 실패 시
        void SetOnLoadingStatusChange(EventHandler<ValueChangedEventArgs<bool>> handler)
        {
            m_onLoadingStatusChangeHandler = handler;
        }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_src;
        std::wstring m_alt;
        bool m_bLoaded;
        ComPtr<ID2D1Bitmap> m_pBitmap;
        EventHandler<ValueChangedEventArgs<bool>> m_onLoadingStatusChangeHandler;

        void LoadImage();
    };

    // Avatar Fallback - 이미지 로드 실패 시 표시
    class CRadixAvatarFallback : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAvatarFallback)

    public:
        CRadixAvatarFallback();
        virtual ~CRadixAvatarFallback() = default;

        // 이니셜 (예: "JD")
        std::wstring GetInitials() const { return m_initials; }
        void SetInitials(const std::wstring& initials);

        // 딜레이 (이미지 로드 대기)
        int GetDelayMs() const { return m_delayMs; }
        void SetDelayMs(int ms) { m_delayMs = ms; }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        HRESULT CreateDeviceResources() override;
        void DiscardDeviceResources() override;

        DECLARE_MESSAGE_MAP()

    private:
        std::wstring m_initials;
        int m_delayMs;
        ComPtr<IDWriteTextFormat> m_pTextFormat;
    };

    // Avatar 컴포넌트
    // https://www.radix-ui.com/primitives/docs/components/avatar
    class CRadixAvatar : public CRadixComponent
    {
        DECLARE_DYNAMIC(CRadixAvatar)

    public:
        CRadixAvatar();
        virtual ~CRadixAvatar();

        // 크기
        AvatarSize GetSize() const { return m_size; }
        void SetSize(AvatarSize size);

        // 변형
        AvatarVariant GetVariant() const { return m_variant; }
        void SetVariant(AvatarVariant variant);

        // 하위 컴포넌트
        void SetImage(CRadixAvatarImage* pImage);
        void SetFallback(CRadixAvatarFallback* pFallback);

        CRadixAvatarImage* GetImage() const { return m_pImage; }
        CRadixAvatarFallback* GetFallback() const { return m_pFallback; }

        // 상태 색상
        void SetStatusColor(const Color& color) { m_statusColor = color; InvalidateVisual(); }
        Color GetStatusColor() const { return m_statusColor; }

        bool HasStatus() const { return m_bShowStatus; }
        void SetShowStatus(bool show) { m_bShowStatus = show; InvalidateVisual(); }

    protected:
        void OnRender(ID2D1RenderTarget* pRenderTarget) override;
        void OnRenderBackground(ID2D1RenderTarget* pRenderTarget) override;
        D2D1_SIZE_F MeasureOverride(D2D1_SIZE_F availableSize) override;
        void ArrangeOverride(D2D1_RECT_F finalRect) override;

        DECLARE_MESSAGE_MAP()

    private:
        AvatarSize m_size;
        AvatarVariant m_variant;

        CRadixAvatarImage* m_pImage;
        CRadixAvatarFallback* m_pFallback;

        Color m_statusColor;
        bool m_bShowStatus;

        float GetSizeInPixels() const;
        void OnImageLoadingStatusChange(ValueChangedEventArgs<bool>& args);
    };

} // namespace Radix
