// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiSlider.h"

#include <CommonUITypes.h>
#include <ICommonInputModule.h>
#include <Components/Overlay.h>
#include <Components/OverlaySlot.h>
#include <Input/CommonUIInputTypes.h>

#include "Components/Border.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Slider.h"
#include "Kismet/GameplayStatics.h"

#include "Sound/SoundBase.h"
#include "ThematicModule/ThematicUiSettings.h"

const float UThematicUiSlider::GetCurrentValue() const
{
	return SliderData.CurrentValue;
}

void UThematicUiSlider::SetCurrentValue(const float NewCurrentValue)
{
	SliderData.CurrentValue = NewCurrentValue;

	if (Slider)
	{
		Slider->SetValue(GetPercentage());
	}
	if (ProgressBar)
	{
		ProgressBar->SetPercent(GetPercentage());
	}
}

FVector2D UThematicUiSlider::GetValueRange() const
{
	return SliderData.ValueRange;
}

void UThematicUiSlider::SetValueRange(const FVector2D& NewValueRange)
{
	SliderData.ValueRange = NewValueRange;
	
	float Percentage = GetPercentage();
	Percentage = (GetCurrentValue() - GetValueRange().X + GetStepAmount()) / (GetValueRange().Y - GetValueRange().X) - Percentage;
	
	Slider->SetStepSize(Percentage);
	
	SetCurrentValue(CalculateCurrentValue(Slider->GetValue()));
}

float UThematicUiSlider::GetStepAmount() const
{
	return SliderData.StepAmount;
}

void UThematicUiSlider::SetStepAmount(const float NewStepAmount)
{
	SliderData.StepAmount = NewStepAmount;
	
	float Percentage = GetPercentage();
	Percentage = (GetCurrentValue() - GetValueRange().X + GetStepAmount()) / (GetValueRange().Y - GetValueRange().X) - Percentage;
	
	if (Slider)
	{
		Slider->SetStepSize(Percentage);
	}
}

const bool UThematicUiSlider::GetIsHorizontal() const
{
	return SliderData.bIsHorizontal;
}

void UThematicUiSlider::SetIsHorizontal(const bool NewbIsHorizontal)
{
	SliderData.bIsHorizontal = NewbIsHorizontal;
	
	if (ProgressBar)
	{
		EProgressBarFillType::Type BarFillType = (GetIsHorizontal()) ? EProgressBarFillType::Type::LeftToRight : EProgressBarFillType::Type::BottomToTop;
		ProgressBar->SetBarFillType(BarFillType);
	}
}

const FVector2D& UThematicUiSlider::GetThumbSize() const
{
	return SliderData.ThumbSize;
}

void UThematicUiSlider::SetThumbSize(const FVector2D& NewThumbSize)
{
	SliderData.ThumbSize = NewThumbSize;
}


const FText& UThematicUiSlider::GetText() const
{
	return SliderData.Text;
}

