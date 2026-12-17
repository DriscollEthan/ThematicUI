// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


// Includes
	// Compiler Includes
	#include "CoreMinimal.h"

	// Engine Library Includes


	// Project Library Includes
	

	// Class Specific Includes
	#include "CommonButtonBase.h"
	#include "ThematicWidgets/ThematicUiWidget.h"

// UE Generated Includes
	#include "ThematicUiButton.generated.h"



// Class Details
	// Forward Declarations
	class UButton;
	class UTextBlock;
	
	// Delegate Declarations
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTuiButtonInteractionSignature, UThematicUiButton*, Button);
	
	// Helper Enums 
	
	
	// Helper Structs 



/**
 * 
 */
UCLASS(Blueprintable, BlueprintType, ClassGroup = "ThematicUi", Category = "ThematicUi", PrioritizeCategories("ThematicUi"), meta = (DisplayName = "TUI_Button"))
class THEMATICUI_API UThematicUiButton : public UThematicUiWidget
{
	GENERATED_BODY()

	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiButtonInteractionSignature OnTuiButtonPressedDelegate;
	
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiButtonInteractionSignature OnTuiButtonReleasedDelegate;
	
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiButtonInteractionSignature OnTuiButtonClickedDelegate;

	protected:
	UPROPERTY(EditAnywhere, Getter, Setter, BlueprintReadOnly, Category = "ThematicUi", meta = (MultiLine = "true"))
	FText Text = FText::FromString("Button");
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|InputData")
	float InputClickedDisplayTime = 0.1f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|InputData")
	TEnumAsByte<EButtonPressMethod::Type> PressMethod = EButtonPressMethod::ButtonPress;
	
	/** The type of mouse action required by the user to trigger the button's 'Click' */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|InputData")
	TEnumAsByte<EButtonClickMethod::Type> ClickMethod = EButtonClickMethod::DownAndUp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi|InputData")
	TEnumAsByte<EButtonTouchMethod::Type> TouchMethod = EButtonTouchMethod::DownAndUp;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UCommonButtonInternalBase> CommonButton;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UTextBlock> TextBlock;
	
	FTimerHandle InputClickedTimer;

	
// Class Functions
	public:
	/* Getters and Setters */
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FText& GetText() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetText(const FText& NewText);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		float GetInputClickedDisplayTime() const;
		
		UFUNCTION(BLueprintCallable, Category = "ThematicUi|Setters")
		void SetInputClickedDisplayTime(float NewInputClickedDisplayTime);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		TEnumAsByte<EButtonPressMethod::Type> GetPressMethod() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetPressMethod(EButtonPressMethod::Type NewPressMethod);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		TEnumAsByte<EButtonClickMethod::Type> GetClickMethod() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetClickMethod(EButtonClickMethod::Type NewClickMethod);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		TEnumAsByte<EButtonTouchMethod::Type> GetTouchMethod() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetTouchMethod(EButtonTouchMethod::Type NewTouchMethod);
	
	protected:
	UFUNCTION()
	void HandleButtonPressed();
	
	UFUNCTION()
	void HandleButtonReleased();
	
	UFUNCTION()
	void HandleButtonClicked();
	
	UFUNCTION()
	void HandleInputActionClicked();

	private:

// Virtual Functions
	public:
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
	
	
	private:
};
