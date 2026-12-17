// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiButton.h"

#include <CommonUITypes.h>
#include <ICommonInputModule.h>
#include <Components/ButtonSlot.h>
#include <Components/SizeBoxSlot.h>
#include <Input/CommonUIInputTypes.h>

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "ThematicModule/ThematicUiSettings.h"

#include "Engine/World.h"
#include "TimerManager.h"
#include "Sound/SoundBase.h"

const FText& UThematicUiButton::GetText() const
{
	return Text;
}

void UThematicUiButton::SetText(const FText& value)
{
	Text = value;
	
	if (TextBlock)
	{
		TextBlock->SetText(Text);
	}
}

float UThematicUiButton::GetInputClickedDisplayTime() const
{
	return InputClickedDisplayTime;
}

void UThematicUiButton::SetInputClickedDisplayTime(float NewInputClickedDisplayTime)
{
	InputClickedDisplayTime = NewInputClickedDisplayTime;
}

TEnumAsByte<EButtonPressMethod::Type> UThematicUiButton::GetPressMethod() const
{
	return PressMethod;
}

void UThematicUiButton::SetPressMethod(EButtonPressMethod::Type NewPressMethod)
{
	PressMethod = NewPressMethod;
	CommonButton->SetPressMethod(PressMethod);
}

TEnumAsByte<EButtonClickMethod::Type> UThematicUiButton::GetClickMethod() const
{
	return ClickMethod;
}

void UThematicUiButton::SetClickMethod(EButtonClickMethod::Type NewClickMethod)
{
	ClickMethod = NewClickMethod;
	CommonButton->SetClickMethod(ClickMethod);
}

TEnumAsByte<EButtonTouchMethod::Type> UThematicUiButton::GetTouchMethod() const
{
	return TouchMethod;
}

void UThematicUiButton::SetTouchMethod(EButtonTouchMethod::Type NewTouchMethod)
{
	TouchMethod = NewTouchMethod;
	CommonButton->SetTouchMethod(TouchMethod);
}

void UThematicUiButton::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (TextBlock)
	{
		TextBlock->SetText(Text);
	}
}

void UThematicUiButton::NativeConstruct()
{
	Super::NativeConstruct();
	
	CommonButton->OnPressed.AddUniqueDynamic(this, &ThisClass::HandleButtonPressed);
	CommonButton->OnReleased.AddUniqueDynamic(this, &ThisClass::HandleButtonReleased);
	CommonButton->SetInteractionEnabled(true);
	CommonButton->SetButtonFocusable(true);
	CommonButton->SetPressMethod(PressMethod);
	CommonButton->SetClickMethod(ClickMethod);
	CommonButton->SetTouchMethod(TouchMethod);
}

FReply UThematicUiButton::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	if (CommonButton)
	{
			return FReply::Handled().SetUserFocus(CommonButton->TakeWidget(), InFocusEvent.GetCause());
	}

	return Super::NativeOnFocusReceived(InGeometry, InFocusEvent);
}

void UThematicUiButton::SetThemeDefault()
{
	Super::SetThemeDefault();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (CommonButton && TextBlock) [[likely]]
	{
		// Create Button Style to Change
		FButtonStyle Style;

		// Set Image Settings / SlateBrush
		Style.SetNormal(GetActualThemeData().DefaultTheme.Image);
		Style.SetHovered(GetActualThemeData().DefaultTheme.Image);
		Style.SetPressed(GetActualThemeData().DefaultTheme.Image);
		Style.SetDisabled(GetActualThemeData().DefaultTheme.Image);
	
		// Set Sounds
		Style.SetHoveredSound(GetActualThemeData().HoveredTheme.Sound);
		Style.SetPressedSound(GetActualThemeData().PressedTheme.Sound);
	
		// Set Button Style
		CommonButton->SetStyle(Style);
	
		//Set Text Style
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiButton::SetThemeDefault : UThematicUiButton::Button == nullptr || UThematicUiButton::TextBlock == nullptr");
	}
}

void UThematicUiButton::SetThemeHovered()
{
	Super::SetThemeHovered();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (CommonButton && TextBlock) [[likely]]
	{
		// Create Button Style to Change
		FButtonStyle Style;

		// Set Image Settings / SlateBrush
		Style.SetNormal(GetActualThemeData().HoveredTheme.Image);
		Style.SetHovered(GetActualThemeData().HoveredTheme.Image);
		Style.SetPressed(GetActualThemeData().HoveredTheme.Image);
		Style.SetDisabled(GetActualThemeData().HoveredTheme.Image);
	
		// Set Sounds
		Style.SetHoveredSound(GetActualThemeData().HoveredTheme.Sound);
		Style.SetPressedSound(GetActualThemeData().PressedTheme.Sound);
	
		// Set Button Style
		CommonButton->SetStyle(Style);
	
		//Set Text Style
		FSlateFontInfo FontInfo = GetActualThemeData().HoveredTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().HoveredTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiButton::SetThemeHovered : UThematicUiButton::Button == nullptr || UThematicUiButton::TextBlock == nullptr");
	}
}