void UThematicUiSlider::SetText(const FText& NewText)
{
	SliderData.Text = NewText;
	
#define LOCTEXT_NAMESPACE "Text"
	FText ActualText = GetText();
	FText Delimiter = (GetAutoInsertDelimiter()) ? FText::FromString(": ") : FText();
	FText Value = (GetShowValueAsPercentage()) ? FText::AsNumber(GetPercentage() * 100.0f) : FText::AsNumber(GetCurrentValue());
	FText Percentage = (GetShowValueAsPercentage()) ? FText::FromString("%") : FText();
	FFormatNamedArguments Args;
	Args.Add(TEXT("Text"), ActualText);
	Args.Add(TEXT("Delimiter"), Delimiter);
	Args.Add(TEXT("Float"), Value);
	Args.Add(TEXT("Percentage"), Percentage);
	
	switch (GetSliderTextOptions())
	{
	case ESliderTextOptions::NoText:
		ActualText = FText();
		break;
	case ESliderTextOptions::AlwaysShowValueAsText:
		ActualText = FText().Format(LOCTEXT("Text", "{Float}{Percentage}"), Args);
		break;
	case ESliderTextOptions::AlwaysShowTextNeverValue:
		ActualText = FText().Format(LOCTEXT("Text", "{Text}"), Args);
		break;
	case ESliderTextOptions::OnlyShowValueWithOtherText:
		if (!ActualText.IsEmptyOrWhitespace())
		{
			ActualText = FText().Format(LOCTEXT("Text", "{Text}{Delimiter}{Float}{Percentage}"), Args);
		}
		else
		{
			ActualText = FText();
		}
		break;
	case ESliderTextOptions::AlwaysShowTextAndValue:
		if (ActualText.IsEmptyOrWhitespace())
		{
			ActualText = FText().Format(LOCTEXT("Text", "{Float}{Percentage}"), Args);
		}
		else
		{
			ActualText = FText().Format(LOCTEXT("Text", "{Text}{Delimiter}{Float}{Percentage}"), Args);
		}
		break;
	}
	
	if (TextBlock)
	{
		TextBlock->SetText(ActualText);
		return;
	}
#undef LOCTEXT_NAMESPACE
}

ESliderTextOptions UThematicUiSlider::GetSliderTextOptions() const
{
	return SliderData.SliderTextOptions;
}

void UThematicUiSlider::SetSliderTextOptions(ESliderTextOptions NewSliderTextOptions)
{
	SliderData.SliderTextOptions = NewSliderTextOptions;
	SetText(GetText());
}

bool UThematicUiSlider::GetShowValueAsPercentage() const
{
	return SliderData.bShowValueAsPercentage;
}

void UThematicUiSlider::SetShowValueAsPercentage(const bool NewShowValueAsPercentage)
{
	SliderData.bShowValueAsPercentage = NewShowValueAsPercentage;
	SetText(GetText());
}

bool UThematicUiSlider::GetAutoInsertDelimiter() const
{
	return SliderData.bAutoInsertDelimiter;
}

void UThematicUiSlider::SetAutoInsertDelimiter(const bool NewAutoInsertDelimiter)
{
	SliderData.bAutoInsertDelimiter = NewAutoInsertDelimiter;
	SetText(GetText());
}

const float UThematicUiSlider::GetPercentage() const
{
	return ((GetCurrentValue() - GetValueRange().X) / (GetValueRange().Y - GetValueRange().X));
}

const float UThematicUiSlider::CalculateCurrentValue(const float Percentage) const
{
	float Value = GetValueRange().Y - GetValueRange().X;
	Value *= Percentage;
	Value += GetValueRange().X;
	Value = FMath::Clamp(Value, GetValueRange().X, GetValueRange().Y);
	return Value;
}

void UThematicUiSlider::HandleFloatValueChanged(const float NewValue)
{
	if (GetIsDisabled())
	{
		SetCurrentValue(GetCurrentValue());
		return;
	}

	SetCurrentValue(CalculateCurrentValue(NewValue));
	SetText(GetText());
	TUiOnValueChanged.Broadcast(GetCurrentValue());
}

void UThematicUiSlider::HandleControllerFocus()
{
	if (GetIsDisabled()) { return; }
	
	SetThemePressed();
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().PressedTheme.Sound.GetResourceObject()))
		PlaySound(SoundBase);
}

void UThematicUiSlider::HandleControllerUnFocused()
{
	if (Slider->HasAnyUserFocus())
		SetThemeHovered();
}

void UThematicUiSlider::HandleControllerToggled()
{
	if (CurrentTheme == ETuiCurrentTheme::Pressed && TuiHasUserFocus())
	{
		HandleControllerUnFocused();
		
		ResetDefaultNavigation();
	}
	else if (CurrentTheme == ETuiCurrentTheme::Hovered && TuiHasUserFocus())
	{
		HandleControllerFocus();
	
		GetDefaultNavigationRules();
		
		FCustomWidgetNavigationDelegate subtractionDelegate; subtractionDelegate.BindDynamic(this, &ThisClass::HandleSubtractSliderValue);
		FCustomWidgetNavigationDelegate additionDelegate; additionDelegate.BindDynamic(this, &ThisClass::HandleAddSliderValue);
		
		SetNavigationRuleCustom(EUINavigation::Left, subtractionDelegate);
		SetNavigationRuleCustom(EUINavigation::Right, additionDelegate);
	}
}

