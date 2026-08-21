// Sarillo Creative Co.

#include "UI/Settings/ProtoControlsSettingsMenu.h"

#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Subsystems/ProtoSettingsSubsystem.h"

void UProtoControlsSettingsMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	InvertYCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleInvertYChanged);
	MouseSensitivitySlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleMouseSensitivityChanged);
	ActionMappingButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleActionMappingClicked);
}

void UProtoControlsSettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshFromSettings();
}

void UProtoControlsSettingsMenu::HandleInvertYChanged(bool bIsChecked)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoControlsSettings Settings = SettingsSubsystem->GetControlsSettings();
		Settings.bInvertY = bIsChecked;
		SettingsSubsystem->SetControlsSettings(Settings);
	}
}

void UProtoControlsSettingsMenu::HandleMouseSensitivityChanged(float Value)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoControlsSettings Settings = SettingsSubsystem->GetControlsSettings();
		Settings.MouseSensitivity = Value;
		SettingsSubsystem->SetControlsSettings(Settings);
	}
}

void UProtoControlsSettingsMenu::HandleActionMappingClicked()
{
	OnActionMappingRequested.Broadcast();
}

UProtoSettingsSubsystem* UProtoControlsSettingsMenu::GetSettingsSubsystem() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>() : nullptr;
}

void UProtoControlsSettingsMenu::RefreshFromSettings()
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem();
	if (!IsValid(SettingsSubsystem))
	{
		return;
	}

	const FProtoControlsSettings Settings = SettingsSubsystem->GetControlsSettings();
	InvertYCheckBox->SetIsChecked(Settings.bInvertY);
	MouseSensitivitySlider->SetValue(Settings.MouseSensitivity);
}
