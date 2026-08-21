// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Settings/ProtoSettingsTypes.h"
#include "ProtoDisplaySettingsMenu.generated.h"

class UButton;
class UCheckBox;
class UProtoSettingsSubsystem;
class USlider;

UCLASS()
class PROTO_API UProtoDisplaySettingsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> BrightnessSlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> HudOpacitySlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HudWhiteButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HudRedButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HudGreenButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> HudBlueButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MenuWhiteButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MenuRedButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MenuGreenButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MenuBlueButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> SmallTextButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> MediumTextButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> LargeTextButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> CrosshairCheckBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> ConversationSubtitlesCheckBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UCheckBox> GeneralSubtitlesCheckBox;

	UFUNCTION()
	void HandleBrightnessChanged(float Value);

	UFUNCTION()
	void HandleHudOpacityChanged(float Value);

	UFUNCTION()
	void HandleHudWhiteClicked();

	UFUNCTION()
	void HandleHudRedClicked();

	UFUNCTION()
	void HandleHudGreenClicked();

	UFUNCTION()
	void HandleHudBlueClicked();

	UFUNCTION()
	void HandleMenuWhiteClicked();

	UFUNCTION()
	void HandleMenuRedClicked();

	UFUNCTION()
	void HandleMenuGreenClicked();

	UFUNCTION()
	void HandleMenuBlueClicked();

	UFUNCTION()
	void HandleSmallTextClicked();

	UFUNCTION()
	void HandleMediumTextClicked();

	UFUNCTION()
	void HandleLargeTextClicked();

	UFUNCTION()
	void HandleCrosshairChanged(bool bIsChecked);

	UFUNCTION()
	void HandleConversationSubtitlesChanged(bool bIsChecked);

	UFUNCTION()
	void HandleGeneralSubtitlesChanged(bool bIsChecked);

	UProtoSettingsSubsystem* GetSettingsSubsystem() const;
	void RefreshFromSettings();
	void UpdateDisplaySettings(TFunctionRef<void(FProtoDisplaySettings&)> Mutator);
	void SetHudColor(EProtoUIColor NewColor);
	void SetMenuColor(EProtoUIColor NewColor);
	void SetTextSize(EProtoTextSize NewTextSize);
	void RefreshSelectedButtons(const FProtoDisplaySettings& Settings);
	void SetColorButtonGroupEnabled(EProtoUIColor SelectedColor, UButton* WhiteButton, UButton* RedButton, UButton* GreenButton, UButton* BlueButton);
	void SetTextSizeButtonGroupEnabled(EProtoTextSize SelectedTextSize);
};