UWidget* UThematicUiSlider::HandleAddSliderValue(EUINavigation NavigationDirection)
{
	if (TuiHasUserFocus())
	{
		SetCurrentValue(GetCurrentValue() + GetStepAmount());
	}
	
	return this;
}

UWidget* UThematicUiSlider::HandleSubtractSliderValue(EUINavigation NavigationDirection)
{
	if (TuiHasUserFocus())
	{
		SetCurrentValue(GetCurrentValue() - GetStepAmount());
	}
	
	return this;
}

void UThematicUiSlider::GetDefaultNavigationRules()
{
	if (Navigation)
	{
		DefaultLeftNavigationData = Navigation->Left;
		DefaultRightNavigationData = Navigation->Right;
	}
	else
	{
		DefaultLeftNavigationData = FWidgetNavigationData(EUINavigationRule::Escape, NAME_None, nullptr, FCustomWidgetNavigationDelegate());
		DefaultRightNavigationData = FWidgetNavigationData(EUINavigationRule::Escape, NAME_None, nullptr, FCustomWidgetNavigationDelegate());
	}
}

void UThematicUiSlider::ResetDefaultNavigation()
{
	switch (DefaultLeftNavigationData.Rule)
	{
	case EUINavigationRule::Custom:
		SetNavigationRuleCustom(EUINavigation::Left, DefaultLeftNavigationData.CustomDelegate);
		break;
		
	case EUINavigationRule::CustomBoundary:
		SetNavigationRuleCustomBoundary(EUINavigation::Left, DefaultLeftNavigationData.CustomDelegate);
		break;
	case EUINavigationRule::Explicit:
		SetNavigationRuleExplicit(EUINavigation::Left, DefaultLeftNavigationData.Widget.Get());
		break;
		
	default:
		SetNavigationRuleBase(EUINavigation::Left, DefaultLeftNavigationData.Rule);
		break;
	}
	
	switch (DefaultRightNavigationData.Rule)
	{
	case EUINavigationRule::Custom:
		SetNavigationRuleCustom(EUINavigation::Right, DefaultRightNavigationData.CustomDelegate);
		break;
		
	case EUINavigationRule::CustomBoundary:
		SetNavigationRuleCustomBoundary(EUINavigation::Right, DefaultRightNavigationData.CustomDelegate);
		break;
	case EUINavigationRule::Explicit:
		SetNavigationRuleExplicit(EUINavigation::Right, DefaultRightNavigationData.Widget.Get());
		break;
		
	default:
		SetNavigationRuleBase(EUINavigation::Right, DefaultRightNavigationData.Rule);
		break;
	}
}

UThematicUiSlider::UThematicUiSlider(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	FThematicUiModule& ThematicUiModule = FThematicUiModule::Get();
	
	if (UThematicUiSettings* ThematicUiSettings = ThematicUiModule.GetThematicUiSettings())
	{
		SliderData = ThematicUiSettings->GetDefaultSliderData();	
	}
}

bool UThematicUiSlider::Initialize()
{
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), FName(TEXT("Overlay")));
		AddWidgetToSizeBox(Overlay);
		
		ProgressBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), FName(TEXT("ProgressBar")));
		Slider = WidgetTree->ConstructWidget<USlider>(USlider::StaticClass(), FName(TEXT("Slider")));
		TextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(TEXT("TextBlock")));
		
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(ProgressBar))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
			
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(Slider))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(TextBlock))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Center);
			overlaySlot->SetVerticalAlignment(VAlign_Center);
		}
	}
	
	return bInitializedThisCall;
}

