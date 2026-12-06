// Fill out your copyright notice in the Description page of Project Settings.

#pragma once




// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes
	

	// Project Library Includes
	#include "ThematicUI.h"

	// Class Specific Includes
	#include <Blueprint/WidgetTree.h>
	#include "CommonInputModeTypes.h"
	#include "CommonUserWidget.h"	
	#include "ThematicData/ThematicUiThemeData.h"


	// UE Generated Includes
	#include "ThematicUiInteractable.generated.h"


// Class Details
	// Forward Declarations 
	class USizeBox;
	struct FDataTableRowHandle;
	class UInputAction;
	struct FUIActionBindingHandle;
	class USizeBoxSlot;
	
	// Delegate Declarations 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTuiInteractableThemeChangedSignature, UThematicUiInteractable*, Interactable);
	
	// Helper Enums 
	UENUM(BlueprintType)
	enum class ETuiCurrentTheme : uint8
	{  
		Default,
		Hovered,
		Pressed
	};


	UENUM(BlueprintType)
	enum class ESliderTextOptions : uint8 
	{ 
		NoText UMETA(ToolTip = "Never show the text input, or values as text."),
		AlwaysShowValueAsText UMETA(ToolTip = "Only show the value in the text field."),
		AlwaysShowTextNeverValue UMETA(ToolTip = "Only show the text you input in the text field, never show the value."),
		OnlyShowValueWithOtherText UMETA(ToolTip = "If there is no text, show nothing. If there is text, append the value to the end of the text."),
		AlwaysShowTextAndValue UMETA(ToolTip = "Always show any text data, and the value.")
	};
	
	// Helper Structs 
	USTRUCT(BlueprintType, Blueprintable)
	struct FThematicUIMainWidgetData
	{
		GENERATED_BODY()
		
		public:
		/* Widget Theme Data */
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Theme")
			TObjectPtr<UThematicUiThemeDataAsset> WidgetTheme;
			
			/* Widget Theme Data Override */
			UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Theme")
			FThematicUIThemeDataOverride WidgetThemeOverrideData;
			
			/* Size Box Data */
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|SizeBox")
			FVector2D MinSizeBoxSize = FVector2D(250.0f, 50.0f);
			
			/* Size Box Multiplier When Hovered */
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|SizeBox")
			FVector2D MinSizeBoxHoveredSizeMultiplier = FVector2D(1.1f, 1.1f);
			
			/* Size Box Multiplier When Pressed */
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|SizeBox")
			FVector2D MinSizeBoxPressedSizeMultiplier = FVector2D(1.25f, 1.25f);
			
			/* 
			 * Turning this on makes it so that the desired size, and auto size of this widget is ALWAYS the variable "MinSizeBoxSize"
			 * This should ONLY be turned on for very specific cases where you ALWAYS need a widget to retain a specific pixel size, no matter what.
			 */
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|SizeBox")
			bool bShouldForceSizeToSizeBoxSize = false;
			
			UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi")
			bool bIsDisabled = false;
	};


/**
 * 
 */
UCLASS(HideDropdown, Abstract, ClassGroup = "ThematicUi", HideCategories("Appearance","Interaction","Performance","Localization","Designer","Input"), Category = "ThematicUi", PrioritizeCategories("ThematicUi"))
class THEMATICUI_API UThematicUiInteractable : public UCommonUserWidget
{
	GENERATED_BODY()

// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiInteractableThemeChangedSignature OnTuiInteractableSetToDefaultTheme;

	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiInteractableThemeChangedSignature OnTuiInteractableSetToHoveredTheme;

	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiInteractableThemeChangedSignature OnTuiInteractableSetToPressedTheme;
	
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiInteractableThemeChangedSignature OnTuiInteractableSetToDisabledTheme;
	
