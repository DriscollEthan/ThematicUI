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
	#include "ThematicUiDropDownMenu.generated.h"


// Class Details
	// Forward Declarations
	class UOverlay;
	class UThematicUiButton;
	class UImage;
	class UThematicUiDropDownMenuSelection;
	
	// Delegate Declarations 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FTUiOnSelectionChangedSignature, FText, SelectedOption, int, SelectedIndex);
	
	// Helper Enums 
	UENUM(Blueprintable, BlueprintType)
	enum class ESelectionMenuBackground : uint8 
	{
		None,
		Image,
		BackgroundBlur
	};
	
	UENUM()
	enum class EWidgetSpawnType : uint8
	{
		None,
		PlayerScreen,
		Viewport
	};
	
	// Helper Structs 
	USTRUCT(BlueprintType, Blueprintable)
	struct FThematicUISelectionMenuData
	{
		GENERATED_BODY()
		
		/* Selection Menu Widget Theme Data */
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData")
		FThematicUiMainWidgetData SelectionMenuWidgetThemeData;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData")
		FVector2D SelectionMenuSize = FVector2D(250.0f, 100.0f);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData")
		FVector2D SelectionMenuRelativePosition = FVector2D(0.0f, 50.0f);
		
		/* @todo NEW NAME ADD COMMENT?! */
		UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "SelectionMenuData")
		float DelayUntilSelectionMenuDisappearsWithoutUserFocus = 1.0f;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData")
		FMargin SelectionMenuOptionsPadding = FMargin(0, 5);
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData")
		ESelectionMenuBackground SelectionMenuBackground = ESelectionMenuBackground::None;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData", meta = (EditCondition = "SelectionMenuBackground == ESelectionMenuBackground::Image", EditConditionHides))
		FSlateBrush BackgroundImageBrush;
		
		UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "SelectionMenuData", meta = (EditCondition = "SelectionMenuBackground == ESelectionMenuBackground::BackgroundBlur", EditConditionHides))
		float BackgroundBlurStrength = 50.0f;
	};
	
	
/**
 * 
 */
UCLASS(ClassGroup = "ThematicUi", Category = "ThematicUi", PrioritizeCategories("ThematicUi"), meta = (DisplayName = "TUI_DropDownMenu"))
class THEMATICUI_API UThematicUiDropDownMenu : public UThematicUiWidget
{
	GENERATED_BODY()

	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTUiOnSelectionChangedSignature OnTUiOnSelectionChanged;

	protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Setter, Category = "ThematicUi")
	TArray<FText> Options;
	
	UPROPERTY()
	int32 SelectedIndex = -1;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Getter, Setter, Category = "ThematicUi")
	FSlateBrush DropDownArrowBrush;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "ThematicUi")
	FThematicUISelectionMenuData SelectionMenuData;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UOverlay> Overlay;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UThematicUiButton> DropDownButton;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta=(AllowPrivateAccess))
	TObjectPtr<UImage> DropDownArrowImage;
	
	UPROPERTY()
	TObjectPtr<UThematicUiDropDownMenuSelection> SelectionMenu;

	EWidgetSpawnType WidgetSpawnType = EWidgetSpawnType::None;
	
// Class Functions
	public:
	/* Getters and Setters */                            
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetOptions(const TArray<FText>& NewOptions);                                                                                                                
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const int GetSelectedOption(FText& SelectedOption) const;
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FSlateBrush& GetDropDownArrowBrush() const;
		
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetDropDownArrowBrush(const FSlateBrush& NewDropDownArrowBrush);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FThematicUiMainWidgetData& GetSelectionMenuWidgetThemeData() const;
		
		// Doesn't change data until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuWidgetThemeData(const FThematicUiMainWidgetData& NewSelectionMenuWidgetThemeData);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetSelectionMenuSize() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuSize(const FVector2D& NewSelectionMenuSize);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FVector2D& GetSelectionMenuPosition() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuPosition(const FVector2D& NewSelectionMenuPosition);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		float GetDelayUntilSelectionMenuDisappearsWithoutUserFocus() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetDelayUntilSelectionMenuDisappearsWithoutUserFocus(float NewDelayUntilSelectionMenuDisappearsWithoutUserFocus);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FMargin& GetSelectionMenuOptionsPadding() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuOptionsPadding(const FMargin& NewSelectionMenuOptionsPadding);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		ESelectionMenuBackground GetSelectionMenuBackground() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuBackground(ESelectionMenuBackground NewSelectionMenuBackground);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		const FSlateBrush& GetSelectionMenuBackgroundBrush() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuBackgroundBrush(const FSlateBrush& NewSelectionMenuBackgroundBrush);
		
		UFUNCTION(BlueprintPure, Category = "ThematicUi|Getters")
		 float GetSelectionMenuBackgroundBlurStrength() const;
		
		// Doesn't change size until you reopen the selection menu
		UFUNCTION(BlueprintCallable, Category = "ThematicUi|Setters")
		void SetSelectionMenuBackgroundBlurStrength(float NewSelectionMenuBackgroundBlurStrength);

	protected:
	UFUNCTION()
	void HandleDropDownButtonPressed(UThematicUiButton* PressedButton);
	
	UFUNCTION()
	void HandleOptionSelected(int SelectedOptionIndex);

	private:


// Virtual Functions
	public:
	UThematicUiDropDownMenu(const FObjectInitializer& ObjectInitializer);
	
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
	
	virtual void NativeDestruct() override;

	private:
	
};
