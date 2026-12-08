// Fill out your copyright notice in the Description page of Project Settings.


#pragma once


// Includes
// Compiler Includes
#include "CoreMinimal.h"

// Engine Library Includes


// Project Library Includes
#include <Engine/DeveloperSettings.h>

#include "ThematicWidgets/ThematicUiDropDownMenu.h"
#include "ThematicWidgets/ThematicUiInteractable.h"
#include "ThematicWidgets/ThematicUiRadialSlider.h"
#include "ThematicWidgets/ThematicUiSlider.h"

// Class Specific Includes


// UE Generated Includes
#include "ThematicUiSettings.generated.h"


// Class Details
	// Forward Declarations 
	class UInputMappingContext;
	class UInputAction;
	
	// Delegate Declarations 
	
	
	// Helper Enums 
	
	
	// Helper Structs 
	

/**
 * 
 */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Thematic Ui Plugin"))
class THEMATICUI_API UThematicUiSettings : public UDeveloperSettings
{
	GENERATED_BODY()


	// Variables 
public:


protected:
	UPROPERTY(Config, EditAnywhere, Category = "DefaultInput", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	TSoftObjectPtr<UInputMappingContext> DefaultInputMappingContext;
	
	UPROPERTY(Transient)
	TObjectPtr<UInputMappingContext> DefaultCommonInputMappingContextClass;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultInput", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	TSoftObjectPtr<UInputAction> DefaultClickInputAction;
	
	UPROPERTY(Transient)
	TObjectPtr<UInputAction> DefaultClickInputActionClass;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultTheme", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	FThematicUIMainWidgetData DefaultWidgetData;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultTheme|Default Drop Down Menu Data", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	FSlateBrush DefaultDropDownArrowBrush;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultTheme|Default Drop Down Menu Data", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	FThematicUISelectionMenuData DefaultDropDownMenuData;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultTheme|Default Radial Slider Data", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	FThematicUiRadialSliderData DefaultRadialSliderData;
	
	UPROPERTY(Config, EditAnywhere, Category = "DefaultTheme|Default SliderData", meta=(AllowAbstract = false, ConfigRestartRequired = true))
	FThematicUiSliderData DefaultSliderData;
	
private:
	bool bInputDataLoaded = false;
	
	bool bThemeDataLoaded = false;

	// Class Functions
public:
	UThematicUiSettings();

	UInputMappingContext* GetDefaultInputMappingContext() const;
	
	UInputAction* GetDefaultClickInputAction() const;
	
	const FThematicUIMainWidgetData& GetDefaultWidgetData() const;
	
	const FSlateBrush& GetDefaultDropDownArrowBrush() const;
	
	const FThematicUISelectionMenuData& GetDefaultSelectionMenuData() const;
	
	const FThematicUiRadialSliderData& GetDefaultRadialSliderData() const;
	
	const FThematicUiSliderData& GetDefaultSliderData() const;
	
	void LoadData();

protected:


private:
	bool IsInputDataLoaded();

	void LoadInputData();
	
	bool IsThemeDataLoaded();
	
	void LoadThemeData();
	
	void LoadDefaultJsonSettings();

	// Project Class Virtual Functions
public:
#if WITH_EDITOR
    virtual bool SupportsAutoRegistration() const override { return false; }
#endif

protected:


private:
	// Unreal Class Virtual Functions
public:


protected:


private:
};
