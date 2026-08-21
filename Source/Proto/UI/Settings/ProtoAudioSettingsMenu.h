// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Settings/ProtoSettingsTypes.h"
#include "ProtoAudioSettingsMenu.generated.h"

class UProtoSettingsSubsystem;
class USlider;

UCLASS()
class PROTO_API UProtoAudioSettingsMenu : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;

private:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> MasterVolumeSlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> MusicVolumeSlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> FootstepsVolumeSlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> VoiceVolumeSlider;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<USlider> EffectsVolumeSlider;

	UFUNCTION()
	void HandleMasterVolumeChanged(float Value);

	UFUNCTION()
	void HandleMusicVolumeChanged(float Value);

	UFUNCTION()
	void HandleFootstepsVolumeChanged(float Value);

	UFUNCTION()
	void HandleVoiceVolumeChanged(float Value);

	UFUNCTION()
	void HandleEffectsVolumeChanged(float Value);

	UProtoSettingsSubsystem* GetSettingsSubsystem() const;
	void RefreshFromSettings();
	void UpdateAudioSettings(TFunctionRef<void(FProtoAudioSettings&)> Mutator);
};
