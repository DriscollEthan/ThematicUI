// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiInteractable.h"

#include <CommonInputSubsystem.h>
#include <Components/SizeBoxSlot.h>
#include <Misc/DataValidation.h>

#include "Logging/MessageLog.h"
#include "Misc/UObjectToken.h"

#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "ThematicModule/ThematicUiSettings.h"


const FThematicUIMainWidgetData& UThematicUiInteractable::GetPrimaryWidgetData() const
{
	return PrimaryWidgetData;
}

void UThematicUiInteractable::SetPrimaryWidgetData(const FThematicUIMainWidgetData& NewPrimaryWidgetData)
{
	PrimaryWidgetData = NewPrimaryWidgetData;
	
	CalculateAndSetActualWidgetThemeData();
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
}

const FThematicUiThemeData& UThematicUiInteractable::GetActualThemeData() const
{
	return ActualThemeData;
}

float UThematicUiInteractable::GetActualFontSize() const
{
	switch (CurrentTheme)
	{
		case ETuiCurrentTheme::Default:
			return (GetActualThemeData().DefaultTheme.FontSizeOverride.UseTextFontDataFontSize) ? GetActualThemeData().DefaultTheme.TextFont.Size : GetActualThemeData().DefaultTheme.FontSizeOverride.FontSize;
			
		case ETuiCurrentTheme::Hovered:
			return (GetActualThemeData().HoveredTheme.FontSizeOverride.UseTextFontDataFontSize) ? GetActualThemeData().HoveredTheme.TextFont.Size : GetActualThemeData().HoveredTheme.FontSizeOverride.FontSize;
		
		case ETuiCurrentTheme::Pressed:
			return (GetActualThemeData().PressedTheme.FontSizeOverride.UseTextFontDataFontSize) ? GetActualThemeData().PressedTheme.TextFont.Size : GetActualThemeData().PressedTheme.FontSizeOverride.FontSize;
	}
	
	return 0;
}

void UThematicUiInteractable::SetOverrideFontSize(float NewFontSize, ETuiCurrentTheme ThemeToChange)
{
	switch (ThemeToChange)
	{
		case ETuiCurrentTheme::Default:
			ActualThemeData.DefaultTheme.FontSizeOverride.UseTextFontDataFontSize = NewFontSize > 0;
			ActualThemeData.DefaultTheme.FontSizeOverride.FontSize = NewFontSize;
			SetThemeDefault();
			break;
		case ETuiCurrentTheme::Hovered:
			ActualThemeData.HoveredTheme.FontSizeOverride.UseTextFontDataFontSize = NewFontSize > 0;
			ActualThemeData.HoveredTheme.FontSizeOverride.FontSize = NewFontSize;
			SetThemeHovered();
			break;
		case ETuiCurrentTheme::Pressed:
			ActualThemeData.PressedTheme.FontSizeOverride.UseTextFontDataFontSize = NewFontSize > 0;
			ActualThemeData.PressedTheme.FontSizeOverride.FontSize = NewFontSize;
			SetThemePressed();
			break;
	}
}


UThematicUiThemeDataAsset* UThematicUiInteractable::GetWidgetTheme() const
{
	return PrimaryWidgetData.WidgetTheme;
}

void UThematicUiInteractable::SetWidgetTheme(UThematicUiThemeDataAsset* NewWidgetTheme)
{
	PrimaryWidgetData.WidgetTheme = NewWidgetTheme;
	
	CalculateAndSetActualWidgetThemeData();
}

const FThematicUIThemeDataOverride& UThematicUiInteractable::GetWidgetThemeOverrideData() const
{
	return PrimaryWidgetData.WidgetThemeOverrideData;
}

void UThematicUiInteractable::SetWidgetThemeOverrideData(FThematicUIThemeDataOverride NewWidgetThemeOverrideData)
{
	PrimaryWidgetData.WidgetThemeOverrideData = NewWidgetThemeOverrideData;
	
	CalculateAndSetActualWidgetThemeData();
}

const FVector2D& UThematicUiInteractable::GetMinSizeBoxSize() const
{
	return PrimaryWidgetData.MinSizeBoxSize;
}

