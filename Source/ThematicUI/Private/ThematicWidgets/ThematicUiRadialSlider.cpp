// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiRadialSlider.h"

#include <CommonUITypes.h>
#include <ICommonInputModule.h>
#include <Components/Overlay.h>
#include <Input/CommonUIInputTypes.h>

#include "Blueprint/WidgetLayoutLibrary.h"
#include "Components/RadialSlider.h"
#include "Components/Image.h"
#include "Components/OverlaySlot.h"
#include "Components/TextBlock.h"

#include "Sound/SoundBase.h"
#include "ThematicModule/ThematicUiSettings.h"

const float UThematicUiRadialSlider::GetCurrentValue() const
{
	return RadialSliderData.CurrentValue;
}

void UThematicUiRadialSlider::SetCurrentValue(const float NewCurrentValue)
{
	RadialSliderData.CurrentValue = NewCurrentValue;
	
	if (RadialSlider)
	{
		RadialSlider->SetValue(GetPercentage());
	}
	
	SetText(GetText());
}

const FVector2D& UThematicUiRadialSlider::GetValueRange() const
{
	return RadialSliderData.ValueRange;
}

void UThematicUiRadialSlider::SetValueRange(const FVector2D& NewValueRange)
{
	RadialSliderData.ValueRange = NewValueRange;
	
	float Percentage = GetPercentage();
	Percentage = (GetCurrentValue() - GetValueRange().X + GetStepAmount()) / (GetValueRange().Y - GetValueRange().X) - Percentage;
	
	RadialSlider->StepSize = Percentage;
	
	SetCurrentValue(CalculateCurrentValue(Percentage));
}

const float UThematicUiRadialSlider::GetStepAmount() const
{
	return RadialSliderData.StepAmount;
}

void UThematicUiRadialSlider::SetStepAmount(const float NewStepAmount)
{
	RadialSliderData.StepAmount = NewStepAmount;
	
	float Percentage = GetPercentage();
	Percentage = (GetCurrentValue() - GetValueRange().X + GetStepAmount()) / (GetValueRange().Y - GetValueRange().X) - Percentage;
	
	if (RadialSlider)
	{
		RadialSlider->SetStepSize(Percentage);
	}
}

const FVector2D& UThematicUiRadialSlider::GetStartAndEndAngles() const
{
	return RadialSliderData.StartAndEndAngles;
}

void UThematicUiRadialSlider::SetStartAndEndAngles(const FVector2D& NewStartAndEndAngles)
{
	RadialSliderData.StartAndEndAngles = NewStartAndEndAngles;
	
	if (RadialSlider)
	{
		RadialSlider->SetSliderHandleStartAngle(GetStartAndEndAngles().X);
		RadialSlider->SetSliderHandleEndAngle(GetStartAndEndAngles().Y);
	}
}

const float UThematicUiRadialSlider::GetBarThickness() const
{
	return RadialSliderData.BarThickness;
}

void UThematicUiRadialSlider::SetBarThickness(const float NewBarThickness)
{
	RadialSliderData.BarThickness = NewBarThickness;
	
	if (RadialSlider)
	{
		RadialSlider->WidgetStyle.BarThickness = GetBarThickness();
	}
}

const bool UThematicUiRadialSlider::GetShowSliderThumb() const
{
	return RadialSliderData.bShowSliderThumb;
}

void UThematicUiRadialSlider::SetShowSliderThumb(const bool bNewShowSliderThumb)
{
	RadialSliderData.bShowSliderThumb = bNewShowSliderThumb;
	
	if (RadialSlider)
	{
		RadialSlider->SetShowSliderHandle(GetShowSliderThumb());
	}
}

const bool UThematicUiRadialSlider::GetShowSliderHandle() const
{
	return RadialSliderData.bShowSliderHandle;
}

void UThematicUiRadialSlider::SetShowSliderHandle(const bool bNewShowSliderHandle)
{
	RadialSliderData.bShowSliderHandle = bNewShowSliderHandle;
	
	if (RadialSlider)
	{
		RadialSlider->SetShowSliderHand(GetShowSliderHandle());
	}
}

const FSlateBrush& UThematicUiRadialSlider::GetThumbImage() const
{
	return RadialSliderData.ThumbImage;
}