void UThematicUiSlider::SetIsDisabled(bool NewIsDisabled)
{
	Super::SetIsDisabled(NewIsDisabled);
	
	if (NewIsDisabled)
	{
		ResetDefaultNavigation();
	}
}

void UThematicUiSlider::SetThemeDefault()
{
	Super::SetThemeDefault();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Slider && ProgressBar && TextBlock)
	{
		// Set Slider
		FSliderStyle SliderStyle;
		
		// Setup Bar Style
		FSlateBrush BarBrush = GetActualThemeData().DefaultTheme.Image;
		BarBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
		SliderStyle.SetNormalBarImage(BarBrush);
		SliderStyle.SetHoveredBarImage(BarBrush);
		SliderStyle.SetDisabledBarImage(BarBrush);
		
		// Setup Thumb Style
		FSlateBrush ThumbBrush = GetActualThemeData().DefaultTheme.Image;
		ThumbBrush.ImageSize = GetThumbSize();
		ThumbBrush.OutlineSettings.CornerRadii = GetActualThemeData().DefaultTheme.Image.OutlineSettings.CornerRadii / 3;
		ThumbBrush.TintColor = GetActualThemeData().DefaultTheme.FillColor;
		SliderStyle.SetNormalThumbImage(ThumbBrush);
		SliderStyle.SetHoveredThumbImage(ThumbBrush);
		SliderStyle.SetDisabledThumbImage(ThumbBrush);
		
		Slider->SetWidgetStyle(SliderStyle);
		
		// Set Progress Bar
		FProgressBarStyle BarStyle;
		
		// Set BackgroundImage
		BarStyle.SetBackgroundImage(GetActualThemeData().DefaultTheme.Image);
		
		// Set FillImage
		FSlateBrush FillBrush = GetActualThemeData().DefaultTheme.Image;
		FillBrush.TintColor = GetActualThemeData().DefaultTheme.FillColor;
		BarStyle.SetFillImage(FillBrush);
		
		ProgressBar->SetWidgetStyle(BarStyle);
		
		// Set TextBlock
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiSlider::SetThemeDefault : UThematicUiSlider::Slider == nullptr || UThematicUiSlider::ProgressBar == nullptr || UThematicUiSlider::TextBlock == nullptr");
	}
}

void UThematicUiSlider::SetThemeHovered()
{
	Super::SetThemeHovered();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Slider && ProgressBar && TextBlock)
	{
		// Set Slider
		FSliderStyle SliderStyle;
		
		// Setup Bar Style
		FSlateBrush BarBrush = GetActualThemeData().HoveredTheme.Image;
		BarBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
		SliderStyle.SetNormalBarImage(BarBrush);
		SliderStyle.SetHoveredBarImage(BarBrush);
		SliderStyle.SetDisabledBarImage(BarBrush);
		
		// Setup Thumb Style
		FSlateBrush ThumbBrush = GetActualThemeData().HoveredTheme.Image;
		ThumbBrush.ImageSize = GetThumbSize();
		ThumbBrush.OutlineSettings.CornerRadii = GetActualThemeData().HoveredTheme.Image.OutlineSettings.CornerRadii / 3;
		ThumbBrush.TintColor = GetActualThemeData().HoveredTheme.FillColor;
		SliderStyle.SetNormalThumbImage(ThumbBrush);
		SliderStyle.SetHoveredThumbImage(ThumbBrush);
		SliderStyle.SetDisabledThumbImage(ThumbBrush);
		
		Slider->SetWidgetStyle(SliderStyle);
		
		// Set Progress Bar
		FProgressBarStyle BarStyle;
		
		// Set BackgroundImage
		BarStyle.SetBackgroundImage(GetActualThemeData().HoveredTheme.Image);
		
		// Set FillImage
		FSlateBrush FillBrush = GetActualThemeData().HoveredTheme.Image;
		FillBrush.TintColor = GetActualThemeData().HoveredTheme.FillColor;
		BarStyle.SetFillImage(FillBrush);
		
		ProgressBar->SetWidgetStyle(BarStyle);

		// Set TextBlock
		FSlateFontInfo FontInfo = GetActualThemeData().HoveredTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().HoveredTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiSlider::SetThemeHovered : UThematicUiSlider::Slider == nullptr || UThematicUiSlider::ProgressBar == nullptr || UThematicUiSlider::TextBlock == nullptr");
	}
}

