// Sarillo Creative Co.

#include "UI/Settings/ProtoDisplaySettingsMenu.h"

#include "Components/Button.h"
#include "Components/CheckBox.h"
#include "Components/Slider.h"
#include "Subsystems/ProtoSettingsSubsystem.h"

void UProtoDisplaySettingsMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	BrightnessSlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleBrightnessChanged);
	HudOpacitySlider->OnValueChanged.AddUniqueDynamic(this, &ThisClass::HandleHudOpacityChanged);
	HudWhiteButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHudWhiteClicked);
	HudRedButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHudRedClicked);
	HudGreenButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHudGreenClicked);
	HudBlueButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHudBlueClicked);
	MenuWhiteButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMenuWhiteClicked);
	MenuRedButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMenuRedClicked);
	MenuGreenButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMenuGreenClicked);
	MenuBlueButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMenuBlueClicked);
	SmallTextButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSmallTextClicked);
	MediumTextButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleMediumTextClicked);
	LargeTextButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLargeTextClicked);
	CrosshairCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleCrosshairChanged);
	ConversationSubtitlesCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleConversationSubtitlesChanged);
	GeneralSubtitlesCheckBox->OnCheckStateChanged.AddUniqueDynamic(this, &ThisClass::HandleGeneralSubtitlesChanged);
}

void UProtoDisplaySettingsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshFromSettings();
}

void UProtoDisplaySettingsMenu::HandleBrightnessChanged(float Value)
{
	UpdateDisplaySettings([Value](FProtoDisplaySettings& Settings) { Settings.Brightness = Value; });
}

void UProtoDisplaySettingsMenu::HandleHudOpacityChanged(float Value)
{
	UpdateDisplaySettings([Value](FProtoDisplaySettings& Settings) { Settings.HudOpacity = Value; });
}

void UProtoDisplaySettingsMenu::HandleHudWhiteClicked()
{
	SetHudColor(EProtoUIColor::White);
}

void UProtoDisplaySettingsMenu::HandleHudRedClicked()
{
	SetHudColor(EProtoUIColor::Red);
}

void UProtoDisplaySettingsMenu::HandleHudGreenClicked()
{
	SetHudColor(EProtoUIColor::Green);
}

void UProtoDisplaySettingsMenu::HandleHudBlueClicked()
{
	SetHudColor(EProtoUIColor::Blue);
}

void UProtoDisplaySettingsMenu::HandleMenuWhiteClicked()
{
	SetMenuColor(EProtoUIColor::White);
}

void UProtoDisplaySettingsMenu::HandleMenuRedClicked()
{
	SetMenuColor(EProtoUIColor::Red);
}

void UProtoDisplaySettingsMenu::HandleMenuGreenClicked()
{
	SetMenuColor(EProtoUIColor::Green);
}

void UProtoDisplaySettingsMenu::HandleMenuBlueClicked()
{
	SetMenuColor(EProtoUIColor::Blue);
}

void UProtoDisplaySettingsMenu::HandleSmallTextClicked()
{
	SetTextSize(EProtoTextSize::Small);
}

void UProtoDisplaySettingsMenu::HandleMediumTextClicked()
{
	SetTextSize(EProtoTextSize::Medium);
}

void UProtoDisplaySettingsMenu::HandleLargeTextClicked()
{
	SetTextSize(EProtoTextSize::Large);
}

void UProtoDisplaySettingsMenu::HandleCrosshairChanged(bool bIsChecked)
{
	UpdateDisplaySettings([bIsChecked](FProtoDisplaySettings& Settings) { Settings.bShowCrosshair = bIsChecked; });
}

void UProtoDisplaySettingsMenu::HandleConversationSubtitlesChanged(bool bIsChecked)
{
	UpdateDisplaySettings([bIsChecked](FProtoDisplaySettings& Settings) { Settings.bConversationSubtitles = bIsChecked; });
}

void UProtoDisplaySettingsMenu::HandleGeneralSubtitlesChanged(bool bIsChecked)
{
	UpdateDisplaySettings([bIsChecked](FProtoDisplaySettings& Settings) { Settings.bGeneralSubtitles = bIsChecked; });
}