void UThematicUiRadialSlider::SetThumbImage(const FSlateBrush& NewThumbImage)
{
	RadialSliderData.ThumbImage = NewThumbImage;
	
	if (RadialSlider)
	{
		FSlateBrush ThumbBrush = GetThumbImage();
		ThumbBrush.TintColor = ThumbBrush.TintColor.GetSpecifiedColor() * GetActualThemeData().DefaultTheme.Image.TintColor.GetSpecifiedColor();
		RadialSlider->WidgetStyle.NormalThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.HoveredThumbImage = ThumbBrush;
	}
}

const FSlateColor& UThematicUiRadialSlider::GetSliderHandleColor() const
{
	return RadialSliderData.SliderHandleColor;
}

void UThematicUiRadialSlider::SetSliderHandleColor(const FSlateColor& NewSliderHandleColor)
{
	RadialSliderData.SliderHandleColor = NewSliderHandleColor;
	
	if (RadialSlider)
	{
		RadialSlider->SetSliderBarColor(GetSliderHandleColor().GetSpecifiedColor());
	}
}

const float UThematicUiRadialSlider::GetRadialSliderPadding() const
{
	return RadialSliderData.RadialSliderPadding;
}

void UThematicUiRadialSlider::SetRadialSliderPadding(const float NewRadialSliderPadding)
{
	RadialSliderData.RadialSliderPadding = NewRadialSliderPadding;
	
	if (RadialSlider)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(RadialSlider);
		OverlaySlot->SetPadding(GetRadialSliderPadding());
	}
}

const FMargin& UThematicUiRadialSlider::GetImagePadding() const
{
	return RadialSliderData.ImagePadding;
}

void UThematicUiRadialSlider::SetImagePadding(const FMargin& NewImagePadding)
{
	RadialSliderData.ImagePadding = NewImagePadding;
	
	if (Image)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(Image);
		OverlaySlot->SetPadding(GetImagePadding());
	}
}

const EHorizontalAlignment UThematicUiRadialSlider::GetTextHorizontalAlignment() const
{
	return RadialSliderData.TextHorizontalAlignment;
}

void UThematicUiRadialSlider::SetTextHorizontalAlignment(const EHorizontalAlignment& NewTextHorizontalAlignment)
{
	RadialSliderData.TextHorizontalAlignment = NewTextHorizontalAlignment;
	
	if (TextBlock)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(TextBlock);
		OverlaySlot->SetHorizontalAlignment(GetTextHorizontalAlignment());
	}
}

const EVerticalAlignment UThematicUiRadialSlider::GetTextVerticalAlignment() const
{
	return RadialSliderData.TextVerticalAlignment;
}

void UThematicUiRadialSlider::SetTextVerticalAlignment(const EVerticalAlignment& NewTextVerticalAlignment)
{
	RadialSliderData.TextVerticalAlignment = NewTextVerticalAlignment;
	
	if (TextBlock)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(TextBlock);
		OverlaySlot->SetVerticalAlignment(GetTextVerticalAlignment());
	}
}

const FText& UThematicUiRadialSlider::GetText() const
{
	return RadialSliderData.Text;
}

void UThematicUiRadialSlider::SetText(const FText& NewText)
{
	RadialSliderData.Text = NewText;
	
#define LOCTEXT_NAMESPACE "OutputText"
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

const FMargin& UThematicUiRadialSlider::GetTextPadding() const
{
	return RadialSliderData.TextPadding;
}

void UThematicUiRadialSlider::SetTextPadding(const FMargin& NewTextPadding)
{
	RadialSliderData.TextPadding = NewTextPadding;
	
	if (TextBlock)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(TextBlock);
		OverlaySlot->SetPadding(GetTextPadding());
	}
}

ESliderTextOptions UThematicUiRadialSlider::GetSliderTextOptions() const
{
	return RadialSliderData.SliderTextOptions;
}

void UThematicUiRadialSlider::SetSliderTextOptions(ESliderTextOptions NewSliderTextOptions)
{
	RadialSliderData.SliderTextOptions = NewSliderTextOptions;
}

bool UThematicUiRadialSlider::GetShowValueAsPercentage() const
{
	return RadialSliderData.bShowValueAsPercentage;
}

void UThematicUiRadialSlider::SetShowValueAsPercentage(const bool NewbShowValueAsPercentage)
{
	RadialSliderData.bShowValueAsPercentage = NewbShowValueAsPercentage;
	SetText(GetText());
}

