#pragma once

// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes


	// Project Library Includes


	// Class Specific Includes
	#include "Styling/SlateBrush.h"
	#include "Sound/SlateSound.h"
	#include "Fonts/SlateFontInfo.h"

	// UE Generated Includes
	#include "ThematicUiData.generated.h"


// Class Details
	// Forward Declarations 
	
	
	// Delegate Declarations 
	
	
	// Helper Enums 
	
	
	// Helper Structs 
	USTRUCT(BlueprintType)
	struct FFontSizeOverride
	{
		GENERATED_BODY()
		
		// When false it will revert back to the font size in the Theme's font data.
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi", meta = (InlineEditConditionToggle))
		bool UseTextFontDataFontSize = false;
		
		/* Non Font Data Font Size */
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi", meta = (EditCondition = "UseTextFontDataFontSize == false"))
		float FontSize = 24.0f;
	};


USTRUCT(BlueprintType)
struct FThematicUiTheme
{
	GENERATED_BODY()
	
	/* Image Data */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FSlateBrush Image;
	
	/* Fill Color (Only for bar widgets) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FLinearColor FillColor = FLinearColor::White;
	
	/* Text Color */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FLinearColor TextColor = FLinearColor::Black;
	
	/* Text Font */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FSlateFontInfo TextFont;
	
	// When false it will revert back to the font size in the Theme's font data.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi")
	FFontSizeOverride FontSizeOverride;
	
