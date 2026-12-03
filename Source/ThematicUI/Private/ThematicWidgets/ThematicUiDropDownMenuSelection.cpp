// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiDropDownMenuSelection.h"

#include <Components/CanvasPanel.h>
#include <Components/CanvasPanelSlot.h>
#include <Components/Overlay.h>
#include <Components/OverlaySlot.h>
#include <Components/SizeBox.h>
#include <Components/SizeBoxSlot.h>

#include "Components/ScrollBox.h"
#include "Blueprint/SlateBlueprintLibrary.h"
#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/BackgroundBlur.h"
#include "Components/Image.h"
#include "Components/ScrollBoxSlot.h"

#include "ThematicWidgets/ThematicUiButton.h"

bool UThematicUiDropDownMenuSelection::CheckUserFocus()
{
	TArray<TObjectPtr<UThematicUiButton>> Buttons;
	
	SelectionButtonsMap.GetKeys(Buttons);
	
	for (UThematicUiButton* Button : Buttons)
	{
		if (Button->TuiHasUserFocus())
		{
			return true;
		}
	}

	return false;
}

void UThematicUiDropDownMenuSelection::HandleTickCheckForUserFocus()
{
	if (CheckUserFocus())
	{
		return;
	}
	else
	{
		HandleOptionSelected(-1);
	}
}

void UThematicUiDropDownMenuSelection::CreateOptionButtons()
{
	for (int i = 0; i < Options.Num(); i++)
	{
		UThematicUiButton* Button = WidgetTree->ConstructWidget<UThematicUiButton>(UThematicUiButton::StaticClass(), NAME_None);
		
		verifyf(Button != nullptr, TEXT("UThematicUiDropDownMenuSelection::NativeCreated, Button Created For Options Menu == nullptr"));
		
		ScrollBox->AddChild(Button);
		Button->SetPrimaryWidgetData(SelectionMenuData.SelectionMenuWidgetThemeData);
		Button->SetText(Options[i]);
		
		SelectionButtonsMap.Add(Button, i);
		
		if (i == 0)
		{
			Button->SetFocus();
		}
		
		if (UScrollBoxSlot* ScrollBoxSlot = UWidgetLayoutLibrary::SlotAsScrollBoxSlot(Button))
		{
			ScrollBoxSlot->SetPadding(SelectionMenuData.SelectionMenuOptionsPadding);
		}
		
		Button->OnTuiButtonClickedDelegate.AddUniqueDynamic(this, &ThisClass::HandleOptionSelected);
		Button->OnTuiInteractableSetToHoveredTheme.AddUniqueDynamic(this, &ThisClass::HandleOptionButtonFocused);
	}
}

void UThematicUiDropDownMenuSelection::SetupButtonNavigation()
{
	TArray<TObjectPtr<UThematicUiButton>> Buttons;
	SelectionButtonsMap.GetKeys(Buttons);
	
	for (int i = 0; i < Buttons.Num(); i++)
	{
		Buttons[i]->SetAllNavigationRules(EUINavigationRule::Stop, NAME_None);
		
		if (i == 0)
		{
			Buttons[i]->SetNavigationRuleBase(EUINavigation::Up, EUINavigationRule::Escape);
		}
		else if (i == Buttons.Num() - 1)
		{
			Buttons[i]->SetNavigationRuleBase(EUINavigation::Down, EUINavigationRule::Escape);
		}
		
		if (Buttons.IsValidIndex(i - 1))
		{
			Buttons[i]->SetNavigationRuleExplicit(EUINavigation::Up, Buttons[i - 1]);
		}
		if (Buttons.IsValidIndex(i + 1))
		{
			Buttons[i]->SetNavigationRuleExplicit(EUINavigation::Down, Buttons[i + 1]);
		}
	}
	
	if (Buttons.IsValidIndex(0))
	{
		Buttons[0]->SetFocus();
	}
}

void UThematicUiDropDownMenuSelection::HandleOptionSelected(UThematicUiButton* ButtonPressed)
{
	if (SelectionButtonsMap.Find(ButtonPressed))
	{
		HandleOptionSelected(SelectionButtonsMap.FindRef(ButtonPressed));
	}
}

void UThematicUiDropDownMenuSelection::HandleOptionButtonFocused(UThematicUiInteractable* Interactable)
{
	ScrollBox->ScrollWidgetIntoView(Interactable, true, EDescendantScrollDestination::IntoView, 5);
}