void UThematicUiInteractable::NativeSetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize)
{
	if (SizeBox)
	{
		if (PrimaryWidgetData.bShouldForceSizeToSizeBoxSize)
		{
			SizeBox->SetWidthOverride(PrimaryWidgetData.MinSizeBoxSize.X);
			SizeBox->SetHeightOverride(PrimaryWidgetData.MinSizeBoxSize.Y);
		}
		else
		{
			SizeBox->ClearWidthOverride();
			SizeBox->ClearHeightOverride();
		
			SizeBox->SetMinDesiredWidth(PrimaryWidgetData.MinSizeBoxSize.X);
			SizeBox->SetMinDesiredHeight(PrimaryWidgetData.MinSizeBoxSize.Y);
		}
	}
}

void UThematicUiInteractable::SetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize)
{
	PrimaryWidgetData.MinSizeBoxSize = NewMinSizeBoxSize;
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize());
}

const FVector2D& UThematicUiInteractable::GetSizeBoxHoveredSizeMultiplier() const
{
	return PrimaryWidgetData.MinSizeBoxHoveredSizeMultiplier;
}

void UThematicUiInteractable::SetSizeBoxHoveredSizeMultiplier(const FVector2D& NewGetSizeBoxHoveredSizeMultiplier)
{
	PrimaryWidgetData.MinSizeBoxHoveredSizeMultiplier = NewGetSizeBoxHoveredSizeMultiplier;
	
	if (CurrentTheme == ETuiCurrentTheme::Hovered)
	{
		NativeSetMinSizeBoxSize(GetMinSizeBoxSize()* GetSizeBoxHoveredSizeMultiplier());
	}
}

const FVector2D& UThematicUiInteractable::GetSizeBoxPressedSizeMultiplier() const
{
	return PrimaryWidgetData.MinSizeBoxPressedSizeMultiplier;
}

void UThematicUiInteractable::SetSizeBoxPressedSizeMultiplier(const FVector2D& NewSizeBoxPressedSizeMultiplier)
{
	PrimaryWidgetData.MinSizeBoxPressedSizeMultiplier = NewSizeBoxPressedSizeMultiplier;
	
	if (CurrentTheme == ETuiCurrentTheme::Pressed)
	{
		NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxPressedSizeMultiplier());
	}
}

const bool UThematicUiInteractable::GetShouldForceSizeToSizeBoxSize() const
{
	return PrimaryWidgetData.bShouldForceSizeToSizeBoxSize;
}

void UThematicUiInteractable::SetShouldForceSizeToSizeBoxSize(bool NewShouldForceSizeToSizeBoxSize)
{
	PrimaryWidgetData.bShouldForceSizeToSizeBoxSize = NewShouldForceSizeToSizeBoxSize;
	
	switch (CurrentTheme)
	{
		case ETuiCurrentTheme::Default:
		SetMinSizeBoxSize(GetMinSizeBoxSize());
		break;
		
		case ETuiCurrentTheme::Hovered:
		SetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxHoveredSizeMultiplier());
		break;
		
		case ETuiCurrentTheme::Pressed:
		SetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxPressedSizeMultiplier());
		break;
	}
}

const bool UThematicUiInteractable::GetIsDisabled() const
{
	return PrimaryWidgetData.bIsDisabled;
}

void UThematicUiInteractable::SetIsDisabled(bool NewIsDisabled)
{
	PrimaryWidgetData.bIsDisabled = NewIsDisabled;
	
	SetIsFocusable(GetIsDisabled());
	
	if (GetIsDisabled())
	{
		SetThemeDisabled();
		UnBindTriggeringInputActionToClick();
	}
	else
	{
		if (TuiHasUserFocus())
		{
			SetThemeHovered();
			BindTriggeringInputActionToClick();
		}
	}
}

void UThematicUiInteractable::CalculateAndSetActualWidgetThemeData()
{
	// Figure Out ActualThemeData after overrides
	if (GetWidgetTheme())
	{
		ActualThemeData = GetWidgetThemeOverrideData().ConvertToThemeData(GetWidgetTheme()->GetThematicUIThemeData());
	}
	else
	{
		ActualThemeData = GetWidgetThemeOverrideData().ConvertToThemeData();
	}
	
}

