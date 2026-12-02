// Fill out your copyright notice in the Description page of Project Settings.


#pragma once


// Includes
	// Compiler Includes
	#include "CoreMinimal.h"
	
	// Engine Library Includes
	
	
	// Project Library Includes
	#include "ThematicUiInteractable.h"
	
	// Class Specific Includes
	#include "ThematicWidgets/ThematicUiDropDownMenu.h"
	
	// UE Generated Includes
	#include "ThematicUiDropDownMenuSelection.generated.h"


// Class Details
	// Forward Declarations 
	class UCanvasPanel;
	class UOverlay;
	class UBackgroundBlur;
	class UImage;
	class UScrollBox;
	class UThematicUiButton;
	
	// Delegate Declarations 
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTuiOnOptionSelectedSignature, int, SelectedIndex);
	
	// Helper Enums 
	
	
	// Helper Structs 


/**
 * Marked as Experimental to hide from Widget Design Palette
 */
UCLASS(HideDropdown, Experimental, Category = "ThematicUi", Experimental, PrioritizeCategories("ThematicUi")) //Experimental to hide in UMG Browsers
class THEMATICUI_API UThematicUiDropDownMenuSelection : public UThematicUiInteractable
{
	GENERATED_BODY()


	// Variables 
	public:
	UPROPERTY(BlueprintAssignable, Category = "ThematicUi|Events")
	FTuiOnOptionSelectedSignature OnTuiOnOptionSelected;

	protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ThematicUi")
	TArray<FText> Options;
	
	UPROPERTY(BlueprintReadWrite, Category = "ThematicUi")
	FThematicUISelectionMenuData SelectionMenuData;

	private:
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UThematicUiDropDownMenu> OwningDropDownMenuRef;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UCanvasPanel> CanvasPanel;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UOverlay> Overlay;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UBackgroundBlur> BackgroundBlur;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UImage> BackgroundImage;
	
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TObjectPtr<UScrollBox> ScrollBox;
	
	/**
	 * This map tracks the buttons used for selecting the option in the DropDownMenu
	 * @param Button Pointer = Button in options menu
	 * @param int = index of where the option tied to this button is stored in the options array.
	 */
	UPROPERTY(BlueprintReadOnly, Category = "ThematicUi", meta = (AllowPrivateAccess))
	TMap<TObjectPtr<UThematicUiButton>, int> SelectionButtonsMap;
	
	float FixedTickTime = 0.25f;
	float CurrentFixedTickTime = 0.f;


	// Class Functions
	public:
	UFUNCTION(BlueprintPure, Category = "ThematicUi|Getter")
	bool CheckUserFocus();
	
	protected:
	void HandleTickCheckForUserFocus();
	
	void CreateOptionButtons();
	
	void SetupButtonNavigation();
	
	UFUNCTION()
	void HandleOptionSelected(UThematicUiButton* ButtonPressed);
	
	UFUNCTION()
	void HandleOptionButtonFocused(UThematicUiInteractable* Interactable);
	
	private:
	void HandleOptionSelected(int32 SelectedIndex);
	
	void UpdatePosition();


// Virtual Functions
	public:
	virtual bool Initialize() override;
	
	virtual void NativeCreated(UThematicUiDropDownMenu* OwnerMenu, TArray<FText>& OptionsArray, const FThematicUISelectionMenuData& NewData);
	
	virtual bool TuiHasUserFocus() const override;

	
	protected:	
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;
	
	virtual void NativeDestruct() override;
	
	private:
	virtual bool ShouldSpawnSizeBoxAsRootWidget() override { return false; }
	
	virtual bool ShouldForceSizeBoxSizeToMinSize() override { return true; }
};
