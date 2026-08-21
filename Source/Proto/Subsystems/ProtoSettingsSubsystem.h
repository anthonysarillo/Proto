// Sarillo Creative Co.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Settings/ProtoSettingsTypes.h"
#include "ProtoSettingsSubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnProtoSettingsChanged);

class UProtoSettingsSaveGame;

UCLASS()
class PROTO_API UProtoSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UPROPERTY(BlueprintAssignable, Category="Proto|Settings")
	FOnProtoSettingsChanged OnSettingsChanged;

	UFUNCTION(BlueprintPure, Category="Proto|Settings")
	FProtoGameplaySettings GetGameplaySettings() const;

	UFUNCTION(BlueprintPure, Category="Proto|Settings")
	FProtoDisplaySettings GetDisplaySettings() const;

	UFUNCTION(BlueprintPure, Category="Proto|Settings")
	FProtoAudioSettings GetAudioSettings() const;

	UFUNCTION(BlueprintPure, Category="Proto|Settings")
	FProtoControlsSettings GetControlsSettings() const;

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void SetGameplaySettings(const FProtoGameplaySettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void SetDisplaySettings(const FProtoDisplaySettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void SetAudioSettings(const FProtoAudioSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void SetControlsSettings(const FProtoControlsSettings& NewSettings);

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void SaveSettings();

	UFUNCTION(BlueprintCallable, Category="Proto|Settings")
	void LoadSettings();

private:
	UPROPERTY()
	TObjectPtr<UProtoSettingsSaveGame> SettingsSave;

	UPROPERTY(EditDefaultsOnly, Category="Proto|Settings")
	FString SettingsSlotName = TEXT("Proto_Settings");

	void EnsureSettingsSave();
	void BroadcastAndSave();
};