UProtoSettingsSubsystem* UProtoDisplaySettingsMenu::GetSettingsSubsystem() const
{
	return GetGameInstance() ? GetGameInstance()->GetSubsystem<UProtoSettingsSubsystem>() : nullptr;
}

void UProtoDisplaySettingsMenu::RefreshFromSettings()
{
	const UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem();
	if (!IsValid(SettingsSubsystem))
	{
		return;
	}

	const FProtoDisplaySettings Settings = SettingsSubsystem->GetDisplaySettings();
	BrightnessSlider->SetValue(Settings.Brightness);
	HudOpacitySlider->SetValue(Settings.HudOpacity);
	CrosshairCheckBox->SetIsChecked(Settings.bShowCrosshair);
	ConversationSubtitlesCheckBox->SetIsChecked(Settings.bConversationSubtitles);
	GeneralSubtitlesCheckBox->SetIsChecked(Settings.bGeneralSubtitles);
	RefreshSelectedButtons(Settings);
}

void UProtoDisplaySettingsMenu::UpdateDisplaySettings(TFunctionRef<void(FProtoDisplaySettings&)> Mutator)
{
	if (UProtoSettingsSubsystem* SettingsSubsystem = GetSettingsSubsystem())
	{
		FProtoDisplaySettings Settings = SettingsSubsystem->GetDisplaySettings();
		Mutator(Settings);
		SettingsSubsystem->SetDisplaySettings(Settings);
		RefreshSelectedButtons(Settings);
	}
}

void UProtoDisplaySettingsMenu::SetHudColor(EProtoUIColor NewColor)
{
	UpdateDisplaySettings([NewColor](FProtoDisplaySettings& Settings) { Settings.HudColor = NewColor; });
}

void UProtoDisplaySettingsMenu::SetMenuColor(EProtoUIColor NewColor)
{
	UpdateDisplaySettings([NewColor](FProtoDisplaySettings& Settings) { Settings.MenuColor = NewColor; });
}

void UProtoDisplaySettingsMenu::SetTextSize(EProtoTextSize NewTextSize)
{
	UpdateDisplaySettings([NewTextSize](FProtoDisplaySettings& Settings) { Settings.TextSize = NewTextSize; });
}

void UProtoDisplaySettingsMenu::RefreshSelectedButtons(const FProtoDisplaySettings& Settings)
{
	SetColorButtonGroupEnabled(Settings.HudColor, HudWhiteButton, HudRedButton, HudGreenButton, HudBlueButton);
	SetColorButtonGroupEnabled(Settings.MenuColor, MenuWhiteButton, MenuRedButton, MenuGreenButton, MenuBlueButton);
	SetTextSizeButtonGroupEnabled(Settings.TextSize);
}

void UProtoDisplaySettingsMenu::SetColorButtonGroupEnabled(EProtoUIColor SelectedColor, UButton* WhiteButton, UButton* RedButton, UButton* GreenButton, UButton* BlueButton)
{
	if (IsValid(WhiteButton))
	{
		WhiteButton->SetIsEnabled(SelectedColor != EProtoUIColor::White);
	}
	if (IsValid(RedButton))
	{
		RedButton->SetIsEnabled(SelectedColor != EProtoUIColor::Red);
	}
	if (IsValid(GreenButton))
	{
		GreenButton->SetIsEnabled(SelectedColor != EProtoUIColor::Green);
	}
	if (IsValid(BlueButton))
	{
		BlueButton->SetIsEnabled(SelectedColor != EProtoUIColor::Blue);
	}
}

void UProtoDisplaySettingsMenu::SetTextSizeButtonGroupEnabled(EProtoTextSize SelectedTextSize)
{
	if (IsValid(SmallTextButton))
	{
		SmallTextButton->SetIsEnabled(SelectedTextSize != EProtoTextSize::Small);
	}
	if (IsValid(MediumTextButton))
	{
		MediumTextButton->SetIsEnabled(SelectedTextSize != EProtoTextSize::Medium);
	}
	if (IsValid(LargeTextButton))
	{
		LargeTextButton->SetIsEnabled(SelectedTextSize != EProtoTextSize::Large);
	}
}