void UThematicUiSlider::SetThemePressed()
{
	Super::SetThemePressed();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Slider && ProgressBar && TextBlock)
	{
		// Set Slider
		FSliderStyle SliderStyle;
		
		// Setup Bar Style
		FSlateBrush BarBrush = GetActualThemeData().PressedTheme.Image;
		BarBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
		SliderStyle.SetNormalBarImage(BarBrush);
		SliderStyle.SetHoveredBarImage(BarBrush);
		SliderStyle.SetDisabledBarImage(BarBrush);
		
		// Setup Thumb Style
		FSlateBrush ThumbBrush = GetActualThemeData().PressedTheme.Image;
		ThumbBrush.ImageSize = GetThumbSize();
		ThumbBrush.OutlineSettings.CornerRadii = GetActualThemeData().PressedTheme.Image.OutlineSettings.CornerRadii / 3;
		ThumbBrush.TintColor = GetActualThemeData().PressedTheme.FillColor;
		SliderStyle.SetNormalThumbImage(ThumbBrush);
		SliderStyle.SetHoveredThumbImage(ThumbBrush);
		SliderStyle.SetDisabledThumbImage(ThumbBrush);
		
		Slider->SetWidgetStyle(SliderStyle);
		
		// Set Progress Bar
		FProgressBarStyle BarStyle;
		
		// Set BackgroundImage
		BarStyle.SetBackgroundImage(GetActualThemeData().PressedTheme.Image);
		
		// Set FillImage
		FSlateBrush FillBrush = GetActualThemeData().PressedTheme.Image;
		FillBrush.TintColor = GetActualThemeData().PressedTheme.FillColor;
		BarStyle.SetFillImage(FillBrush);
		
		ProgressBar->SetWidgetStyle(BarStyle);
		
		// Set TextBlock
		FSlateFontInfo FontInfo = GetActualThemeData().PressedTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().PressedTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiSlider::SetThemePressed : UThematicUiSlider::Slider == nullptr || UThematicUiSlider::ProgressBar == nullptr || UThematicUiSlider::TextBlock == nullptr");
	}
}

void UThematicUiSlider::SetThemeDisabled()
{
	Super::SetThemeDisabled();
	
	if (Slider && ProgressBar && TextBlock)
	{
		// Set Slider
		FSliderStyle SliderStyle;
		
		// Setup Bar Style
		FSlateBrush BarBrush = GetActualThemeData().DisabledTheme.Image;
		BarBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
		SliderStyle.SetNormalBarImage(BarBrush);
		SliderStyle.SetHoveredBarImage(BarBrush);
		SliderStyle.SetDisabledBarImage(BarBrush);
		
		// Setup Thumb Style
		FSlateBrush ThumbBrush = GetActualThemeData().DisabledTheme.Image;
		ThumbBrush.ImageSize = GetThumbSize();
		ThumbBrush.OutlineSettings.CornerRadii = GetActualThemeData().DisabledTheme.Image.OutlineSettings.CornerRadii / 3;
		ThumbBrush.TintColor = GetActualThemeData().DisabledTheme.FillColor;
		SliderStyle.SetNormalThumbImage(ThumbBrush);
		SliderStyle.SetHoveredThumbImage(ThumbBrush);
		SliderStyle.SetDisabledThumbImage(ThumbBrush);
		
		Slider->SetWidgetStyle(SliderStyle);
		
		// Set Progress Bar
		FProgressBarStyle BarStyle;
		
		// Set BackgroundImage
		BarStyle.SetBackgroundImage(GetActualThemeData().DisabledTheme.Image);
		
		// Set FillImage
		FSlateBrush FillBrush = GetActualThemeData().DisabledTheme.Image;
		FillBrush.TintColor = GetActualThemeData().DisabledTheme.FillColor;
		BarStyle.SetFillImage(FillBrush);
		
		ProgressBar->SetWidgetStyle(BarStyle);
		
		// Set TextBlock
		FSlateFontInfo FontInfo = GetActualThemeData().DisabledTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DisabledTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiSlider::SetThemeDisabled : UThematicUiSlider::Slider == nullptr || UThematicUiSlider::ProgressBar == nullptr || UThematicUiSlider::TextBlock == nullptr");
	}
}

