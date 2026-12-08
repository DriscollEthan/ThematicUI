# Thematic Ui API Reference

## Thematic Ui Widget (Base Widget Class)
### Getters *all const functions*
- **GetPrimaryWidgetData** returns a **constant FThematicUiMainWidgetData reference** to the **Main Widget Data**
- **GetActualThemeData** returns a **constant FThematicUiThemeData refrence** to the **Theme Data *calculated from Theme Data Asset and then inserting the overridden sections where required***
- **GetWidgetThemeOverrideData** returns a **constant FThematicUiThemeDataOverride reference** to the **Widget Theme Override Data**
- **GetActualFontSize** returns a **float** that determines the **Font Size *from either the font data or overriden specific font size variable***
- **GetMinSizeBoxSize** returns a **const FVector2D Reference** to the **Normal Minimum Size Box Size**
- **GetSizeBoxHoveredSizeMultiplier** returns a **const FVector2D Reference** to the  **Size Box Size Hovered Multiplier**
- **GetSizeBoxPressedSizeMultiplier** returns a **const FVector2D Reference** to the  **Size Box Size Pressed Multiplier**
- **GetShouldForceSizeToSizeBoxSize** returns a **bool** that defines **If the Size Box should always be the size of the Minimum Size Box Size**
- **GetIsDisabled** returns a **bool** that defines **If this Widget is currently disabled**
- **TuiHasUserFocus** returns a **bool** that defines **If any of the children in this widget has any User Focus**

### Setters
- **SetPrimaryWidgetData** takes in **constant FThematicUiMainWidgetData reference** and **Set the Widget Theme Data to the inputted value, and Reculates the Actual Theme**
- **SetWidgetTheme** takes in **UThematicUiThemeDataAsset pointer** and **Sets the Widget Theme Data Asset to the inputted data asset, and Reculates the Actual Theme**
- **SetWidgetThemeOverrideData** takes in **constant FThematicUiThemeDataOverride reference** and **Sets the Widget Theme Override Data to the input data, and Reculates the Actual Theme**
- **SetOverrideFontSize** takes in **float, and ETuiCurrentTheme** to **Determine what theme you want to change the font size on, and then overrides the font size on that theme to input size.**
- **SetMinSizeBoxSize** takes in **constant FVector2D reference** and **Sets the Minimum Size Box Size and updates the Size Box**
- **SetSizeBoxHoveredSizeMultiplier** takes in **constant FVector 2D reference** and **Sets the Size Box Hovered Size Multiplier**
- **SetSizeBoxPressedSizeMultiplier** takes in **constant FVector2D reference** and **Sets the Size Box Pressed Size Multiplier**
- **SetShouldForceSizeToSizeBoxSize** takes in **bool** and **Sets if the Size Box should always be the size of the Minimum Size Box Size**
- **SetIsDisabled** takes in **bool** and **Sets if the widget should be marked as enabled or not**
- **CalculateAndSetActualWidgetThemeData** takes in nothing to **Calculates Actual Theme Data, from Theme Data Asset, then Override Data, and sets ActualThemeData**

### Theme
- **SetThemeDefault**  **Updates internal state tracker, size box size, and broadcasts OnTuiWidgetSetToDefaultTheme**
- **SetThemeHovered**  **Updates internal state tracker, size box size, and broadcasts OnTuiWidgetSetToHoveredTheme**
- **SetThemePressed**  **Updates internal state tracker, size box size, and broadcasts OnTuiWidgetSetToPressedTheme**
- **SetThemeDisabled** **Updates internal state tracker, size box size, and broadcasts OnTuiWidgetSetToDisabledTheme**

### Delegates/Signatures
- **FTuiWidgetThemeChangedSignature** input parameter **UThematicUiWidget pointer** 
- **FTuiWidgetThemeChangedSignature** is the signature to: **OnTuiWidgetSetToDefaultTheme, OnTuiWidgetSetToHoveredTheme, OnTuiWidgetSetToPressedTheme, and 
OnTuiWidgetSetToDisabledTheme**