	protected:
	/* Primary Widget Data */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "ThematicUi", meta = (DisplayPriority = 1))
	FThematicUIMainWidgetData PrimaryWidgetData;
	
	/* Actual Widget Theme Data */
	UPROPERTY(BlueprintReadOnly, Getter, Category = "ThematicUi")
	FThematicUiThemeData ActualThemeData;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Input Data")
	bool bIsPersistentBinding = true;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Input Data")
	ECommonInputMode OverrideInputMode = ECommonInputMode::Menu;
	
	/** 
	 *	The enhanced input action that is bound to this button. The common input manager will trigger this button to 
	 *	click if the action was pressed 
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Input Data", meta = (EditCondition = "CommonInput.CommonInputSettings.IsEnhancedInputSupportEnabled", EditConditionHides))
	TObjectPtr<UInputAction> TriggeringEnhancedInputAction;
	
	/*
	 * 0: Always Raw Input
	 * 1: Always Default Click Action
	 */
	TArray<FUIActionBindingHandle> TriggerBindingHandles;
	
	UPROPERTY()
	ETuiCurrentTheme CurrentTheme = ETuiCurrentTheme::Default;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<USizeBox> SizeBox;
	
// Class Functions
	public:
	/* Getters and Settes */
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FThematicUIMainWidgetData& GetPrimaryWidgetData() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetPrimaryWidgetData(const FThematicUIMainWidgetData& NewPrimaryWidgetData);

		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FThematicUiThemeData& GetActualThemeData() const;
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		UThematicUiThemeDataAsset* GetWidgetTheme() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetWidgetTheme(UThematicUiThemeDataAsset* NewWidgetTheme);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FThematicUIThemeDataOverride& GetWidgetThemeOverrideData() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetWidgetThemeOverrideData(FThematicUIThemeDataOverride NewWidgetThemeOverrideData);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		float GetActualFontSize() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetOverrideFontSize(float NewFontSize, ETuiCurrentTheme ThemeToChange);

		// Returns Normal MinSizeBoxSize
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetMinSizeBoxSize() const;

		void NativeSetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize);

		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetMinSizeBoxSize(const FVector2D& NewMinSizeBoxSize);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetSizeBoxHoveredSizeMultiplier() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSizeBoxHoveredSizeMultiplier(const FVector2D& NewSizeBoxHoveredSizeMultiplier);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetSizeBoxPressedSizeMultiplier() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSizeBoxPressedSizeMultiplier(const FVector2D& NewSizeBoxPressedSizeMultiplier);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetShouldForceSizeToSizeBoxSize() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetShouldForceSizeToSizeBoxSize(bool NewShouldForceSizeToSizeBoxSize);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetIsDisabled() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetIsDisabled(bool NewIsDisabled);
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void CalculateAndSetActualWidgetThemeData();

	protected:
	USizeBox* SpawnSizeBox();

	USizeBoxSlot* AddWidgetToSizeBox(UWidget* WidgetToAdd);
	
	private:
	virtual void UnBindTriggeringInputActionToClick();

// Virtual Functions
	public:
	UThematicUiInteractable();
	
	virtual bool Initialize() override;
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "ThematicUi")
	virtual void SetThemeDefault();
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "ThematicUi")
	virtual void SetThemeHovered();
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "ThematicUi")
	virtual void SetThemePressed();
	
	UFUNCTION(BlueprintCallable, CallInEditor, Category = "ThematicUi")
	virtual void SetThemeDisabled();
	
	UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
	virtual bool TuiHasUserFocus() const;

	protected:
	/**
	 * NativePreConstruct is to set active theme to DefaultTheme and Calculate Actual Theme Data
	 */
	virtual void NativePreConstruct() override;

	/**
	 * NativeConstruct will call input binding into Common UI
	 */
	virtual void NativeConstruct() override;
	
	/**
	 * This will ensure user focus gets set to this widget on MouseHover
	 * @param InGeometry 
	 * @param InMouseEvent 
	 */
	virtual void NativeOnMouseEnter(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	
	/**
	 * NativeOnAddedToFocusPath is Called when Widget gains User Focus
	 * @param InFocusEvent 
	 */
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	
	/**
	 *  NativeOnFocusLost is Called when Widget gains User Focus
	 * @param InFocusEvent 
	 */
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override; 

	virtual void BindTriggeringInputActionToClick();
	
	private:
	virtual bool ShouldSpawnSizeBoxAsRootWidget() { return true; }
};