void UThematicUiButton::SetThemePressed()
{
	Super::SetThemePressed();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (CommonButton && TextBlock) [[likely]]
	{
		// Create Button Style to Change
		FButtonStyle Style;

		// Set Image Settings / SlateBrush
		Style.SetNormal(GetActualThemeData().PressedTheme.Image);
		Style.SetHovered(GetActualThemeData().PressedTheme.Image);
		Style.SetPressed(GetActualThemeData().PressedTheme.Image);
		Style.SetDisabled(GetActualThemeData().PressedTheme.Image);
	
		// Set Sounds
		Style.SetHoveredSound(GetActualThemeData().HoveredTheme.Sound);
		Style.SetPressedSound(GetActualThemeData().PressedTheme.Sound);
	
		// Set Button Style
		CommonButton->SetStyle(Style);
	
		//Set Text Style
		FSlateFontInfo FontInfo = GetActualThemeData().PressedTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().PressedTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiButton::SetThemePressed : UThematicUiButton::Button == nullptr || UThematicUiButton::TextBlock == nullptr");
	}
}

void UThematicUiButton::SetThemeDisabled()
{
	Super::SetThemeDisabled();
	
	if (CommonButton && TextBlock) [[likely]]
	{
		// Create Button Style to Change
		FButtonStyle Style;

		// Set Image Settings / SlateBrush
		Style.SetNormal(GetActualThemeData().DisabledTheme.Image);
		Style.SetHovered(GetActualThemeData().DisabledTheme.Image);
		Style.SetPressed(GetActualThemeData().DisabledTheme.Image);
		Style.SetDisabled(GetActualThemeData().DisabledTheme.Image);
	
		// Set Sounds
		Style.SetHoveredSound(GetActualThemeData().DisabledTheme.Sound);
		Style.SetPressedSound(GetActualThemeData().DisabledTheme.Sound);
	
		// Set Button Style
		CommonButton->SetStyle(Style);
	
		//Set Text Style
		FSlateFontInfo FontInfo = GetActualThemeData().DisabledTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DisabledTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiButton::SetThemeDefault : UThematicUiButton::Button == nullptr || UThematicUiButton::TextBlock == nullptr");
	}
}

void UThematicUiButton::HandleButtonPressed()
{
	if (TuiHasUserFocus())
	{
		SetThemePressed();
		
		OnTuiButtonPressedDelegate.Broadcast(this);
		
		if (ClickMethod == EButtonClickMethod::MouseDown)
		{
			HandleButtonClicked();
		}
	}
}

void UThematicUiButton::HandleButtonReleased()
{
	if (TuiHasUserFocus())
	{
		SetThemeHovered();
		
		OnTuiButtonReleasedDelegate.Broadcast(this);
		
		if (ClickMethod != EButtonClickMethod::MouseDown)
		{
			HandleButtonClicked();
		}
	}
}

void UThematicUiButton::HandleButtonClicked()
{
	if (TuiHasUserFocus())
	{
		OnTuiButtonClickedDelegate.Broadcast(this);
	}
}

void UThematicUiButton::HandleInputActionClicked()
{
	if (TuiHasUserFocus())
	{
		if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().PressedTheme.Sound.GetResourceObject()))
		{
			PlaySound(SoundBase);
		}
	
		HandleButtonPressed();
		
		GetWorld()->GetTimerManager().SetTimer(InputClickedTimer, this, &ThisClass::HandleButtonReleased, InputClickedDisplayTime);
	}
}

void UThematicUiButton::BindTriggeringInputActionToClick()
{
	Super::BindTriggeringInputActionToClick();

	if (CommonUI::IsEnhancedInputSupportEnabled() && TriggeringEnhancedInputAction)
	{
		FBindUIActionArgs BindArgs(TriggeringEnhancedInputAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleInputActionClicked));
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
	
	FDataTableRowHandle defaultTriggerAction = ICommonInputModule::Get().GetSettings().GetDefaultClickAction();
	UInputAction* defaultTriggerInputAction = FThematicUiModule::Get().GetThematicUiSettings()->GetDefaultClickInputAction();
	
	if (defaultTriggerInputAction && ICommonInputModule::Get().GetSettings().GetEnableEnhancedInputSupport())
	{
			FThematicUiModule::BindMappingContext(this);
	
		FBindUIActionArgs BindArgs(defaultTriggerInputAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleInputActionClicked));
		
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;
		BindArgs.bIsPersistent = true;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
	else if (!defaultTriggerAction.IsNull())
	{
		FBindUIActionArgs BindArgs(defaultTriggerAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleInputActionClicked));
		
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleInputActionClicked);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;
		BindArgs.bIsPersistent = true;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
}



bool UThematicUiButton::Initialize()
{
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		CommonButton = WidgetTree->ConstructWidget<UCommonButtonInternalBase>(UCommonButtonInternalBase::StaticClass(), FName(TEXT("CommonButton")));
		
		if (USizeBoxSlot* sizeBoxSlot = AddWidgetToSizeBox(CommonButton))
		{
			sizeBoxSlot->SetHorizontalAlignment(HAlign_Fill);
			sizeBoxSlot->SetVerticalAlignment(VAlign_Fill);
		}
		
		TextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(TEXT("TextBlock")));
		if (UButtonSlot* buttonSlot = Cast<UButtonSlot>(CommonButton->AddChild(TextBlock)))
		{
			buttonSlot->SetHorizontalAlignment(HAlign_Center);
			buttonSlot->SetVerticalAlignment(VAlign_Center);
		}
	}

	return bInitializedThisCall;
}