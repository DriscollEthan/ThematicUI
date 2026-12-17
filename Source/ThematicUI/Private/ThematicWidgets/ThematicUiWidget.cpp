// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiWidget.h"

#include <CommonInputSubsystem.h>
#include <Components/SizeBoxSlot.h>
#include <Misc/DataValidation.h>

#include "Logging/MessageLog.h"
#include "Misc/UObjectToken.h"

#include "Components/SizeBox.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "ThematicModule/ThematicUiSettings.h"


const FThematicUiMainWidgetData& UThematicUiWidget::GetPrimaryWidgetData() const
{
	return PrimaryWidgetData;
}

void UThematicUiWidget::SetPrimaryWidgetData(const FThematicUiMainWidgetData& NewPrimaryWidgetData)
{
	PrimaryWidgetData = NewPrimaryWidgetData;
	
	CalculateAndSetActualWidgetThemeData();
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
}

const FThematicUiThemeData& UThematicUiWidget::GetActualThemeData() const
{
	return ActualThemeData;
}

float UThematicUiWidget::GetActualFontSize() const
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

void UThematicUiWidget::SetOverrideFontSize(float NewFontSize, ETuiCurrentTheme ThemeToChange)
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


UThematicUiThemeDataAsset* UThematicUiWidget::GetWidgetTheme() const
{
	return PrimaryWidgetData.WidgetTheme;
}

void UThematicUiWidget::SetWidgetTheme(UThematicUiThemeDataAsset* NewWidgetTheme)
{
	PrimaryWidgetData.WidgetTheme = NewWidgetTheme;
	
	CalculateAndSetActualWidgetThemeData();
}

const FThematicUiThemeDataOverride& UThematicUiWidget::GetWidgetThemeOverrideData() const
{
	return PrimaryWidgetData.WidgetThemeOverrideData;
}

void UThematicUiWidget::SetWidgetThemeOverrideData(const FThematicUiThemeDataOverride& NewWidgetThemeOverrideData)
{
	PrimaryWidgetData.WidgetThemeOverrideData = NewWidgetThemeOverrideData;
	
	CalculateAndSetActualWidgetThemeData();
}

const FVector2D& UThematicUiWidget::GetMinSizeBoxSize() const
{
	return PrimaryWidgetData.MinSizeBoxSize;
}

void UThematicUiWidget::NativeSetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize)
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

void UThematicUiWidget::SetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize)
{
	PrimaryWidgetData.MinSizeBoxSize = NewMinSizeBoxSize;
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize());
}

const FVector2D& UThematicUiWidget::GetSizeBoxHoveredSizeMultiplier() const
{
	return PrimaryWidgetData.MinSizeBoxHoveredSizeMultiplier;
}

void UThematicUiWidget::SetSizeBoxHoveredSizeMultiplier(const FVector2D& NewGetSizeBoxHoveredSizeMultiplier)
{
	PrimaryWidgetData.MinSizeBoxHoveredSizeMultiplier = NewGetSizeBoxHoveredSizeMultiplier;
	
	if (CurrentTheme == ETuiCurrentTheme::Hovered)
	{
		NativeSetMinSizeBoxSize(GetMinSizeBoxSize()* GetSizeBoxHoveredSizeMultiplier());
	}
}

const FVector2D& UThematicUiWidget::GetSizeBoxPressedSizeMultiplier() const
{
	return PrimaryWidgetData.MinSizeBoxPressedSizeMultiplier;
}

void UThematicUiWidget::SetSizeBoxPressedSizeMultiplier(const FVector2D& NewSizeBoxPressedSizeMultiplier)
{
	PrimaryWidgetData.MinSizeBoxPressedSizeMultiplier = NewSizeBoxPressedSizeMultiplier;
	
	if (CurrentTheme == ETuiCurrentTheme::Pressed)
	{
		NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxPressedSizeMultiplier());
	}
}

bool UThematicUiWidget::GetShouldForceSizeToSizeBoxSize() const
{
	return PrimaryWidgetData.bShouldForceSizeToSizeBoxSize;
}

void UThematicUiWidget::SetShouldForceSizeToSizeBoxSize(bool NewShouldForceSizeToSizeBoxSize)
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

