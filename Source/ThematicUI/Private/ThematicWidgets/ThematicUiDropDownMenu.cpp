// Fill out your copyright notice in the Description page of Project Settings.



// Includes
	// Compiler Includes
	#include "ThematicWidgets/ThematicUiDropDownMenu.h"

// Engine Library Includes


	// Project Library Includes
	

	// Class Specific Includes
#include <Blueprint/GameViewportSubsystem.h>
#include <Components/Overlay.h>

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/Image.h"
#include "Components/OverlaySlot.h"
#include "Sound/SoundBase.h"
#include "ThematicModule/ThematicUiSettings.h"
#include "ThematicWidgets/ThematicUiButton.h"
#include "ThematicWidgets/ThematicUiDropDownMenuSelection.h"


void UThematicUiDropDownMenu::SetOptions(const TArray<FText>& NewOptions)
{
	Options = NewOptions;
} 

const FSlateBrush& UThematicUiDropDownMenu::GetDropDownArrowBrush() const
{
	return DropDownArrowBrush;
}

void UThematicUiDropDownMenu::SetDropDownArrowBrush(const FSlateBrush& NewDropDownArrowBrush)
{
	DropDownArrowBrush = NewDropDownArrowBrush;
	
	if (DropDownArrowImage)
	{
		DropDownArrowImage->SetBrush(DropDownArrowBrush);
	}
}

const int UThematicUiDropDownMenu::GetSelectedOption(FText& SelectedOption) const
{
	if (Options.IsValidIndex(SelectedIndex))
	{
		SelectedOption = Options[SelectedIndex];
	}
	return SelectedIndex;
}

const FThematicUiMainWidgetData& UThematicUiDropDownMenu::GetSelectionMenuWidgetThemeData() const
{
	return SelectionMenuData.SelectionMenuWidgetThemeData;
}

void UThematicUiDropDownMenu::SetSelectionMenuWidgetThemeData(const FThematicUiMainWidgetData& NewSelectionMenuWidgetThemeData)
{
	SelectionMenuData.SelectionMenuWidgetThemeData = NewSelectionMenuWidgetThemeData;
}

const FVector2D& UThematicUiDropDownMenu::GetSelectionMenuSize() const
{
	return SelectionMenuData.SelectionMenuSize;
}

void UThematicUiDropDownMenu::SetSelectionMenuSize(const FVector2D& NewSelectionMenuSize)
{
	SelectionMenuData.SelectionMenuSize = NewSelectionMenuSize;
}

const FVector2D& UThematicUiDropDownMenu::GetSelectionMenuPosition() const
{
	return SelectionMenuData.SelectionMenuRelativePosition;
}

void UThematicUiDropDownMenu::SetSelectionMenuPosition(const FVector2D& NewSelectionMenuPosition)
{
	SelectionMenuData.SelectionMenuRelativePosition = NewSelectionMenuPosition;
}

float UThematicUiDropDownMenu::GetDelayUntilSelectionMenuDisappearsWithoutUserFocus() const
{
	return SelectionMenuData.DelayUntilSelectionMenuDisappearsWithoutUserFocus;
}

void UThematicUiDropDownMenu::SetDelayUntilSelectionMenuDisappearsWithoutUserFocus(float NewDelayUntilSelectionMenuDisappearsWithoutUserFocus)
{
	SelectionMenuData.DelayUntilSelectionMenuDisappearsWithoutUserFocus = NewDelayUntilSelectionMenuDisappearsWithoutUserFocus;
}

const FMargin& UThematicUiDropDownMenu::GetSelectionMenuOptionsPadding() const
{	
	return SelectionMenuData.SelectionMenuOptionsPadding;
}

void UThematicUiDropDownMenu::SetSelectionMenuOptionsPadding(const FMargin& NewSelectionMenuOptionsPadding)
{
	SelectionMenuData.SelectionMenuOptionsPadding = NewSelectionMenuOptionsPadding;
}

ESelectionMenuBackground UThematicUiDropDownMenu::GetSelectionMenuBackground() const
{
	return SelectionMenuData.SelectionMenuBackground;
}

void UThematicUiDropDownMenu::SetSelectionMenuBackground(ESelectionMenuBackground NewSelectionMenuBackground)
{
	SelectionMenuData.SelectionMenuBackground = NewSelectionMenuBackground;
}

const FSlateBrush& UThematicUiDropDownMenu::GetSelectionMenuBackgroundBrush() const
{
	return SelectionMenuData.BackgroundImageBrush;
}

void UThematicUiDropDownMenu::SetSelectionMenuBackgroundBrush(const FSlateBrush& NewSelectionMenuBackgroundBrush)
{
	SelectionMenuData.BackgroundImageBrush = NewSelectionMenuBackgroundBrush;
}

float UThematicUiDropDownMenu::GetSelectionMenuBackgroundBlurStrength() const
{
	return SelectionMenuData.BackgroundBlurStrength;
}

void UThematicUiDropDownMenu::SetSelectionMenuBackgroundBlurStrength(float NewSelectionMenuBackgroundBlurStrength)
{
	SelectionMenuData.BackgroundBlurStrength = NewSelectionMenuBackgroundBlurStrength;
}