## Thematic Ui Button
### Getters *all const functions*
- **GetText** returns a **constant FText reference** to the **Current Text**
- **GetPressMethod** returns a **EButtonPressMethod** to the **Press Method**
- **GetClickMethod** returns a **EButtonClickMethod** to the **Click Method**
- **SetTouchMethod** returns a **EButtonTouchMethod** to the **Touch Method**

### Setters
- **SetText** takes in **constant FText reference** and **Sets Current Text and Displayed Text the inputted text**
- **SetPressMethod** takes in **EButtonPressMethod** and **Sets the Button Press Method to the inputted method**
- **SetClickMethod** takes in **EButtonClickMethod** and **Sets the Button Click Method to the inputted method**
- **SetTouchMethod** takes in **EButtonTouchMethod** and **Sets the Button Touch Method to the inputted method**

### Theme
- **SetThemeDefault**  **Updates Button style, sound effect, and text font to Default Theme Parameters & Also calls UThematicUi SetThemeDefault**
- **SetThemeHovered**  **Updates Button style, sound effect, and text font to Hovered Theme Parameters & Also calls UThematicUi SetThemeHovered**
- **SetThemePressed**  **Updates Button style, sound effect, and text font to Pressed Theme Parameters & Also calls UThematicUi SetThemePressed**
- **SetThemeDisabled** **Updates Button style, sound effect, and text font to Disabled Theme Parameters & Also calls UThematicUi SetThemeDisabled**

### Delegates/Signatures
- **FTuiButtonInteractionSignature** input parameters **UThematicUiButton Pointer**
- **FTuiButtonInteractionSignature** is the signature to: **OnTuiButtonPressedDelegate, OnTuiButtonReleasedDelegate, and OnTuiButtonClickedDelegate**


## Thematic Ui Drop Down Menu
### Getters *all const functions*
- **GetSelectedOption** returns **int and FText reference** to the **selected option index and selected option text**
- **GetDropDownArrowBrush** returns a **constant FSlateBrush reference** to the **Drop Down Arrow Brush**
- **GetSelectionMenuWidgetThemeData** returns a **constant FThematicUiMainWidgetData reference** to the **Selectmion Menu Widget Data**
- **GetSelectionMenuSize** returns a **constant FVector2D reference** to the **Selection Menu Size Data**
- **GetSelectionMenuPosition** returns a **constant FVector2D reference** to the **Selection Menu Relative Position From Current Widget Position**
- **GetDelayUntilSelectionMenuDisappearsWithoutUserFocus** returns a **float** to the **Delay Seconds before selection menu disappears if it doesn't have User Focus**
- **GetSelectionMenuOptionsPadding** returns a **constant FMargin reference** to the **Selection Menu Option Buttons Padding**
- **GetSelectionMenuBackground** returns a **ESelectionMenuBackground** to the **Selection Menu Background Type**
- **GetSelectionMenuBackgroundBrush** returns a **constant FSlateBrush** to the **Selection Menu Background Image**
- **GetSelectionMenuBackgroundBlurStrength** returns a **float** to the **Selection Menu Background Blur Strength**

### Setters
- **SetOptions** takes in **constant TArray<FText> (Array of Text) reference** and **Set the options array to the inputted options array. *Note: doesn't Update Drop Down Menu Until It's Reopened*** 
- **SetDropDownArrowBrush** takes in **constant FSlateBrush reference** and **Sets the Drop Down Arrow Image to the inputted value and updates the image widget.**
- **SetSelectionMenuWidgetThemeData** takes in **constant FThematicUiMainWidgetData reference** and **Sets the Selection Menu Widget Data to the inputted data. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuSize** takes in **constant FVector2D reference** and **Sets the Selection Menu Size to the inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuPosition** takes in **constant FVector2D reference** and **Sets the Selection Menu Relative Position to the inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetDelayUntilSelectionMenuDisappearsWithoutUserFocus** takes in **float** and **Sets the Selection Menu Delay to the inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuOptionsPadding** takes in **constant FMargin reference** and **Sets the Selection Menu Options Padding to the inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuBackground** takes in **ESelectionMenuBackground** and **Sets the Selection Menu Background Type to the inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuBackgroundBrush** takes in **constant FSlateBrush reference** and **Sets Selection Menu Background Image to inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***
- **SetSelectionMenuBackgroundBlurStrength** takes in **float** and **Sets the SelectionMenuBackgroundBlur to inputted value. *Note: doesn't Update Drop Down Menu Until It's Reopened***

