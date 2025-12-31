# MFCRadixUI

MFC 기반의 현대적인 UI 컴포넌트 라이브러리입니다. [Radix UI](https://www.radix-ui.com/)의 디자인 철학을 MFC/Direct2D 환경에 구현했습니다.

![Demo Screenshot](asset/demo.png)

## 특징

- **Direct2D 렌더링**: 하드웨어 가속을 통한 부드러운 그래픽 렌더링
- **테마 시스템**: 라이트/다크 테마 지원 및 커스터마이징 가능
- **컴포지션 패턴**: Radix UI 스타일의 유연한 컴포넌트 구조
- **접근성**: 키보드 네비게이션 및 스크린 리더 지원
- **정적 라이브러리**: 별도의 DLL 배포 없이 간편한 사용

## 요구사항

- Visual Studio 2019 이상
- Windows 10 SDK
- MFC (Microsoft Foundation Classes)
- C++17

## 설치

1. 솔루션에 `MFCRadixUI.lib` 정적 라이브러리 프로젝트 추가
2. 프로젝트 참조 설정
3. `#include "MFCRadixUI.h"` 추가

## 컴포넌트 목록

### Basic Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixLabel` | 텍스트 레이블 |
| `CRadixSeparator` | 구분선 |
| `CRadixToggle` | 토글 버튼 |
| `CRadixCheckbox` | 체크박스 |

### Form Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixSwitch` | 스위치 (ON/OFF) |
| `CRadixSlider` | 슬라이더 |
| `CRadixProgress` | 프로그레스 바 |
| `CRadixRadioGroup` | 라디오 버튼 그룹 |
| `CRadixForm` | 폼 컨테이너 |
| `CRadixOTPField` | OTP 입력 필드 |
| `CRadixPasswordField` | 비밀번호 입력 필드 |

### Container Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixCollapsible` | 접을 수 있는 컨테이너 |
| `CRadixTabs` | 탭 컨테이너 |
| `CRadixAccordion` | 아코디언 |
| `CRadixToggleGroup` | 토글 그룹 |

### Overlay Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixTooltip` | 툴팁 |
| `CRadixDialog` | 다이얼로그 |
| `CRadixAlertDialog` | 알림 다이얼로그 |
| `CRadixPopover` | 팝오버 |
| `CRadixToast` | 토스트 알림 |
| `CRadixHoverCard` | 호버 카드 |

### Menu Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixContextMenu` | 컨텍스트 메뉴 (우클릭) |
| `CRadixDropdownMenu` | 드롭다운 메뉴 |
| `CRadixMenubar` | 메뉴바 |
| `CRadixNavigationMenu` | 네비게이션 메뉴 |

### Misc Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixAvatar` | 아바타 |
| `CRadixAspectRatio` | 종횡비 컨테이너 |
| `CRadixScrollArea` | 스크롤 영역 |
| `CRadixSelect` | 셀렉트 박스 |
| `CRadixToolbar` | 툴바 |

### Utility Components
| 컴포넌트 | 설명 |
|---------|------|
| `CRadixPortal` | 포털 (DOM 위치 이동) |
| `CRadixSlot` | 슬롯 |
| `CRadixVisuallyHidden` | 시각적으로 숨김 (접근성용) |
| `CRadixAccessibleIcon` | 접근성 아이콘 |
| `CRadixDirectionProvider` | 방향 제공자 (RTL 지원) |

## 사용 예시

### 기본 버튼 (Toggle)

```cpp
#include "MFCRadixUI.h"

class CMyDialog : public CDialogEx
{
    Radix::CRadixToggle m_toggle;

    BOOL OnInitDialog() override
    {
        CDialogEx::OnInitDialog();

        m_toggle.Create(this, CRect(10, 10, 120, 40), IDC_TOGGLE);
        m_toggle.SetText(L"Click me");
        m_toggle.SetOnPressedChange([](Radix::ValueChangedEventArgs<bool>& args) {
            TRACE(L"Toggle: %s\n", args.NewValue ? L"ON" : L"OFF");
        });

        return TRUE;
    }
};
```

### 컨텍스트 메뉴

```cpp
#include "MFCRadixUI.h"

class CMyFrame : public CFrameWnd
{
    Radix::CRadixContextMenu m_contextMenu;
    Radix::CRadixContextMenuContent m_menuContent;
    Radix::CRadixMenuItem m_menuItemCopy;
    Radix::CRadixMenuItem m_menuItemPaste;
    Radix::CRadixMenuSeparator m_separator;
    Radix::CRadixMenuCheckboxItem m_menuItemShowGrid;

    void SetupContextMenu()
    {
        // 메뉴 아이템 설정
        m_menuItemCopy.SetText(L"Copy");
        m_menuItemCopy.SetShortcut(L"Ctrl+C");
        m_menuItemCopy.SetOnSelect([](Radix::EventArgs& args) {
            // 복사 동작
        });

        m_menuItemPaste.SetText(L"Paste");
        m_menuItemPaste.SetShortcut(L"Ctrl+V");

        m_menuItemShowGrid.SetText(L"Show Grid");
        m_menuItemShowGrid.SetChecked(true);

        // 메뉴에 아이템 추가
        m_menuContent.AddItem(&m_menuItemCopy);
        m_menuContent.AddItem(&m_menuItemPaste);
        m_menuContent.AddItem(&m_separator);
        m_menuContent.AddItem(&m_menuItemShowGrid);

        m_contextMenu.SetContent(&m_menuContent);
    }

    void OnRButtonUp(UINT nFlags, CPoint point)
    {
        ClientToScreen(&point);
        m_contextMenu.ShowAt(point);
    }
};
```

### 테마 커스터마이징

```cpp
#include "MFCRadixUI.h"

// 커스텀 테마 생성
Radix::CRadixTheme m_theme;
m_theme.SetPrimaryColor(Radix::Colors::Blue::Blue9);
m_theme.SetAccentColor(Radix::Colors::Violet::Violet9);

// 컴포넌트에 테마 적용
m_toggle.SetTheme(&m_theme);
m_slider.SetTheme(&m_theme);
```

## 프로젝트 구조

```
MFCRadixUI/
├── Core/
│   ├── Base/           # 기본 컴포넌트 클래스
│   ├── D2D/            # Direct2D 팩토리
│   └── Theme/          # 테마 시스템
├── Components/
│   ├── Basic/          # 기본 컴포넌트
│   ├── Form/           # 폼 컴포넌트
│   ├── Container/      # 컨테이너 컴포넌트
│   ├── Overlay/        # 오버레이 컴포넌트
│   ├── Menu/           # 메뉴 컴포넌트
│   ├── Misc/           # 기타 컴포넌트
│   └── Utility/        # 유틸리티 컴포넌트
└── MFCRadixUI.h        # 메인 헤더 (모든 컴포넌트 포함)
```

## 빌드

```bash
# Visual Studio Developer Command Prompt
msbuild MFCRadixUI.sln /p:Configuration=Release /p:Platform=x64
```

## 데모

`MFCRadixUI.Demo` 프로젝트를 빌드하여 모든 컴포넌트의 동작을 확인할 수 있습니다.

```bash
# 데모 실행
x64\Debug\MFCRadixUI.Demo.exe
```

## 라이선스

MIT License

## 기여

버그 리포트, 기능 제안, Pull Request를 환영합니다.
