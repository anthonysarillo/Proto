// Sarillo Creative Co.

#include "UI/Settings/ProtoAudioSettingsMenu.h"

#include "Components/Slider.h"
#include "Subsystems/ProtoSettingsSubsystem.h"

void UProtoAudioSettingsMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	MasterVolumeSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleMasterVolumeChanged);
	MusicVolumeSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleMusicVolumeChanged);
	FootstepsVolumeSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleFootstepsVolumeChanged);
	VoiceVolumeSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleVoiceVolumeChanged);
	EffectsVolumeSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleEffectsVolumeChanged);
}

void UProtoAudioSettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshFromSettings();
}

void UProtoAudioSettingsMenu::HandleMasterVolumeChanged(float Value)
{
	UpdateAudioSettings([Value](FProtoAudioSettings& Settings) { Settings.MasterVolume = Value; });
}

void UProtoAudioSettingsMenu::HandleMusicVolumeChanged(float Value)
{
	UpdateAudioSettings([Value](FProtoAudioSettings& Settings) { Settings.MusicVolume = Value; });
}

void UProtoAudioSettingsMenu::HandleFootstepsVolumeChanged(float Value)
{
	UpdateAudioSettings([Value](FProtoAudioSettings& Settings) { Settings.FootstepsVolume = Value; });
}

void UProtoAudioSettingsMenu::HandleVoiceVolumeChanged(float Value)
{
	UpdateAudioSettings([Value](FProtoAudioSettings& Settings) { Settings.VoiceVolume = Value; });
}

void UProtoAudioSettingsMenu::HandleEffectsVolumeChanged(float Value)
{
	UpdateAudioSettings([Value](FProtoAudioSettings& Settings) { Settings.EffectsVolume = Value; });
}

UProtoSettingsSubsystem* UProtoAudioSettingsMenu::GetSettingsSubsystem() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>() : nullptr;
}

void UProtoAudioSettingsMenu::RefreshFromSettings()
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem();
	if (!IsValid(SettingsSubsystem))
	{
		return;
	}

	const FProtoAudioSettings Settings = SettingsSubsystem->GetAudioSettings();
	MasterVolumeSlider->SetValue(Settings.MasterVolume);
	MusicVolumeSlider->SetValue(Settings.MusicVolume);
	FootstepsVolumeSlider->SetValue(Settings.FootstepsVolume);
	VoiceVolumeSlider->SetValue(Settings.VoiceVolume);
	EffectsVolumeSlider->SetValue(Settings.EffectsVolume);
}

void UProtoAudioSettingsMenu::UpdateAudioSettings(TFunctionRef<void(FProtoAudioSettings&)> Mutator)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoAudioSettings Settings = SettingsSubsystem->GetAudioSettings();
		Mutator(Settings);
		SettingsSubsystem->SetAudioSettings(Settings);
	}
}
