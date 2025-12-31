#include "pch.h"
#include "RadixAvatar.h"
#include <wincodec.h>

namespace Radix
{
    // CRadixAvatarImage
    IMPLEMENT_DYNAMIC(CRadixAvatarImage, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAvatarImage, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAvatarImage::CRadixAvatarImage()
        : m_bLoaded(false)
    {
        m_bFocusable = false;
    }

    CRadixAvatarImage::~CRadixAvatarImage()
    {
        m_pBitmap.Reset();
    }

    void CRadixAvatarImage::SetSrc(const std::wstring& src)
    {
        if (m_src != src)
        {
            m_src = src;
            m_bLoaded = false;
            m_pBitmap.Reset();
            LoadImage();
        }
    }

    void CRadixAvatarImage::SetAlt(const std::wstring& alt)
    {
        if (m_alt != alt)
        {
            m_alt = alt;
            m_accessibleName = alt;
        }
    }

    HRESULT CRadixAvatarImage::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr) && !m_bLoaded && !m_src.empty())
        {
            LoadImage();
        }
        return hr;
    }

    void CRadixAvatarImage::DiscardDeviceResources()
    {
        m_pBitmap.Reset();
        m_bLoaded = false;
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAvatarImage::LoadImage()
    {
        if (m_src.empty() || !m_pRenderTarget)
            return;

        IWICImagingFactory* pWICFactory = CD2DFactory::GetInstance().GetWICFactory();
        if (!pWICFactory)
            return;

        ComPtr<IWICBitmapDecoder> pDecoder;
        HRESULT hr = pWICFactory->CreateDecoderFromFilename(
            m_src.c_str(),
            nullptr,
            GENERIC_READ,
            WICDecodeMetadataCacheOnLoad,
            pDecoder.GetAddressOf());

        if (SUCCEEDED(hr))
        {
            ComPtr<IWICBitmapFrameDecode> pSource;
            hr = pDecoder->GetFrame(0, pSource.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                ComPtr<IWICFormatConverter> pConverter;
                hr = pWICFactory->CreateFormatConverter(pConverter.GetAddressOf());

                if (SUCCEEDED(hr))
                {
                    hr = pConverter->Initialize(
                        pSource.Get(),
                        GUID_WICPixelFormat32bppPBGRA,
                        WICBitmapDitherTypeNone,
                        nullptr,
                        0.0f,
                        WICBitmapPaletteTypeMedianCut);

                    if (SUCCEEDED(hr))
                    {
                        hr = m_pRenderTarget->CreateBitmapFromWicBitmap(
                            pConverter.Get(),
                            nullptr,
                            m_pBitmap.GetAddressOf());
                    }
                }
            }
        }

        bool oldLoaded = m_bLoaded;
        m_bLoaded = SUCCEEDED(hr);

        if (oldLoaded != m_bLoaded && m_onLoadingStatusChangeHandler)
        {
            ValueChangedEventArgs<bool> args;
            args.OldValue = oldLoaded;
            args.NewValue = m_bLoaded;
            m_onLoadingStatusChangeHandler(args);
        }

        InvalidateVisual();
    }

    void CRadixAvatarImage::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (!m_bLoaded || !m_pBitmap)
            return;

        D2D1_RECT_F bounds = GetBounds();
        pRenderTarget->DrawBitmap(
            m_pBitmap.Get(),
            bounds,
            1.0f,
            D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
    }

    D2D1_SIZE_F CRadixAvatarImage::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;  // 부모 크기 사용
    }

    // CRadixAvatarFallback
    IMPLEMENT_DYNAMIC(CRadixAvatarFallback, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAvatarFallback, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAvatarFallback::CRadixAvatarFallback()
        : m_delayMs(600)
    {
        m_bFocusable = false;
    }

    void CRadixAvatarFallback::SetInitials(const std::wstring& initials)
    {
        if (m_initials != initials)
        {
            m_initials = initials;
            InvalidateVisual();
        }
    }

    HRESULT CRadixAvatarFallback::CreateDeviceResources()
    {
        HRESULT hr = CRadixComponent::CreateDeviceResources();
        if (SUCCEEDED(hr))
        {
            hr = CD2DFactory::GetInstance().CreateTextFormat(
                m_pTheme->GetFontFamily(),
                Tokens::FontSize::SM,
                Tokens::FontWeight::Medium,
                DWRITE_FONT_STYLE_NORMAL,
                m_pTextFormat.GetAddressOf());

            if (SUCCEEDED(hr))
            {
                m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_CENTER);
                m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER);
            }
        }
        return hr;
    }

    void CRadixAvatarFallback::DiscardDeviceResources()
    {
        m_pTextFormat.Reset();
        CRadixComponent::DiscardDeviceResources();
    }

    void CRadixAvatarFallback::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        if (m_initials.empty() || !m_pTextFormat)
            return;

        D2D1_RECT_F bounds = GetBounds();
        Color textColor = m_pTheme->GetTextColor();
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(textColor);

        if (pBrush)
        {
            pRenderTarget->DrawText(
                m_initials.c_str(),
                static_cast<UINT32>(m_initials.length()),
                m_pTextFormat.Get(),
                bounds,
                pBrush);
        }
    }

    D2D1_SIZE_F CRadixAvatarFallback::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        return availableSize;  // 부모 크기 사용
    }

    // CRadixAvatar
    IMPLEMENT_DYNAMIC(CRadixAvatar, CRadixComponent)

    BEGIN_MESSAGE_MAP(CRadixAvatar, CRadixComponent)
    END_MESSAGE_MAP()

    CRadixAvatar::CRadixAvatar()
        : m_size(AvatarSize::MD)
        , m_variant(AvatarVariant::Circle)
        , m_pImage(nullptr)
        , m_pFallback(nullptr)
        , m_statusColor(Colors::Green::Green9)
        , m_bShowStatus(false)
    {
        m_bFocusable = false;
        m_accessibleRole = L"img";
    }

    CRadixAvatar::~CRadixAvatar()
    {
    }

    void CRadixAvatar::SetSize(AvatarSize size)
    {
        if (m_size != size)
        {
            m_size = size;
            InvalidateVisual();
        }
    }

    void CRadixAvatar::SetVariant(AvatarVariant variant)
    {
        if (m_variant != variant)
        {
            m_variant = variant;
            InvalidateVisual();
        }
    }

    void CRadixAvatar::SetImage(CRadixAvatarImage* pImage)
    {
        m_pImage = pImage;
        if (m_pImage)
        {
            m_pImage->SetOnLoadingStatusChange(
                [this](ValueChangedEventArgs<bool>& args) {
                    OnImageLoadingStatusChange(args);
                });
        }
    }

    void CRadixAvatar::SetFallback(CRadixAvatarFallback* pFallback)
    {
        m_pFallback = pFallback;
    }

    float CRadixAvatar::GetSizeInPixels() const
    {
        switch (m_size)
        {
        case AvatarSize::XS: return 24.0f;
        case AvatarSize::SM: return 32.0f;
        case AvatarSize::MD: return 40.0f;
        case AvatarSize::LG: return 48.0f;
        case AvatarSize::XL: return 64.0f;
        default: return 40.0f;
        }
    }

    void CRadixAvatar::OnImageLoadingStatusChange(ValueChangedEventArgs<bool>& args)
    {
        InvalidateVisual();
    }

    void CRadixAvatar::OnRenderBackground(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float size = GetSizeInPixels();

        // 배경 (fallback용)
        Color bgColor = Colors::Gray::Gray4;
        ID2D1SolidColorBrush* pBrush = GetCachedBrush(bgColor);

        if (pBrush)
        {
            if (m_variant == AvatarVariant::Circle)
            {
                float cx = (bounds.left + bounds.right) / 2;
                float cy = (bounds.top + bounds.bottom) / 2;
                D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F(cx, cy), size / 2, size / 2);
                pRenderTarget->FillEllipse(ellipse, pBrush);
            }
            else
            {
                D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                    bounds,
                    Tokens::Radius::MD,
                    Tokens::Radius::MD);
                pRenderTarget->FillRoundedRectangle(roundedRect, pBrush);
            }
        }
    }

    void CRadixAvatar::OnRender(ID2D1RenderTarget* pRenderTarget)
    {
        D2D1_RECT_F bounds = GetBounds();
        float size = GetSizeInPixels();

        // 클리핑 영역 설정 (원형 또는 사각형)
        ComPtr<ID2D1Layer> pLayer;
        ComPtr<ID2D1EllipseGeometry> pEllipseGeometry;
        ComPtr<ID2D1RoundedRectangleGeometry> pRectGeometry;

        if (m_variant == AvatarVariant::Circle)
        {
            float cx = (bounds.left + bounds.right) / 2;
            float cy = (bounds.top + bounds.bottom) / 2;
            D2D1_ELLIPSE ellipse = D2D1::Ellipse(D2D1::Point2F(cx, cy), size / 2, size / 2);

            CD2DFactory::GetInstance().GetD2DFactory()->CreateEllipseGeometry(
                ellipse, pEllipseGeometry.GetAddressOf());

            if (pEllipseGeometry)
            {
                pRenderTarget->CreateLayer(nullptr, pLayer.GetAddressOf());
                pRenderTarget->PushLayer(
                    D2D1::LayerParameters(D2D1::InfiniteRect(), pEllipseGeometry.Get()),
                    pLayer.Get());
            }
        }
        else
        {
            D2D1_ROUNDED_RECT roundedRect = D2D1::RoundedRect(
                bounds,
                Tokens::Radius::MD,
                Tokens::Radius::MD);

            CD2DFactory::GetInstance().GetD2DFactory()->CreateRoundedRectangleGeometry(
                roundedRect, pRectGeometry.GetAddressOf());

            if (pRectGeometry)
            {
                pRenderTarget->CreateLayer(nullptr, pLayer.GetAddressOf());
                pRenderTarget->PushLayer(
                    D2D1::LayerParameters(D2D1::InfiniteRect(), pRectGeometry.Get()),
                    pLayer.Get());
            }
        }

        // 이미지 또는 폴백 렌더링
        if (m_pImage && m_pImage->IsLoaded())
        {
            m_pImage->Render(pRenderTarget);
        }
        else if (m_pFallback)
        {
            m_pFallback->Render(pRenderTarget);
        }

        // 레이어 팝
        if (pLayer)
        {
            pRenderTarget->PopLayer();
        }

        // 상태 표시
        if (m_bShowStatus)
        {
            float statusSize = size * 0.25f;
            float statusX = bounds.right - statusSize;
            float statusY = bounds.bottom - statusSize;

            // 외곽 테두리 (흰색)
            Color borderColor = Colors::White;
            ID2D1SolidColorBrush* pBorderBrush = GetCachedBrush(borderColor);
            if (pBorderBrush)
            {
                D2D1_ELLIPSE borderEllipse = D2D1::Ellipse(
                    D2D1::Point2F(statusX, statusY),
                    statusSize / 2 + 2, statusSize / 2 + 2);
                pRenderTarget->FillEllipse(borderEllipse, pBorderBrush);
            }

            // 상태 점
            ID2D1SolidColorBrush* pStatusBrush = GetCachedBrush(m_statusColor);
            if (pStatusBrush)
            {
                D2D1_ELLIPSE statusEllipse = D2D1::Ellipse(
                    D2D1::Point2F(statusX, statusY),
                    statusSize / 2, statusSize / 2);
                pRenderTarget->FillEllipse(statusEllipse, pStatusBrush);
            }
        }
    }

    D2D1_SIZE_F CRadixAvatar::MeasureOverride(D2D1_SIZE_F availableSize)
    {
        float size = GetSizeInPixels();
        return D2D1::SizeF(size, size);
    }

    void CRadixAvatar::ArrangeOverride(D2D1_RECT_F finalRect)
    {
        if (m_pImage)
        {
            m_pImage->Arrange(finalRect);
        }
        if (m_pFallback)
        {
            m_pFallback->Arrange(finalRect);
        }
    }

} // namespace Radix