bool UThematicUiWidget::GetIsDisabled() const
{
	return PrimaryWidgetData.bIsDisabled;
}

void UThematicUiWidget::SetIsDisabled(bool NewIsDisabled)
{
	PrimaryWidgetData.bIsDisabled = NewIsDisabled;
	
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

void UThematicUiWidget::CalculateAndSetActualWidgetThemeData()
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

USizeBox* UThematicUiWidget::SpawnSizeBox()
{
	return SizeBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), FName(TEXT("SizeBox")));
}

USizeBoxSlot* UThematicUiWidget::AddWidgetToSizeBox(UWidget* WidgetToAdd)
{
	if (!SizeBox) { return nullptr; }
	
	if (!SizeBox->CanAddMoreChildren()) 
	{
		UE_LOGFMT(LogThematicUI, Warning, "{Name}: Attempting to add child to SizeBox. But SizeBox can not except more children.", GetName());
	}

	return Cast<USizeBoxSlot>(SizeBox->AddChild(WidgetToAdd));
}

bool UThematicUiWidget::Initialize()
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

void UThematicUiWidget::SetThemeDefault()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to normal settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Default;
	
	if (GetIsDisabled())
	{
		SetThemeDisabled();
		return;
	}
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
	
	OnTuiWidgetSetToDefaultTheme.Broadcast(this);
}

void UThematicUiWidget::SetThemeHovered()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to hovered settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Hovered;
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxHoveredSizeMultiplier());
	
	OnTuiWidgetSetToHoveredTheme.Broadcast(this);
}

void UThematicUiWidget::SetThemePressed()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to pressed settings", GetName());
	
	CurrentTheme = ETuiCurrentTheme::Pressed;
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize() * GetSizeBoxPressedSizeMultiplier());
	
	OnTuiWidgetSetToPressedTheme.Broadcast(this);
}

void UThematicUiWidget::SetThemeDisabled()
{
	UE_LOGFMT(LogThematicUI, Log, "{Name} is setting theme to disabled settings", GetName());
	
	NativeSetMinSizeBoxSize(GetMinSizeBoxSize());
	
	OnTuiWidgetSetToDisabledTheme.Broadcast(this);
}

bool UThematicUiWidget::TuiHasUserFocus() const
{
	return (CurrentTheme == ETuiCurrentTheme::Hovered || CurrentTheme == ETuiCurrentTheme::Pressed) && !GetIsDisabled();
}

void UThematicUiWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetIsFocusable(true);
	
	SetMinSizeBoxSize(GetMinSizeBoxSize());
	
	CalculateAndSetActualWidgetThemeData();
	
	SetThemeDefault();
}

void UThematicUiWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UThematicUiWidget::NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{	
	if (GetIsDisabled()) { return; }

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

void UThematicUiWidget::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	
	if (GetIsDisabled()) { return; }
	
	SetThemeHovered();
	BindTriggeringInputActionToClick();
	
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().HoveredTheme.Sound.GetResourceObject()))
	{
		PlaySound(SoundBase);
	}
}

void UThematicUiWidget::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnFocusLost(InFocusEvent);
	
	if (GetIsDisabled()) { return; }
	
	SetThemeDefault();
	UnBindTriggeringInputActionToClick();
	
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().DefaultTheme.Sound.GetResourceObject()))
	{
		PlaySound(SoundBase);
	}
}

void UThematicUiWidget::BindTriggeringInputActionToClick()
{
	if (GetIsDisabled())
	{
		UnBindTriggeringInputActionToClick();
		return;
	}
}

void UThematicUiWidget::UnBindTriggeringInputActionToClick()
{
	for (FUIActionBindingHandle bindHandle : TriggerBindingHandles)
	{
		bindHandle.Unregister();
	}
}

UThematicUiWidget::UThematicUiWidget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	FThematicUiModule& ThematicUiModule = FThematicUiModule::Get();
	
	if (UThematicUiSettings* ThematicUiSettings = ThematicUiModule.GetThematicUiSettings())
	{
		PrimaryWidgetData = ThematicUiSettings->GetDefaultWidgetData();
	}
	
#if WITH_EDITOR
	PaletteCategory = FText::FromString("Thematic Ui");
#endif

}