bool UThematicUiRadialSlider::GetAutoInsertDelimiter() const
{
	return RadialSliderData.bAutoInsertDelimiter;
}

void UThematicUiRadialSlider::SetAutoInsertDelimiter(const bool NewAutoInsertDelimiter)
{
	RadialSliderData.bAutoInsertDelimiter = NewAutoInsertDelimiter;
	SetText(GetText());
}


const float UThematicUiRadialSlider::GetPercentage() const
{
	return ((GetCurrentValue() - GetValueRange().X) / (GetValueRange().Y - GetValueRange().X));
}

const float UThematicUiRadialSlider::CalculateCurrentValue(const float Percentage) const
{
	float Value = GetValueRange().Y - GetValueRange().X;
	Value *= Percentage;
	Value += GetValueRange().X;
	Value = FMath::Clamp(Value, GetValueRange().X, GetValueRange().Y);
	return Value;
}

void UThematicUiRadialSlider::HandleFloatValueChanged(const float NewValue)
{
	if (GetIsDisabled())
	{
		SetCurrentValue(GetCurrentValue());
		return;
	}

	SetCurrentValue(CalculateCurrentValue(NewValue));
	SetText(GetText());
	TUiValueChanged.Broadcast(GetCurrentValue());
}

void UThematicUiRadialSlider::HandleControllerFocus()
{
if (TuiHasUserFocus())
{
	SetThemePressed();
	if (USoundBase* SoundBase = Cast<USoundBase>(GetActualThemeData().PressedTheme.Sound.GetResourceObject()))
	{
		PlaySound(SoundBase);
	}
}
}

void UThematicUiRadialSlider::HandleControllerUnFocused()
{
	if (TuiHasUserFocus())
	{
		SetThemeHovered();
	}
}

void UThematicUiRadialSlider::HandleControllerToggled()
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

UWidget* UThematicUiRadialSlider::HandleAddSliderValue(EUINavigation NavigationDirection)
{
	if (TuiHasUserFocus())
	{
		SetCurrentValue(GetCurrentValue() + GetStepAmount());
	}
	
	return this;
}

UWidget* UThematicUiRadialSlider::HandleSubtractSliderValue(EUINavigation NavigationDirection)
{
	if (TuiHasUserFocus())
	{
		SetCurrentValue(GetCurrentValue() - GetStepAmount());
	}
	
	return this;
}

void UThematicUiRadialSlider::GetDefaultNavigationRules()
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

void UThematicUiRadialSlider::ResetDefaultNavigation()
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

UThematicUiRadialSlider::UThematicUiRadialSlider(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	FThematicUiModule& ThematicUiModule = FThematicUiModule::Get();
	
	if (UThematicUiSettings* ThematicUiSettings = ThematicUiModule.GetThematicUiSettings())
	{
		RadialSliderData = ThematicUiSettings->GetDefaultRadialSliderData();
		SetMinSizeBoxSize(FVector2D(GetMinSizeBoxSize().X, GetMinSizeBoxSize().X));
		SetShouldForceSizeToSizeBoxSize(true);
	}
}

bool UThematicUiRadialSlider::Initialize()
{
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		Overlay = WidgetTree->ConstructWidget<UOverlay>(UOverlay::StaticClass(), FName(TEXT("Overlay")));
		AddWidgetToSizeBox(Overlay);
		
		Image = WidgetTree->ConstructWidget<UImage>(UImage::StaticClass(), FName(TEXT("Image")));
		RadialSlider = WidgetTree->ConstructWidget<URadialSlider>(URadialSlider::StaticClass(), FName(TEXT("RadialSlider")));
		TextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(TEXT("TextBlock")));
		
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(Image))
		{
			overlaySlot->SetHorizontalAlignment(HAlign_Fill);
			overlaySlot->SetVerticalAlignment(VAlign_Fill);
		}
		if (UOverlaySlot* overlaySlot = Overlay->AddChildToOverlay(RadialSlider))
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

void UThematicUiRadialSlider::SetIsDisabled(bool NewIsDisabled)
{
	Super::SetIsDisabled(NewIsDisabled);
	
	if (NewIsDisabled)
	{
		ResetDefaultNavigation();
	}
}

