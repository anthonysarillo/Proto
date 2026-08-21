// Sarillo Creative Co.

#include "Subsystems/ProtoSettingsSubsystem.h"

#include "Kismet/GameplayStatics.h"
#include "Settings/ProtoSettingsSaveGame.h"

void UProtoSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadSettings();
}

FProtoGameplaySettings UProtoSettingsSubsystem::GetGameplaySettings() const
{
	return IsValid(SettingsSave) ? SettingsSave->GameplaySettings : FProtoGameplaySettings();
}

FProtoDisplaySettings UProtoSettingsSubsystem::GetDisplaySettings() const
{
	return IsValid(SettingsSave) ? SettingsSave->DisplaySettings : FProtoDisplaySettings();
}

FProtoAudioSettings UProtoSettingsSubsystem::GetAudioSettings() const
{
	return IsValid(SettingsSave) ? SettingsSave->AudioSettings : FProtoAudioSettings();
}

FProtoControlsSettings UProtoSettingsSubsystem::GetControlsSettings() const
{
	return IsValid(SettingsSave) ? SettingsSave->ControlsSettings : FProtoControlsSettings();
}

void UProtoSettingsSubsystem::SetGameplaySettings(const FProtoGameplaySettings& NewSettings)
{
	EnsureSettingsSave();
	SettingsSave->GameplaySettings = NewSettings;
	BroadcastAndSave();
}

void UProtoSettingsSubsystem::SetDisplaySettings(const FProtoDisplaySettings& NewSettings)
{
	EnsureSettingsSave();
	SettingsSave->DisplaySettings = NewSettings;
	BroadcastAndSave();
}

void UProtoSettingsSubsystem::SetAudioSettings(const FProtoAudioSettings& NewSettings)
{
	EnsureSettingsSave();
	SettingsSave->AudioSettings = NewSettings;
	BroadcastAndSave();
}

void UProtoSettingsSubsystem::SetControlsSettings(const FProtoControlsSettings& NewSettings)
{
	EnsureSettingsSave();
	SettingsSave->ControlsSettings = NewSettings;
	BroadcastAndSave();
}

void UProtoSettingsSubsystem::SaveSettings()
{
	EnsureSettingsSave();
	UGameplayStatics::SaveGameToSlot(SettingsSave, SettingsSlotName, 0);
}

void UProtoSettingsSubsystem::LoadSettings()
{
	if (USaveGame* LoadedSave = UGameplayStatics::LoadGameFromSlot(SettingsSlotName, 0))
	{
		SettingsSave = Cast<UProtoSettingsSaveGame>(LoadedSave);
	}

	EnsureSettingsSave();
	OnSettingsChanged.Broadcast();
}

void UProtoSettingsSubsystem::EnsureSettingsSave()
{
	if (IsValid(SettingsSave))
	{
		return;
	}

	SettingsSave = Cast<UProtoSettingsSaveGame>(UGameplayStatics::CreateSaveGameObject(UProtoSettingsSaveGame::StaticClass()));
}

void UProtoSettingsSubsystem::BroadcastAndSave()
{
	SaveSettings();
	OnSettingsChanged.Broadcast();
}