void UThematicUiDropDownMenuSelection::HandleOptionSelected(int32 SelectedIndex)
{
	OnTuiOnOptionSelected.Broadcast(SelectedIndex);

	TArray<TObjectPtr<UThematicUiButton>> Buttons;
	SelectionButtonsMap.GetKeys(Buttons);
	
	for (UThematicUiButton* Button : Buttons)
	{
		Button->OnTuiButtonClickedDelegate.RemoveDynamic(this, &ThisClass::HandleOptionSelected);
	}
	
	RemoveFromParent();
}

void UThematicUiDropDownMenuSelection::UpdatePosition()
{
	if (!OwningDropDownMenuRef)
	{
		return;
	}

	FVector2D PixelPosition;
	FVector2D ViewportPosition;
	USlateBlueprintLibrary::LocalToViewport(GetWorld(), OwningDropDownMenuRef->GetTickSpaceGeometry(), FVector2D::ZeroVector, PixelPosition, ViewportPosition);
	FVector2D SelectionMenuPosition = ViewportPosition;
	SelectionMenuPosition += SelectionMenuData.SelectionMenuRelativePosition;
	
	SetRenderTranslation(SelectionMenuPosition);
}

bool UThematicUiDropDownMenuSelection::Initialize()
{

	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		// Create Canvas Panel, as the root widget, since this widget requires a CanvasPanel on top to ensure everything is scaled correctly.
		CanvasPanel = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), FName(TEXT("CanvasPanel")));
		WidgetTree->RootWidget = CanvasPanel;
		if (UCanvasPanelSlot* CanvasPanelSlot = Cast<UCanvasPanelSlot>(CanvasPanel->AddChild(SpawnSizeBox())))
		{
			CanvasPanelSlot->SetAutoSize(true);
		}
		
		// Do the rest of the widget initialization similar to the old blueprint verision.
		Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), FName(TEXT("Overlay")));
		AddWidgetToSizeBox(Overlay);
		
		BackgroundBlur = WidgetTree->ConstructWidget<UBackgroundBlur>(UBackgroundBlur::StaticClass(), FName(TEXT("BackgroundBlur")));
		BackgroundImage = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), FName(TEXT("BackgroundImage")));
		ScrollBox = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass(), FName(TEXT("ScrollBox")));
		
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(BackgroundBlur))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(BackgroundImage))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(ScrollBox))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
	}
	
	return bInitializedThisCall;
}

void UThematicUiDropDownMenuSelection::NativeCreated(UThematicUiDropDownMenu* OwnerMenu, TArray<FText>& OptionsArray, const FThematicUISelectionMenuData& NewData)
{
	OwningDropDownMenuRef = OwnerMenu;
	
	Options = OptionsArray;
	
	SelectionMenuData = NewData;
	
	SelectionMenuData.SelectionMenuWidgetThemeData.bShouldForceSizeToSizeBoxSize = true;
	
	SetPrimaryWidgetData(SelectionMenuData.SelectionMenuWidgetThemeData);
	
	SetMinSizeBoxSize(SelectionMenuData.SelectionMenuSize);
	
	switch (SelectionMenuData.SelectionMenuBackground)
	{
		case ESelectionMenuBackground::None:
		{
			BackgroundBlur->SetVisibility(ESlateVisibility::Collapsed);
			BackgroundImage->SetVisibility(ESlateVisibility::Collapsed);
			break;
		}
		case ESelectionMenuBackground::Image:
		{
			BackgroundBlur->SetVisibility(ESlateVisibility::Collapsed);
			BackgroundImage->SetBrush(SelectionMenuData.BackgroundImageBrush);
			break;
		}
		case ESelectionMenuBackground::BackgroundBlur:
		{
			BackgroundBlur->SetBlurStrength(SelectionMenuData.BackgroundBlurStrength);
			BackgroundImage->SetVisibility(ESlateVisibility::Collapsed);
			break;
		}
	}
	
	UpdatePosition();
	CreateOptionButtons();
	SetupButtonNavigation();
}

bool UThematicUiDropDownMenuSelection::TuiHasUserFocus() const
{
	TArray<UWidget*> TuiWidgets = ScrollBox->GetAllChildren();
	for (UWidget* Widget : TuiWidgets)
	{
		if (UThematicUiInteractable* ThematicUiWidget = Cast<UThematicUiInteractable>(Widget))
		{
			if (ThematicUiWidget->TuiHasUserFocus())
			{
				return true;
			}
		}
	}

	return false;
}

void UThematicUiDropDownMenuSelection::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	
	if ((CurrentFixedTickTime += InDeltaTime) >= FixedTickTime)
	{
		HandleTickCheckForUserFocus();
		CurrentFixedTickTime -= FixedTickTime;
	}
}

void UThematicUiDropDownMenuSelection::NativeDestruct()
{
	Super::NativeDestruct();
}