void UThematicUiRadialSlider::SetThemeDefault()
{
	Super::SetThemeDefault();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (RadialSlider && Image && TextBlock)
	{
		// Set Slider Theme
		FSlateBrush ThumbBrush = GetThumbImage();
		ThumbBrush.TintColor = ThumbBrush.TintColor.GetSpecifiedColor() * GetActualThemeData().DefaultTheme.Image.TintColor.GetSpecifiedColor();
		RadialSlider->WidgetStyle.NormalThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.HoveredThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.DisabledThumbImage = ThumbBrush;
		RadialSlider->SetSliderProgressColor(GetActualThemeData().DefaultTheme.FillColor);
		RadialSlider->SetSliderBarColor(GetSliderHandleColor().GetSpecifiedColor());
		
		// Set Image Theme
		FSlateBrush ImageBrush = GetActualThemeData().DefaultTheme.Image;
		ImageBrush.OutlineSettings.RoundingType = ESlateBrushRoundingType::HalfHeightRadius;
		Image->SetBrush(ImageBrush);
		
		// Set TextBlock Theme
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiRadialSlider::SetThemeDefault : UThematicUiRadialSlider::RadialSlider == nullptr || UThematicUiRadialSlider::Image == nullptr || UThematicUiRadialSlider::TextBlock == nullptr");
	}
}

void UThematicUiRadialSlider::SetThemeHovered()
{
	Super::SetThemeHovered();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (RadialSlider && Image && TextBlock)
	{
		// Set Slider Theme
		FSlateBrush ThumbBrush = GetThumbImage();
		ThumbBrush.TintColor = ThumbBrush.TintColor.GetSpecifiedColor() * GetActualThemeData().HoveredTheme.Image.TintColor.GetSpecifiedColor();
		RadialSlider->WidgetStyle.NormalThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.HoveredThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.DisabledThumbImage = ThumbBrush;
		RadialSlider->SetSliderProgressColor(GetActualThemeData().HoveredTheme.FillColor);
		RadialSlider->SetSliderBarColor(GetActualThemeData().HoveredTheme.Image.TintColor.GetSpecifiedColor());
		
		// Set Image Theme
		FSlateBrush ImageBrush = GetActualThemeData().HoveredTheme.Image;
		ImageBrush.OutlineSettings.RoundingType = ESlateBrushRoundingType::HalfHeightRadius;
		Image->SetBrush(ImageBrush);
		
		// Set TextBlock Theme
		FSlateFontInfo FontInfo = GetActualThemeData().HoveredTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().HoveredTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiRadialSlider::SetThemeHovered : UThematicUiRadialSlider::RadialSlider == nullptr || UThematicUiRadialSlider::Image == nullptr || UThematicUiRadialSlider::TextBlock == nullptr");
	}
}

void UThematicUiRadialSlider::SetThemePressed()
{
	Super::SetThemePressed();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (RadialSlider && Image && TextBlock)
	{
		// Set Slider Theme
		FSlateBrush ThumbBrush = GetThumbImage();
		ThumbBrush.TintColor = ThumbBrush.TintColor.GetSpecifiedColor() * GetActualThemeData().PressedTheme.Image.TintColor.GetSpecifiedColor();
		RadialSlider->WidgetStyle.NormalThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.HoveredThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.DisabledThumbImage = ThumbBrush;
		RadialSlider->SetSliderProgressColor(GetActualThemeData().PressedTheme.FillColor);
		RadialSlider->SetSliderBarColor(GetActualThemeData().PressedTheme.Image.TintColor.GetSpecifiedColor());
		
		// Set Image Theme
		FSlateBrush ImageBrush = GetActualThemeData().PressedTheme.Image;
		ImageBrush.OutlineSettings.RoundingType = ESlateBrushRoundingType::HalfHeightRadius;
		Image->SetBrush(ImageBrush);
		
		// Set TextBlock Theme
		FSlateFontInfo FontInfo = GetActualThemeData().PressedTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().PressedTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiRadialSlider::SetThemePressed : UThematicUiRadialSlider::RadialSlider == nullptr || UThematicUiRadialSlider::Image == nullptr || UThematicUiRadialSlider::TextBlock == nullptr");
	}
}

