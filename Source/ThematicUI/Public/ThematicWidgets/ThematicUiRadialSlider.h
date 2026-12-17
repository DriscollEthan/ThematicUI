// Fill out your copyright notice in the Description page of Project Settings.

#pragma once



// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes


	// Project Library Includes
	

	// Class Specific Includes
	#include "ThematicUiWidget.h"


// UE Generated Includes
	#include "ThematicUiRadialSlider.generated.h"


// Class Details
	// Forward Declarations 
	class UOverlay;
	class UImage;
	class URadialSlider;
	class UTextBlock;
	
	// Delegate Declarations 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTuiSliderValueChangedDelegate, float, NewValue);
	
	// Helper Enums 
	
	
	// Helper Structs 
	USTRUCT(BlueprintType, Blueprintable)
	struct FThematicUiRadialSliderData
	{
		GENERATED_BODY()
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Value")
		float CurrentValue = 0.5f;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "ThematicUi|Value")
		FVector2D ValueRange = FVector2D(0.0f, 1.0f);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi|Value")
		float StepAmount = 0.1f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		FVector2D StartAndEndAngles = {30.0f, 330.0f};
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		float BarThickness = 5.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		bool bShowSliderThumb = true;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		bool bShowSliderHandle = false;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		FSlateBrush ThumbImage;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		FSlateColor SliderHandleColor = FSlateColor(FLinearColor::Black);
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		float RadialSliderPadding = 0.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		FMargin ImagePadding = 4.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		TEnumAsByte<EHorizontalAlignment> TextHorizontalAlignment = HAlign_Center;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Visual")
		TEnumAsByte<EVerticalAlignment> TextVerticalAlignment = VAlign_Center;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Text", meta = (MultiLine = "true"))
		FText Text = FText::FromString("RadialSlider");
		
		/* X = Left Padding, Y = Top Padding, Z = Right Padding, W = Bottom Padding */
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|Text")
		FMargin TextPadding = 0.0f;
		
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
UCLASS(ClassGroup = "ThematicUi", Category = "ThematicUi", PrioritizeCategories("ThematicUi"), meta = (DisplayName = "TUI_RadialSlider"))
class THEMATICUI_API UThematicUiRadialSlider : public UThematicUiWidget
{
	GENERATED_BODY()

	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi")
	FTuiSliderValueChangedDelegate TUiValueChanged;

	protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi", meta = (ShowOnlyInnerProperties))
	FThematicUiRadialSliderData RadialSliderData;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UOverlay> Overlay;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class UImage> Image;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class URadialSlider> RadialSlider;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<class UTextBlock> TextBlock;
	
	UPROPERTY()
	FWidgetNavigationData DefaultLeftNavigationData;
	
	UPROPERTY()
	FWidgetNavigationData DefaultRightNavigationData;

	
// Class Functions
	public:
	/* Getters and Setters */
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetCurrentValue() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetCurrentValue(float NewCurrentValue);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetValueRange() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetValueRange(const FVector2D& NewValueRange);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetStepAmount() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetStepAmount(float NewStepAmount);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetStartAndEndAngles() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetStartAndEndAngles(const FVector2D& NewStartAndEndAngles);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetBarThickness() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetBarThickness(float NewBarThickness);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const bool GetShowSliderThumb() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetShowSliderThumb(bool bNewShowSliderThumb);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const bool GetShowSliderHandle() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetShowSliderHandle(bool bNewShowSliderHandle);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FSlateBrush& GetThumbImage() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetThumbImage(const FSlateBrush& NewThumbImage);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FSlateColor& GetSliderHandleColor() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSliderHandleColor(const FSlateColor& NewSliderHandleColor);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetRadialSliderPadding() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetRadialSliderPadding(float NewRadialSliderPadding);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FMargin& GetImagePadding() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetImagePadding(const FMargin& NewImagePadding);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const EHorizontalAlignment GetTextHorizontalAlignment() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetTextHorizontalAlignment(const EHorizontalAlignment& NewTextHorizontalAlignment);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const EVerticalAlignment GetTextVerticalAlignment() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetTextVerticalAlignment(const EVerticalAlignment& NewTextVerticalAlignment);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FText& GetText() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetText(const FText& NewText);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FMargin& GetTextPadding() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetTextPadding(const FMargin& NewTextPadding);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		ESliderTextOptions GetSliderTextOptions() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSliderTextOptions(ESliderTextOptions NewSliderTextOptions);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetShowValueAsPercentage() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetShowValueAsPercentage(const bool NewbShowValueAsPercentage);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		bool GetAutoInsertDelimiter() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetAutoInsertDelimiter(const bool NewAutoInsertDelimiter);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const float GetPercentage() const;
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters", meta = (BlueprintProtected = "true"))
		const float CalculateCurrentValue(const float Percentage) const;

	protected:
	UFUNCTION()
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
	UThematicUiRadialSlider(const FObjectInitializer& ObjectInitializer);
	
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