	/* Sound (For Hovered and Pressed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FSlateSound Sound;
};

USTRUCT(BlueprintType)
struct FThematicUiThemeData
{
	GENERATED_BODY()
	
	/* Normal Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiTheme DefaultTheme;
	
	/* Hovered Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiTheme HoveredTheme;
	
	/* Pressed Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiTheme PressedTheme;
	
	/* Disabled Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiTheme DisabledTheme;
};

USTRUCT(BlueprintType)
struct FThematicUiThemeOverride
{
	GENERATED_BODY()
	
	/* Image Data */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool bOverrideImage = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "bOverrideImage"))
	FSlateBrush Image;
	
	/* Fill Color (Only for bar widgets) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool bOverrideFillColor = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "bOverrideFillColor"))
	FLinearColor FillColor = FLinearColor::White;
	
	/* Text Color */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool bOverrideTextColor = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "bOverrideTextColor"))
	FLinearColor TextColor = FLinearColor::Black;
	
	/* Text Font */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool bOverrideTextFont = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "bOverrideTextFont"))
	FSlateFontInfo TextFont;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool BOverrideFontSizeOverride = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "BOverrideFontSizeOverride"))
	FFontSizeOverride FontSizeOverride;
	
	/* Sound (For Hovered and Pressed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (InlineEditConditionToggle))
	bool bOverrideSound = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi", meta = (EditCondition = "bOverrideSound"))
	
	FSlateSound Sound;
	
	FThematicUiTheme ConvertToTheme() const
	{
		FThematicUiTheme Theme;
		
		Theme.Image = Image;
		Theme.FillColor = FillColor;
		Theme.TextColor = TextColor;
		Theme.TextFont = TextFont;
		Theme.Sound = Sound;
		Theme.FontSizeOverride = FontSizeOverride;
		
		return Theme;
	}
	
	FThematicUiTheme ConvertToTheme(const FThematicUiTheme& InTheme) const
	{
		FThematicUiTheme Theme;
		
		Theme.Image = (bOverrideImage) ? Image : InTheme.Image;
		Theme.FillColor = (bOverrideFillColor) ? FillColor : InTheme.FillColor;
		Theme.TextColor = (bOverrideTextColor) ? TextColor : InTheme.TextColor;
		Theme.TextFont = (bOverrideTextFont) ? TextFont : InTheme.TextFont;
		Theme.Sound = (bOverrideSound) ? Sound : InTheme.Sound;
		Theme.FontSizeOverride = (BOverrideFontSizeOverride) ? FontSizeOverride : InTheme.FontSizeOverride;
		
		return Theme;
	}
	
	FThematicUiTheme ConvertToTheme(const FThematicUiThemeOverride& InTheme) const
	{
		FThematicUiTheme Theme;
		
		Theme.Image = (bOverrideImage) ? Image : InTheme.Image;
		Theme.FillColor = (bOverrideFillColor) ? FillColor : InTheme.FillColor;
		Theme.TextColor = (bOverrideTextColor) ? TextColor : InTheme.TextColor;
		Theme.TextFont = (bOverrideTextFont) ? TextFont : InTheme.TextFont;
		Theme.Sound = (bOverrideSound) ? Sound : InTheme.Sound;
		Theme.FontSizeOverride = (BOverrideFontSizeOverride) ? FontSizeOverride : InTheme.FontSizeOverride;
		
		return Theme;
	}
	
	const FThematicUiThemeOverride& ConvertFromTheme(const FThematicUiTheme& InTheme)
	{
		Image = (bOverrideImage) ? Image : InTheme.Image;
		FillColor = (bOverrideFillColor) ? FillColor : InTheme.FillColor;
		TextColor = (bOverrideTextColor) ? TextColor : InTheme.TextColor;
		TextFont = (bOverrideTextFont) ? TextFont : InTheme.TextFont;
		Sound = (bOverrideSound) ? Sound : InTheme.Sound;
		FontSizeOverride = (BOverrideFontSizeOverride) ? FontSizeOverride : InTheme.FontSizeOverride;
		
		return *this;
	}
	
	static FThematicUiThemeOverride ForceThemeOverride(const FThematicUiTheme& InTheme)
	{
		FThematicUiThemeOverride Theme;
		
		Theme.bOverrideImage = true;
		Theme.bOverrideFillColor = true;
		Theme.bOverrideTextColor = true;
		Theme.bOverrideTextFont = true;
		Theme.bOverrideSound = true;
		Theme.BOverrideFontSizeOverride = true;
		
		Theme.Image = InTheme.Image;
		Theme.FillColor = InTheme.FillColor;
		Theme.TextColor = InTheme.TextColor;
		Theme.TextFont = InTheme.TextFont;
		Theme.Sound = InTheme.Sound;
		Theme.FontSizeOverride = (Theme.BOverrideFontSizeOverride) ? Theme.FontSizeOverride : InTheme.FontSizeOverride;
		
		return Theme;
	}
};

USTRUCT(BlueprintType)
struct FThematicUiThemeDataOverride
{
	GENERATED_BODY()
	
	/* Normal Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiThemeOverride DefaultThemeOverride;
	
	/* Hovered Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiThemeOverride HoveredThemeOverride;
	
	/* Pressed Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiThemeOverride PressedThemeOverride;
	
	/* Disabled Theme */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	FThematicUiThemeOverride DisabledThemeOverride;
	
	FThematicUiThemeData ConvertToThemeData() const
	{
		FThematicUiThemeData ThemeData;
		
		// @todo Update To New API
		ThemeData.DefaultTheme = DefaultThemeOverride.ConvertToTheme();
		ThemeData.HoveredTheme = HoveredThemeOverride.ConvertToTheme();
		ThemeData.PressedTheme = PressedThemeOverride.ConvertToTheme();
		ThemeData.DisabledTheme = DisabledThemeOverride.ConvertToTheme();
		
		return ThemeData;
	}
	
	FThematicUiThemeData ConvertToThemeData(const FThematicUiThemeData& InThemeData) const
	{
		FThematicUiThemeData ThemeData;
		
		// @todo Update To New API
		ThemeData.DefaultTheme = DefaultThemeOverride.ConvertToTheme(InThemeData.DefaultTheme);
		ThemeData.HoveredTheme = HoveredThemeOverride.ConvertToTheme(InThemeData.HoveredTheme);
		ThemeData.PressedTheme = PressedThemeOverride.ConvertToTheme(InThemeData.PressedTheme);
		ThemeData.DisabledTheme = DisabledThemeOverride.ConvertToTheme(InThemeData.DisabledTheme);
		
		return ThemeData;
	}
	
	FThematicUiThemeData ConvertToThemeData(const FThematicUiThemeDataOverride& InThemeData) const
	{
		FThematicUiThemeData ThemeData;
		
		// @todo Update To New API
		ThemeData.DefaultTheme = DefaultThemeOverride.ConvertToTheme(InThemeData.DefaultThemeOverride);
		ThemeData.HoveredTheme = HoveredThemeOverride.ConvertToTheme(InThemeData.HoveredThemeOverride);
		ThemeData.PressedTheme = PressedThemeOverride.ConvertToTheme(InThemeData.PressedThemeOverride);
		ThemeData.DisabledTheme = DisabledThemeOverride.ConvertToTheme(InThemeData.DisabledThemeOverride);
		
		return ThemeData;
	}
	
	const FThematicUiThemeDataOverride& ConvertFromThemeData(const FThematicUiThemeData& InThemeData)
	{
		
		// @todo Update To New API
		DefaultThemeOverride.ConvertFromTheme(InThemeData.DefaultTheme);
		HoveredThemeOverride.ConvertFromTheme(InThemeData.HoveredTheme);
		PressedThemeOverride.ConvertFromTheme(InThemeData.PressedTheme);
		DisabledThemeOverride.ConvertFromTheme(InThemeData.DisabledTheme);
		
		return *this;
	}
	
	static FThematicUiThemeDataOverride ForceToThemeOverrideData(const FThematicUiThemeData& InThemeData)
	{
		FThematicUiThemeDataOverride ThemeData;
		
		// @todo Update To New API
		ThemeData.DefaultThemeOverride = FThematicUiThemeOverride::ForceThemeOverride(InThemeData.DefaultTheme);
		ThemeData.HoveredThemeOverride = FThematicUiThemeOverride::ForceThemeOverride(InThemeData.HoveredTheme);
		ThemeData.PressedThemeOverride = FThematicUiThemeOverride::ForceThemeOverride(InThemeData.PressedTheme);
		ThemeData.DisabledThemeOverride = FThematicUiThemeOverride::ForceThemeOverride(InThemeData.DisabledTheme);
		
		return ThemeData;
	}
};

