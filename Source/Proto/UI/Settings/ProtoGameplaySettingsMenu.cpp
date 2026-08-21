// Sarillo Creative Co.

#include "UI/Settings/ProtoGameplaySettingsMenu.h"

#include "Components/CheckBox.h"
#include "Subsystems/ProtoSettingsSubsystem.h"

void UProtoGameplaySettingsMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	SaveOnSleepCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleSaveOnSleepChanged);
	SaveOnWaitCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleSaveOnWaitChanged);
	SaveOnTravelCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleSaveOnTravelChanged);
}

void UProtoGameplaySettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshFromSettings();
}

void UProtoGameplaySettingsMenu::HandleSaveOnSleepChanged(bool bIsChecked)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoGameplaySettings Settings = SettingsSubsystem->GetGameplaySettings();
		Settings.bSaveOnSleep = bIsChecked;
		SettingsSubsystem->SetGameplaySettings(Settings);
	}
}

void UProtoGameplaySettingsMenu::HandleSaveOnWaitChanged(bool bIsChecked)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoGameplaySettings Settings = SettingsSubsystem->GetGameplaySettings();
		Settings.bSaveOnWait = bIsChecked;
		SettingsSubsystem->SetGameplaySettings(Settings);
	}
}

void UProtoGameplaySettingsMenu::HandleSaveOnTravelChanged(bool bIsChecked)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoGameplaySettings Settings = SettingsSubsystem->GetGameplaySettings();
		Settings.bSaveOnTravel = bIsChecked;
		SettingsSubsystem->SetGameplaySettings(Settings);
	}
}

UProtoSettingsSubsystem* UProtoGameplaySettingsMenu::GetSettingsSubsystem() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>() : nullptr;
}

void UProtoGameplaySettingsMenu::RefreshFromSettings()
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem();
	if (!IsValid(SettingsSubsystem))
	{
		return;
	}

	const FProtoGameplaySettings Settings = SettingsSubsystem->GetGameplaySettings();
	SaveOnSleepCheckBox->SetIsChecked(Settings.bSaveOnSleep);
	SaveOnWaitCheckBox->SetIsChecked(Settings.bSaveOnWait);
	SaveOnTravelCheckBox->SetIsChecked(Settings.bSaveOnTravel);
}
