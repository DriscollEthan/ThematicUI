// Fill out your copyright notice in the Description page of Project Settings.

#pragma once



// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes
#include "Widgets/Notifications/SProgressBar.h"

	// Project Library Includes
	

	// Class Specific Includes
	#include "ThematicUiWidget.h"

// UE Generated Includes
	#include "ThematicUiSlider.generated.h"


// Class Details
	// Forward Declarations 
	class UOverlay;
	class UTextBlock;
	class UProgressBar;
	class USlider;
	
	// Delegate Declarations 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTUiSliderValueChangedDelegate, float, NewValue);
	
	// Helper Enums 
	
	
	// Helper Structs 
	USTRUCT(BlueprintType, Blueprintable)
	struct FThematicUiSliderData
	{
		GENERATED_BODY()
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Value")
		float CurrentValue = 0.5f;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Value")
		FVector2D ValueRange = FVector2D(0.0f, 1.0f);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Value")
		float StepAmount = 0.1f;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Visual")
		bool bIsHorizontal = true;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Visual")
		FVector2D ThumbSize = FVector2D(8.0f, 80.0f);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Text", meta = (MultiLine = "true"))
		FText Text = FText::FromString("Slider");
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Text")
		ESliderTextOptions SliderTextOptions = ESliderTextOptions::AlwaysShowTextAndValue;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Text")
		bool bShowValueAsPercentage = false;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Text")
		bool bAutoInsertDelimiter = true;
	};

/**
 * 
 */
UCLASS(ClassGroup = "ThematicUi", Category = "ThematicUi", PrioritizeCategories("ThematicUi"), meta = (DisplayName = "TUI_Slider"))
class THEMATICUI_API UThematicUiSlider : public UThematicUiWidget
{
	GENERATED_BODY()

	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi")
	FTUiSliderValueChangedDelegate TUiOnValueChanged;

	protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi", meta = (ShowOnlyInnerProperties))
	FThematicUiSliderData SliderData;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UOverlay> Overlay;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class UTextBlock> TextBlock;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class UProgressBar> ProgressBar;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class USlider> Slider;
	
	// @Todo Uhm, shouldn't this be in parent since it's interchangeable with many widgets???
	UPROPERTY()
	FWidgetNavigationData DefaultLeftNavigationData;
	
	// @Todo Uhm, shouldn't this be in parent since it's interchangeable with many widgets???
	UPROPERTY()
	FWidgetNavigationData DefaultRightNavigationData;
	
// Class Functions
	public:
	/* Getters and Setters */
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetCurrentValue() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetCurrentValue(const float NewCurrentValue);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		FVector2D GetValueRange() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetValueRange(const FVector2D& NewValueRange);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		float GetStepAmount() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetStepAmount(const float NewStepAmount);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const bool GetIsHorizontal() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetIsHorizontal(const bool NewbIsHorizontal);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetThumbSize() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetThumbSize(const FVector2D& NewThumbSize);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FText& GetText() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetText(const FText& NewText);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		ESliderTextOptions GetSliderTextOptions() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSliderTextOptions(ESliderTextOptions NewSliderTextOptions);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetShowValueAsPercentage() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetShowValueAsPercentage(const bool NewShowValueAsPercentage);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetAutoInsertDelimiter() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetAutoInsertDelimiter(const bool NewAutoInsertDelimiter);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetPercentage() const;
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float CalculateCurrentValue(const float Percentage) const;

	protected:
	UFUNCTION(BlueprintCallable, Category = "ThematicUi", meta = (BlueprintProtected = "true"))
	void HandleFloatValueChanged(const float NewValue);
	
	UFUNCTION()
	void HandleControllerFocus();
	
	UFUNCTION()
	void HandleControllerUnFocused();
	
	UFUNCTION()
	void HandleControllerToggled();
	
	UFUNCTION()
	UWidget* HandleAddSliderValue(EUINavigation NavigationDirection);
	
	UFUNCTION()
	UWidget* HandleSubtractSliderValue(EUINavigation NavigationDirection);

	private:
	void GetDefaultNavigationRules();
	
	void ResetDefaultNavigation();

// Virtual Functions
	public:
	UThematicUiSlider(const FObjectInitializer& ObjectInitializer);
	
	virtual bool Initialize() override;
	
	virtual void SetIsDisabled(bool NewIsDisabled) override;
	
	virtual void SetThemeDefault() override;
	
	virtual void SetThemeHovered() override;
	
	virtual void SetThemePressed() override;
	
	virtual void SetThemeDisabled() override;

	protected:
	virtual void NativePreConstruct() override;
	
	virtual void NativeConstruct() override;
	
	virtual FReply NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent) override;

	virtual void BindTriggeringInputActionToClick() override;
	
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	
	virtual FReply NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override; 
	
	private:

};
