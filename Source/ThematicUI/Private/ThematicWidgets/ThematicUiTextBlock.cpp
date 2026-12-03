// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicWidgets/ThematicUiTextBlock.h"

#include <Components/BorderSlot.h>

#include "Components/Border.h"
#include "Components/TextBlock.h"

const FText& UThematicUiTextBlock::GetText() const
{
	return Text;
}

void UThematicUiTextBlock::SetText(const FText& NewText)
{
	Text = NewText;
	
	if (TextBlock)
	{
		TextBlock->SetText(Text);
	}
}

const float UThematicUiTextBlock::GetLineHeightPercentage() const
{
	return LineHeightPercentage;
}

void UThematicUiTextBlock::SetLineHeightPercentage(const float NewLineHeightPercentage)
{
	LineHeightPercentage = NewLineHeightPercentage;
	
	if (TextBlock)
	{
		TextBlock->SetLineHeightPercentage(LineHeightPercentage);
	}
}

const ETextJustify::Type UThematicUiTextBlock::GetJustification() const
{
	return Justification;
}

void UThematicUiTextBlock::SetJustification(const ETextJustify::Type& NewJustification)
{
	Justification = NewJustification;
	
	if (TextBlock)
	{
		TextBlock->SetJustification(Justification);
	}
}

bool UThematicUiTextBlock::Initialize()
{
	const bool bInitializedThisCall = Super::Initialize();

	if (bInitializedThisCall)
	{
		Border = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), FName(TEXT("Border")));
		AddWidgetToSizeBox(Border);
		
		TextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), FName(TEXT("TextBlock")));
		if (UBorderSlot* borderSlot = Cast<UBorderSlot>(Border->AddChild(TextBlock)))
		{
			borderSlot->SetHorizontalAlignment(HAlign_Fill);
			borderSlot->SetVerticalAlignment(VAlign_Center);
		}
	}
	
	return bInitializedThisCall;
}

void UThematicUiTextBlock::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (TextBlock)
	{
		TextBlock->SetText(Text);
		TextBlock->SetLineHeightPercentage(LineHeightPercentage);
		TextBlock->SetJustification(Justification);
	}
	
	
	// Turn off Sounds and then Recalculate the Theme Data.
	PrimaryWidgetData.WidgetThemeOverrideData.DefaultThemeOverride.bOverrideSound = true;
	PrimaryWidgetData.WidgetThemeOverrideData.DefaultThemeOverride.Sound = FSlateSound();
	
	PrimaryWidgetData.WidgetThemeOverrideData.HoveredThemeOverride.bOverrideSound = true;
	PrimaryWidgetData.WidgetThemeOverrideData.HoveredThemeOverride.Sound = FSlateSound();
	
	PrimaryWidgetData.WidgetThemeOverrideData.PressedThemeOverride.bOverrideSound = true;
	PrimaryWidgetData.WidgetThemeOverrideData.PressedThemeOverride.Sound = FSlateSound();
	
	CalculateAndSetActualWidgetThemeData();
}

void UThematicUiTextBlock::NativeConstruct()
{
	Super::NativeConstruct();
}

void UThematicUiTextBlock::SetThemeDefault()
{
	Super::SetThemeDefault();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Border && TextBlock)
	{
		Border->SetBrush(GetActualThemeData().DefaultTheme.Image);
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiTextBlock::SetThemeDefault : UThematicUiTextBlock::Border == nullptr || UThematicUiTextBlock::TextBlock == nullptr");
	}
}

void UThematicUiTextBlock::SetThemeHovered()
{
	Super::SetThemeHovered();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Border && TextBlock)
	{
		Border->SetBrush(GetActualThemeData().DefaultTheme.Image);
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiTextBlock::SetThemeHovered : UThematicUiTextBlock::Border == nullptr || UThematicUiTextBlock::TextBlock == nullptr");
	}
}

void UThematicUiTextBlock::SetThemePressed()
{
	Super::SetThemePressed();
	
	// Early Return if Disabled
	if (GetIsDisabled()) { return; }
	
	if (Border && TextBlock)
	{
		Border->SetBrush(GetActualThemeData().DefaultTheme.Image);
		FSlateFontInfo FontInfo = GetActualThemeData().DefaultTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DefaultTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiTextBlock::SetThemePressed : UThematicUiTextBlock::Border == nullptr || UThematicUiTextBlock::TextBlock == nullptr");
	}
}

void UThematicUiTextBlock::SetThemeDisabled()
{
	Super::SetThemeDisabled();
	
	if (Border && TextBlock)
	{
		Border->SetBrush(GetActualThemeData().DisabledTheme.Image);
		FSlateFontInfo FontInfo = GetActualThemeData().DisabledTheme.TextFont;
		FontInfo.Size = GetActualFontSize();
		TextBlock->SetFont(FontInfo);
		TextBlock->SetColorAndOpacity(GetActualThemeData().DisabledTheme.TextColor);
	}
	else
	{
		UE_LOGFMT(LogThematicUI, Error, "UThematicUiTextBlock::SetThemeDisabled : UThematicUiTextBlock::Border == nullptr || UThematicUiTextBlock::TextBlock == nullptr");
	}
}