void UThematicUiRadialSlider::SetThemeDisabled()
{
	Super::SetThemeDisabled();
	
	if (RadialSlider && Image && TextBlock)
	{
		// Set Slider Theme
		FSlateBrush ThumbBrush = GetThumbImage();
		ThumbBrush.TintColor = ThumbBrush.TintColor.GetSpecifiedColor() * GetActualThemeData().DisabledTheme.Image.TintColor.GetSpecifiedColor();
		RadialSlider->WidgetStyle.NormalThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.HoveredThumbImage = ThumbBrush;
		RadialSlider->WidgetStyle.DisabledThumbImage = ThumbBrush;
		RadialSlider->SetSliderProgressColor(GetActualThemeData().DisabledTheme.FillColor);
		RadialSlider->SetSliderBarColor(GetSliderHandleColor().GetSpecifiedColor());
		
		// Set Image Theme
		FSlateBrush ImageBrush = GetActualThemeData().DisabledTheme.Image;
		ImageBrush.OutlineSettings.RoundingType = ESlateBrushRoundingType::HalfHeightRadius;
		Image->SetBrush(ImageBrush);
		
		// Set TextBlock Theme
		FSlateFontInfo FontInfo = GetActualThemeData().DisabledTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DisabledTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiRadialSlider::SetThemeDisabled : UThematicUiRadialSlider::RadialSlider == nullptr || UThematicUiRadialSlider::Image == nullptr || UThematicUiRadialSlider::TextBlock == nullptr");
	}
}

FReply UThematicUiRadialSlider::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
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

void UThematicUiRadialSlider::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	SetCurrentValue(CalculateCurrentValue(GetPercentage()));
	
	if (TextBlock)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(TextBlock);
		OverlaySlot->SetPadding(GetTextPadding());
		OverlaySlot->SetHorizontalAlignment(GetTextHorizontalAlignment());
		OverlaySlot->SetVerticalAlignment(GetTextVerticalAlignment());
		SetText(GetText());
	}
	if (RadialSlider)
	{
		RadialSlider->SetValue(GetPercentage());
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(RadialSlider);
		OverlaySlot->SetPadding(GetRadialSliderPadding());
		RadialSlider->SetSliderHandleStartAngle(GetStartAndEndAngles().X);
		RadialSlider->SetSliderHandleEndAngle(GetStartAndEndAngles().Y);
		RadialSlider->SetShowSliderHand(GetShowSliderHandle());
		RadialSlider->SetShowSliderHandle(GetShowSliderThumb());
		RadialSlider->WidgetStyle.BarThickness = GetBarThickness();
		
		FSlateBrush NoDrawTypeBrush = FSlateBrush();
		NoDrawTypeBrush.DrawAs = ESlateBrushDrawType::NoDrawType;
		RadialSlider->WidgetStyle.NormalBarImage = NoDrawTypeBrush;
		RadialSlider->WidgetStyle.HoveredBarImage = NoDrawTypeBrush;
	}
	if (Image)
	{
		UOverlaySlot* OverlaySlot = UWidgetLayoutLibrary::SlotAsOverlaySlot(Image);
		OverlaySlot->SetPadding(GetImagePadding());
		OverlaySlot->SetHorizontalAlignment(HAlign_Fill);
		OverlaySlot->SetVerticalAlignment(VAlign_Fill);
	}
}

void UThematicUiRadialSlider::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (RadialSlider)
	{
		RadialSlider->OnValueChanged.AddUniqueDynamic(this, &UThematicUiRadialSlider::HandleFloatValueChanged);
		RadialSlider->OnControllerCaptureBegin.AddUniqueDynamic(this, &UThematicUiRadialSlider::HandleControllerFocus);
		RadialSlider->OnControllerCaptureEnd.AddUniqueDynamic(this, &UThematicUiRadialSlider::HandleControllerUnFocused);
	}
	SetStepAmount(GetStepAmount());
	
	GetDefaultNavigationRules();
}

FReply UThematicUiRadialSlider::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	if (RadialSlider)
	{
		return FReply::Handled().SetUserFocus(RadialSlider->TakeWidget(), InFocusEvent.GetCause());
	}
	return Super::NativeOnFocusReceived(InGeometry, InFocusEvent);
}

void UThematicUiRadialSlider::BindTriggeringInputActionToClick()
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

void UThematicUiRadialSlider::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
	
	ResetDefaultNavigation();
}