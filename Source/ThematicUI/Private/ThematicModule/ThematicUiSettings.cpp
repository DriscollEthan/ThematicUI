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