### Theme
- **SetThemeDefault**  **Updates Drop Down Menu style, sound effect, and text font to Default Theme Parameters & Also calls UThematicUi SetThemeDefault**
- **SetThemeHovered**  **Updates Drop Down Menu style, sound effect, and text font to Hovered Theme Parameters & Also calls UThematicUi SetThemeHovered**
- **SetThemePressed**  **Updates Drop Down Menu style, sound effect, and text font to Pressed Theme Parameters & Also calls UThematicUi SetThemePressed**
- **SetThemeDisabled** **Updates Drop Down Menu style, sound effect, and text font to Disabled Theme Parameters & Also calls UThematicUi SetThemeDisabled**

### Delegates/Signatures
- **** input parameters ****
- **** is the signature to: ****


## Thematic Ui Radial Slider
### Getters *all const functions*
- **** returns a **** to the ****

### Setters
- **** takes in **** and ****

### Theme
- **SetThemeDefault**  **Updates Button style, sound effect, and text font to Default Theme Parameters & Also calls UThematicUi SetThemeDefault**
- **SetThemeHovered**  **Updates Button style, sound effect, and text font to Hovered Theme Parameters & Also calls UThematicUi SetThemeHovered**
- **SetThemePressed**  **Updates Button style, sound effect, and text font to Pressed Theme Parameters & Also calls UThematicUi SetThemePressed**
- **SetThemeDisabled** **Updates Button style, sound effect, and text font to Disabled Theme Parameters & Also calls UThematicUi SetThemeDisabled**

### Delegates/Signatures
- **** input parameters ****
- **** is the signature to: ****


## Thematic Ui Slider
### Getters *all const functions*
- **** returns a **** to the ****

### Setters
- **** takes in **** and ****

### Theme
- **SetThemeDefault**  **Updates Button style, sound effect, and text font to Default Theme Parameters & Also calls UThematicUi SetThemeDefault**
- **SetThemeHovered**  **Updates Button style, sound effect, and text font to Hovered Theme Parameters & Also calls UThematicUi SetThemeHovered**
- **SetThemePressed**  **Updates Button style, sound effect, and text font to Pressed Theme Parameters & Also calls UThematicUi SetThemePressed**
- **SetThemeDisabled** **Updates Button style, sound effect, and text font to Disabled Theme Parameters & Also calls UThematicUi SetThemeDisabled**
- 
### Delegates/Signatures
- **** input parameters ****
- **** is the signature to: ****


## Thematic Ui Text Block
### Getters *all const functions*
- **** returns a **** to the ****

### Setters
- **** takes in **** and ****

### Theme
- **SetThemeDefault**  **Updates Button style, sound effect, and text font to Default Theme Parameters & Also calls UThematicUi SetThemeDefault**
- **SetThemeHovered**  **Updates Button style, sound effect, and text font to Hovered Theme Parameters & Also calls UThematicUi SetThemeHovered**
- **SetThemePressed**  **Updates Button style, sound effect, and text font to Pressed Theme Parameters & Also calls UThematicUi SetThemePressed**
- **SetThemeDisabled** **Updates Button style, sound effect, and text font to Disabled Theme Parameters & Also calls UThematicUi SetThemeDisabled**

### Delegates/Signatures
- **** input parameters ****
- **** is the signature to: ****
