#pragma once

#include "resource.h"

// MFC Radix UI Library - Radix UI Primitives for MFC/Direct2D
// https://www.radix-ui.com/primitives

namespace Radix
{
    // 라이브러리 초기화/해제
    bool InitializeRadixUI();
    void UninitializeRadixUI();
}

//=============================================================================
// Core
//=============================================================================
#include "Core/RadixTypes.h"
#include "Core/D2D/RadixD2DFactory.h"
#include "Core/Base/IRadixComponent.h"
#include "Core/Base/RadixComponent.h"
#include "Core/Base/RadixControl.h"
#include "Core/Theme/RadixColors.h"
#include "Core/Theme/RadixTokens.h"
#include "Core/Theme/RadixTheme.h"

//=============================================================================
// Basic Components
//=============================================================================
#include "Components/Basic/RadixLabel.h"
#include "Components/Basic/RadixSeparator.h"
#include "Components/Basic/RadixToggle.h"
#include "Components/Basic/RadixCheckbox.h"

//=============================================================================
// Form Components
//=============================================================================
#include "Components/Form/RadixSwitch.h"
#include "Components/Form/RadixSlider.h"
#include "Components/Form/RadixProgress.h"
#include "Components/Form/RadixRadioGroup.h"
#include "Components/Form/RadixForm.h"
#include "Components/Form/RadixOTPField.h"
#include "Components/Form/RadixPasswordField.h"

//=============================================================================
// Container Components
//=============================================================================
#include "Components/Container/RadixCollapsible.h"
#include "Components/Container/RadixTabs.h"
#include "Components/Container/RadixAccordion.h"
#include "Components/Container/RadixToggleGroup.h"

//=============================================================================
// Overlay Components
//=============================================================================
#include "Components/Overlay/RadixTooltip.h"
#include "Components/Overlay/RadixDialog.h"
#include "Components/Overlay/RadixPopover.h"
#include "Components/Overlay/RadixToast.h"
#include "Components/Overlay/RadixAlertDialog.h"
#include "Components/Overlay/RadixHoverCard.h"

//=============================================================================
// Menu Components
//=============================================================================
#include "Components/Menu/RadixMenuBase.h"
#include "Components/Menu/RadixDropdownMenu.h"
#include "Components/Menu/RadixContextMenu.h"
#include "Components/Menu/RadixMenubar.h"
#include "Components/Menu/RadixNavigationMenu.h"

//=============================================================================
// Misc Components
//=============================================================================
#include "Components/Misc/RadixAvatar.h"
#include "Components/Misc/RadixAspectRatio.h"
#include "Components/Misc/RadixScrollArea.h"
#include "Components/Misc/RadixSelect.h"
#include "Components/Misc/RadixToolbar.h"

//=============================================================================
// Utility Components
//=============================================================================
#include "Components/Utility/RadixPortal.h"
#include "Components/Utility/RadixSlot.h"
#include "Components/Utility/RadixVisuallyHidden.h"
#include "Components/Utility/RadixAccessibleIcon.h"
#include "Components/Utility/RadixDirectionProvider.h"
