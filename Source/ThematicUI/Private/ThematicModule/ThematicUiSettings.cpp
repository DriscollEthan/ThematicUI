// Fill out your copyright notice in the Description page of Project Settings.


#include "ThematicModule/ThematicUiSettings.h"

#include <JsonObjectConverter.h>

#include "Serialization/JsonSerializer.h"
#include "Serialization/JsonWriter.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Misc/FileHelper.h"

#include "InputAction.h"
#include "InputMappingContext.h"

UThematicUiSettings::UThematicUiSettings()
{
	LoadDefaultJsonSettings();
}

UInputMappingContext* UThematicUiSettings::GetDefaultInputMappingContext() const
{
	ensureMsgf(bInputDataLoaded, TEXT("Warning, Thematic Ui Input data not loaded."));
	
	return DefaultCommonInputMappingContextClass;
}

UInputAction* UThematicUiSettings::GetDefaultClickInputAction() const
{
	ensureMsgf(bInputDataLoaded, TEXT("Warning, Thematic Ui Input data not loaded."));
	
	return DefaultClickInputActionClass;
}

const FThematicUiMainWidgetData& UThematicUiSettings::GetDefaultWidgetData() const
{
	ensureMsgf(bThemeDataLoaded, TEXT("Warning, ThematicUi Theme data not loaded."));

	return DefaultWidgetData;
}

const FSlateBrush& UThematicUiSettings::GetDefaultDropDownArrowBrush() const
{
	ensureMsgf(bThemeDataLoaded, TEXT("Warning, ThematicUi Theme data not loaded."));
	
	return DefaultDropDownArrowBrush;
}

const FThematicUISelectionMenuData& UThematicUiSettings::GetDefaultSelectionMenuData() const
{
	ensureMsgf(bThemeDataLoaded, TEXT("Warning, ThematicUi Theme data not loaded."));
	
	return DefaultDropDownMenuData;
}

const FThematicUiRadialSliderData& UThematicUiSettings::GetDefaultRadialSliderData() const
{
	ensureMsgf(bThemeDataLoaded, TEXT("Warning, ThematicUi Theme data not loaded."));
	
	return DefaultRadialSliderData;
}

const FThematicUiSliderData& UThematicUiSettings::GetDefaultSliderData() const
{
	ensureMsgf(bThemeDataLoaded, TEXT("Warning, ThematicUi Theme data not loaded."));
	
	return DefaultSliderData;
}

void UThematicUiSettings::LoadData()
{
	LoadInputData();
	LoadThemeData();
}

bool UThematicUiSettings::IsInputDataLoaded()
{
	if (!bInputDataLoaded)
	{
		LoadInputData();
	}
	
	return bInputDataLoaded;
}

void UThematicUiSettings::LoadInputData()
{
	if (!bInputDataLoaded)
	{
		bool bIsAllDataLoaded = true;
	
		// If we were created early enough to be disregarded by the GC (which we should be), then we need to 
		// add all of our members to the root set, since our hard reference to them is totally meaningless to the GC.
		const bool bIsDisregardForGC = GUObjectArray.IsDisregardForGC(this);
		
		DefaultCommonInputMappingContextClass = DefaultInputMappingContext.LoadSynchronous();
		if (DefaultClickInputActionClass)
		{
			if (bIsDisregardForGC)
			{
				DefaultCommonInputMappingContextClass->AddToRoot();
			}
		}
		else { bIsAllDataLoaded = false; }
		
		DefaultClickInputActionClass = DefaultClickInputAction.LoadSynchronous();
		if (DefaultClickInputActionClass)
		{
			if (bIsDisregardForGC)
			{
				DefaultClickInputActionClass->AddToRoot();
			}
		}
		else { bIsAllDataLoaded = false; }
		
		bInputDataLoaded = bIsAllDataLoaded;
	}
}

bool UThematicUiSettings::IsThemeDataLoaded()
{
	if (!bThemeDataLoaded)
	{
		LoadThemeData();
	}
	
	return bThemeDataLoaded;
}

void UThematicUiSettings::LoadThemeData()
{
	if (!bThemeDataLoaded)
	{
		bool bAllDataLoaded = true;
	
		// If we were created early enough to be disregarded by the GC (which we should be), then we need to 
		// add all of our members to the root set, since our hard reference to them is totally meaningless to the GC.
		const bool bIsDisregardForGC = GUObjectArray.IsDisregardForGC(this);
		
		if (bIsDisregardForGC)
		{
			
		}
		
		bThemeDataLoaded = bAllDataLoaded;
	}
}

void UThematicUiSettings::LoadDefaultJsonSettings()
{
	bool bSuccessfulLoading = false;
	
	// Settings File Name
	const FString settingsFileName = TEXT("ThematicUi/Resources/ThematicUiDefaultSettings.json");
	
	// Settings Lookup Paths
	const FString projectRelativePath = FPaths::ProjectPluginsDir() + settingsFileName;
	const FString engineRelativePath = FPaths::EnginePluginsDir() + settingsFileName;
	const FString marketRelativePath = FPaths::EnginePluginsDir() + "Marketplace/" + settingsFileName;
	
	FString settingsContents;
	bSuccessfulLoading = FFileHelper::LoadFileToString(settingsContents, *projectRelativePath);
	
	if (!bSuccessfulLoading) 
	{
		bSuccessfulLoading = FFileHelper::LoadFileToString(settingsContents, *engineRelativePath);
	}
	
	if (bSuccessfulLoading)
	{
		TSharedPtr<FJsonObject> defaultSettingsJsonObject = MakeShareable(new FJsonObject);
		TSharedRef<TJsonReader<>> settingsReader = TJsonReaderFactory<>::Create(settingsContents);
		
		if (FJsonSerializer::Deserialize(settingsReader, defaultSettingsJsonObject) && defaultSettingsJsonObject.IsValid())
		{
			FString inputMappingContext;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultInputMappingContext"), inputMappingContext);
			DefaultInputMappingContext = FSoftObjectPath(inputMappingContext);
			
			FString clickInputAction;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultClickInputAction"), clickInputAction);
			DefaultClickInputAction = FSoftObjectPath(clickInputAction);
			
			FString widgetData;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultWidgetData"), widgetData);
			FJsonObjectConverter::JsonObjectStringToUStruct(widgetData, &DefaultWidgetData);
			
			FString dropDownArrowBrush;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultDropDownArrowBrush"), dropDownArrowBrush);
			FJsonObjectConverter::JsonObjectStringToUStruct(dropDownArrowBrush, &DefaultDropDownArrowBrush);
			
			FString dropDownMenuData;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultDropDownMenuData"), dropDownMenuData);
			FJsonObjectConverter::JsonObjectStringToUStruct(dropDownMenuData, &DefaultDropDownMenuData);
			
			FString radialSliderData;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultRadialSliderData"), radialSliderData);
			FJsonObjectConverter::JsonObjectStringToUStruct(radialSliderData, &DefaultRadialSliderData);
			
			FString sliderData;
			defaultSettingsJsonObject->TryGetStringField(TEXT("DefaultSliderData"), sliderData);
			FJsonObjectConverter::JsonObjectStringToUStruct(sliderData, &DefaultSliderData);
		}
	}
}