void UThematicUiSlider::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetCurrentValue(CalculateCurrentValue(GetPercentage()));
	
	if (TextBlock)
	{
		SetText(GetText());
	}
	if (Slider)
	{
		Slider->SetValue(GetPercentage());
	}
	if (ProgressBar)
	{
		ProgressBar->SetPercent(GetPercentage());
		EProgressBarFillType::Type BarFillType = (GetIsHorizontal()) ? EProgressBarFillType::Type::LeftToRight : EProgressBarFillType::Type::BottomToTop;
		ProgressBar->SetBarFillType(BarFillType);
	}
}

void UThematicUiSlider::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (Slider)
	{
		Slider->OnValueChanged.AddUniqueDynamic(this, &UThematicUiSlider::HandleFloatValueChanged);
		Slider->OnControllerCaptureBegin.AddUniqueDynamic(this, &UThematicUiSlider::HandleControllerFocus);
		Slider->OnControllerCaptureEnd.AddUniqueDynamic(this, &UThematicUiSlider::HandleControllerUnFocused);
	}
	SetStepAmount(GetStepAmount());
	
	GetDefaultNavigationRules();
}

FReply UThematicUiSlider::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	if (Slider)
	{
		return FReply::Handled().SetUserFocus(Slider->TakeWidget(), InFocusEvent.GetCause());
	}
	
	return Super::NativeOnFocusReceived(InGeometry, InFocusEvent);
}

void UThematicUiSlider::BindTriggeringInputActionToClick()
{
	Super::BindTriggeringInputActionToClick();

	if (CommonUI::IsEnhancedInputSupportEnabled() && TriggeringEnhancedInputAction)
	{
		FBindUIActionArgs BindArgs(TriggeringEnhancedInputAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleControllerToggled));
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
	
	
	
	FDataTableRowHandle defaultTriggerAction = ICommonInputModule::Get().GetSettings().GetDefaultClickAction();
	UInputAction* defaultTriggerInputAction = FThematicUiModule::Get().GetThematicUiSettings()->GetDefaultClickInputAction();
	
	if (defaultTriggerInputAction && ICommonInputModule::Get().GetSettings().GetEnableEnhancedInputSupport())
	{
		FThematicUiModule::BindMappingContext(this);
	
		FBindUIActionArgs BindArgs(defaultTriggerInputAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleControllerToggled));
		
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;
		BindArgs.bIsPersistent = true;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
	else if (!defaultTriggerAction.IsNull())
	{
		FBindUIActionArgs BindArgs(defaultTriggerAction, false, FSimpleDelegate::CreateUObject(this, &ThisClass::HandleControllerToggled));
		
		BindArgs.OnExecuteAction.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionPressed.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.OnHoldActionReleased.BindUObject(this, &ThisClass::HandleControllerToggled);
		BindArgs.bIsPersistent = bIsPersistentBinding;
		BindArgs.InputMode = OverrideInputMode;
		BindArgs.bIsPersistent = true;

		TriggerBindingHandles.Add(RegisterUIActionBinding(BindArgs));
	}
}

void UThematicUiSlider::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
	
	ResetDefaultNavigation();
}

FReply UThematicUiSlider::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.GetKey() == EKeys::SpaceBar || InKeyEvent.GetKey() == EKeys::Enter)
	{
		if (GetIsDisabled())
		{
			return FReply::Handled();
		}
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
