// Fill out your copyright notice in the Description page of Project Settings.

#pragma once



// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes


	// Project Library Includes
	

	// Class Specific Includes
	#include "ThematicUiInteractable.h"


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
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Value")
		float CurrentValue = 0.5f;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite,Category = "Value")
		FVector2D ValueRange = FVector2D(0.0f, 1.0f);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Value")
		float StepAmount = 0.1f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		FVector2D StartAndEndAngles = {30.0f, 330.0f};
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		float BarThickness = 5.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		bool bShowSliderThumb = true;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		bool bShowSliderHandle = false;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		FSlateBrush ThumbImage;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		FSlateColor SliderHandleColor = FSlateColor(FLinearColor::Black);
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		float RadialSliderPadding = 0.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		FMargin ImagePadding = 4.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		TEnumAsByte<EHorizontalAlignment> TextHorizontalAlignment = HAlign_Center;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Visual")
		TEnumAsByte<EVerticalAlignment> TextVerticalAlignment = VAlign_Center;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Text", meta = (MultiLine = "true"))
		FText Text = FText::FromString("RadialSlider");
		
		/* X = Left Padding, Y = Top Padding, Z = Right Padding, W = Bottom Padding */
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Text")
		FMargin TextPadding = 0.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Text")
		ESliderTextOptions SliderTextOptions = ESliderTextOptions::AlwaysShowTextAndValue;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Text")
		bool bShowValueAsPercentage = false;
	};

/**
 * 
 */
UCLASS(Placeable, ClassGroup = "ThematicUi", Category = "ThematicUi", PrioritizeCategories("ThematicUi"), meta = (DisplayName = "TUI_RadialSlider"))
class THEMATICUI_API UThematicUiRadialSlider : public UThematicUiInteractable
{
	GENERATED_BODY()

	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi")
	FTuiSliderValueChangedDelegate TUiValueChanged;

	protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi")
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
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const float GetCurrentValue() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetCurrentValue(float NewCurrentValue);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FVector2D& GetValueRange() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetValueRange(const FVector2D& NewValueRange);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const float GetStepAmount() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetStepAmount(float NewStepAmount);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FVector2D& GetStartAndEndAngles() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetStartAndEndAngles(const FVector2D& NewStartAndEndAngles);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const float GetBarThickness() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetBarThickness(float NewBarThickness);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const bool GetShowSliderThumb() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetShowSliderThumb(bool bNewShowSliderThumb);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const bool GetShowSliderHandle() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetShowSliderHandle(bool bNewShowSliderHandle);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FSlateBrush& GetThumbImage() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetThumbImage(const FSlateBrush& NewThumbImage);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FSlateColor& GetSliderHandleColor() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetSliderHandleColor(const FSlateColor& NewSliderHandleColor);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const float GetRadialSliderPadding() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetRadialSliderPadding(float NewRadialSliderPadding);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FMargin& GetImagePadding() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetImagePadding(const FMargin& NewImagePadding);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const EHorizontalAlignment GetTextHorizontalAlignment() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetTextHorizontalAlignment(const EHorizontalAlignment& NewTextHorizontalAlignment);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const EVerticalAlignment GetTextVerticalAlignment() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetTextVerticalAlignment(const EVerticalAlignment& NewTextVerticalAlignment);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FText& GetText() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetText(const FText& NewText);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const FMargin& GetTextPadding() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetTextPadding(const FMargin& NewTextPadding);
	
	UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
	ESliderTextOptions GetSliderTextOptions() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetSliderTextOptions(ESliderTextOptions NewSliderTextOptions);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const bool GetShowValueAsPercentage() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
	void SetShowValueAsPercentage(const bool NewbShowValueAsPercentage);
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi|Getters")
	const float GetPercentage() const;
	
	UFUNCTION(BlueprintCallable, Category = "ThematicUi", meta = (BlueprintProtected = "true"))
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
	UThematicUiRadialSlider();
	
	virtual bool Initialize() override;
	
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
	
	
	private:

};