void UThematicUiDropDownMenu::HandleDropDownButtonPressed(UThematicUiButton* PressedButton)
{	
	SelectionMenu = CreateWidget<UThematicUiDropDownMenuSelection>(GetOwningPlayer(), UThematicUiDropDownMenuSelection::StaticClass(), NAME_None);
	
	verifyf(SelectionMenu->IsValidLowLevel(), TEXT("UThematicUiDropDownMenu::HandleDropDownButtonPressed, SelectionMenu == nullptr || Failed To Create"));
	
	SelectionMenu->AddToViewport(MAX_int32 - 100);
	
	SelectionMenu->SetOwningPlayer(GetOwningPlayer());
	SelectionMenu->NativeCreated(this, Options, SelectionMenuData);
	
	SelectionMenu->OnTuiOnOptionSelected.AddUniqueDynamic(this, &UThematicUiDropDownMenu::HandleOptionSelected);
}

void UThematicUiDropDownMenu::HandleOptionSelected(int SelectedOptionIndex)
{
	// BTW THE SelectionMenu WILL DESTROY ITSELF AFTER THIS

	if (Options.IsValidIndex(SelectedOptionIndex))
	{
		SelectedIndex = SelectedOptionIndex;
		
		DropDownButton->SetText(Options[SelectedIndex]);
		
		OnTUiOnSelectionChanged.Broadcast(Options[SelectedIndex], SelectedIndex);
	}
	
	if (SelectionMenu)
	{
	SelectionMenu->OnTuiOnOptionSelected.RemoveDynamic(this, &UThematicUiDropDownMenu::HandleOptionSelected);
	}
	
	if (DropDownButton)
	{
		DropDownButton->SetUserFocus(GetOwningPlayer());
	}
}

UThematicUiDropDownMenu::UThematicUiDropDownMenu(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	FThematicUiModule& ThematicUiModule = FThematicUiModule::Get();
	
	if (UThematicUiSettings* ThematicUiSettings = ThematicUiModule.GetThematicUiSettings())
	{
		DropDownArrowBrush = ThematicUiSettings->GetDefaultDropDownArrowBrush();
		SelectionMenuData = ThematicUiSettings->GetDefaultSelectionMenuData();
	}
}

void UThematicUiDropDownMenu::SetThemeDefault()
{
	Super::SetThemeDefault();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (DropDownButton)
	{
		DropDownButton->SetThemeDefault();
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiDropDownMenu::SetThemeDefault : UThematicUiDropDownMenu::DropDownButton == nullptr");
	}
}

void UThematicUiDropDownMenu::SetThemeHovered()
{
	Super::SetThemeHovered();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (DropDownButton)
	{
		DropDownButton->SetThemeHovered();
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiDropDownMenu::SetThemeHovered : UThematicUiDropDownMenu::DropDownButton == nullptr");
	}
}

void UThematicUiDropDownMenu::SetThemePressed()
{
	Super::SetThemePressed();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (DropDownButton)
	{
		DropDownButton->SetThemePressed();
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiDropDownMenu::SetThemePressed : UThematicUiDropDownMenu::DropDownButton == nullptr");
	}
}

void UThematicUiDropDownMenu::SetThemeDisabled()
{
	Super::SetThemeDisabled();
	
	if (DropDownButton)
	{
		DropDownButton->SetThemeDisabled();
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiDropDownMenu::SetThemeDisabled : UThematicUiDropDownMenu::DropDownButton == nullptr");
	}
}

bool UThematicUiDropDownMenu::Initialize()
{
	bool bIsInitializedThisFrame = Super::Initialize();
	
	if (bIsInitializedThisFrame)
	{
		Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), FName(TEXT("Overlay")));
		AddWidgetToSizeBox(Overlay);
		
		DropDownButton = WidgetTree->ConstructWidget<UThematicUiButton>(UThematicUiButton::StaticClass(), FName(TEXT("DropDownButton")));
		DropDownArrowImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), FName(TEXT("DropDownArrowImage")));
		
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(DropDownButton))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(DropDownArrowImage))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Right);
			overlaySlot->SetVerticalAlignment(VAlign_Center);
		}
	}
	
	return bIsInitializedThisFrame;
}

void UThematicUiDropDownMenu::SetIsDisabled(bool NewIsDisabled)
{
	Super::SetIsDisabled(NewIsDisabled);
	
	DropDownButton->SetIsDisabled(NewIsDisabled);
}

void UThematicUiDropDownMenu::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	// Setup Defaults
	if (DropDownButton)
	{
		DropDownButton->SetPrimaryWidgetData(GetPrimaryWidgetData());
		DropDownButton->SetThemeDefault();
		
		if (Options.IsValidIndex(0))
		{
			DropDownButton->SetText(Options[0]);
		}
	}
	
	if (DropDownArrowImage)
	{
		DropDownArrowImage->SetBrush(DropDownArrowBrush);
		
		if (UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(DropDownArrowImage))
		{
			OverlaySlot->SetPadding(FMargin(0.0f, 0.0f, GetActualThemeData().DefaultTheme.Image.OutlineSettings.Width + 2.0f, 0.0f));
		}
	}
}

void UThematicUiDropDownMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	
	// Bind to Delegates
	DropDownButton->OnTuiButtonClickedDelegate.AddUniqueDynamic(this, &UThematicUiDropDownMenu::HandleDropDownButtonPressed);
}

FReply UThematicUiDropDownMenu::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	if (DropDownButton)
	{
		return FReply::Handled().SetUserFocus(DropDownButton->TakeWidget(), InFocusEvent.GetCause());
	}
	
	return Super::NativeOnFocusReceived(InGeometry, InFocusEvent);
}

void UThematicUiDropDownMenu::NativeDestruct()
{
	Super::NativeDestruct();
	
	DropDownButton->OnTuiButtonClickedDelegate.RemoveDynamic(this, &UThematicUiDropDownMenu::HandleDropDownButtonPressed);
}