USizeBox* UThematicUiInteractable::SpawnSizeBox()
{
	return SizeBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), FName(TEXT("SizeBox")));
}

USizeBoxSlot* UThematicUiInteractable::AddWidgetToSizeBox(UWidget* WidgetToAdd)
{
	if (!SizeBox) { return nullptr; }
	
	if (!SizeBox->CanAddMoreChildren()) 
	{
		UE_LOGFMT(LogThematicUI, Warning, "{Name}: Attempting to add child to SizeBox. But SizeBox can not except more children.", GetName());
	}

	return Cast<USizeBoxSlot>(SizeBox->AddChild(WidgetToAdd));
}

bool UThematicUiInteractable::Initialize()
{
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall && ShouldSpawnSizeBoxAsRootWidget())
	{
		WidgetTree->RootWidget = SpawnSizeBox();
	}
	
	return bInitializedThisCall;
	
	/* 
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		
	}
	
	return bInitializedThisCall;
	*/
}

void UThematicUiInteractable::SetThemeDefault()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to normal settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Default;
	
	if (GetIsDisabled())
	{
		SetThemeDisabled();
		return;
	}
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
	
	OnTuiInteractableSetToDefaultTheme.Broadcast(this);
}

void UThematicUiInteractable::SetThemeHovered()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to hovered settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Hovered;
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxHoveredSizeMultiplier());
	
	OnTuiInteractableSetToHoveredTheme.Broadcast(this);
}

void UThematicUiInteractable::SetThemePressed()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to pressed settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Pressed;
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxPressedSizeMultiplier());
	
	OnTuiInteractableSetToPressedTheme.Broadcast(this);
}

void UThematicUiInteractable::SetThemeDisabled()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to disabled settings", GetName());
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize());
	
	OnTuiInteractableSetToDisabledTheme.Broadcast(this);
}

bool UThematicUiInteractable::TuiHasUserFocus() const
{
	return CurrentTheme == ETuiCurrentTheme::Hovered || CurrentTheme == ETuiCurrentTheme::Pressed && !GetIsDisabled();
}

void UThematicUiInteractable::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetIsFocusable(true);
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
	
	CalculateAndSetActualWidgetThemeData();
	
	SetThemeDefault();
}

void UThematicUiInteractable::NativeConstruct()
{
	Super::NativeConstruct();
}

void UThematicUiInteractable::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{	
	// Only do NativeOnMouseEnter if in Mouse and Keyboard Mode.	
	if (IsFocusable() && (UCommonInputSubsystem::Get(GetOwningLocalPlayer())->GetCurrentInputType() == ECommonInputType::MouseAndKeyboard))
	{
		Super::NativeOnMouseEnter(InGeometry, InMouseEvent);
	
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), InMouseEvent.GetUserIndex()))
		{
			this->SetUserFocus(PC);
		}
	}
}

void UThematicUiInteractable::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	
	SetThemeHovered();
	BindTriggeringInputActionToClick();
	
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().HoveredTheme.Sound.GetResourceObject()))
	{
		PlaySound(SoundBase);
	}
}

void UThematicUiInteractable::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnFocusLost(InFocusEvent);
	
	SetThemeDefault();
	UnBindTriggeringInputActionToClick();
	
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().DefaultTheme.Sound.GetResourceObject()))
	{
		PlaySound(SoundBase);
	}
}

void UThematicUiInteractable::BindTriggeringInputActionToClick()
{
	if (GetIsDisabled())
	{
		UnBindTriggeringInputActionToClick();
		return;
	}
}

void UThematicUiInteractable::UnBindTriggeringInputActionToClick()
{
	for (FUIActionBindingHandle bindHandle : TriggerBindingHandles)
	{
		bindHandle.Unregister();
	}
}

UThematicUiInteractable::UThematicUiInteractable()
{
	FThematicUiModule& ThematicUiModule = FThematicUiModule::Get();
	
	if (UThematicUiSettings* ThematicUiSettings = ThematicUiModule.GetThematicUiSettings())
	{
		PrimaryWidgetData = ThematicUiSettings->GetDefaultWidgetData();
	}
}
